#!/usr/bin/env python3
"""Run the P00 engine evaluation matrix with the headless harnesses.

Copyright (c) 2026 SwiftUp Solutions. Internal test tool (not shipped).

Tests per core (IDs are referenced by the P00 report and ADR-001):
  D1  determinism: two separate processes, same ROM + input script
      -> identical checkpoint chain, final state, WRAM, framebuffer, audio
  D2  negative control: one flipped input at frame F -> final state differs
  R1  in-process save -> continue -> restore -> replay: identical checkpoints;
      serialize twice / serialize-unserialize-serialize byte-identical
  R2  negative control for R1: perturbed replay must be reported as FAIL
  X1  cross-process state transfer: export at K in process A, import in
      process B, run to N -> same final state and WRAM as A
  B1  timing: frame, serialize, unserialize, 8-frame rollback window
  F1  robustness: mutated states fed to retro_unserialize (no crash/hang)

Usage:
  python -I tools/engine_eval/run_eval.py run --bin-dir DIR --platform NAME
         [--frames 100000] [--cores fceumm,quicknes,nestopia] [--adb SERIAL]
  python -I tools/engine_eval/run_eval.py compare RESULT_A.json RESULT_B.json

With --adb the harnesses (already built for the device ABI) are pushed to
/data/local/tmp/rd_eval and executed through `adb shell`.
"""
from __future__ import annotations

import argparse
import datetime as dt
import hashlib
import json
import platform as host_platform
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ROM = ROOT / "tools" / "testrom" / "retroduo_determinism.nes"
DEVICE_DIR = "/data/local/tmp/rd_eval"
TIMEOUT_S = 1800


class Runner:
    """Executes a harness locally or on an Android device through adb."""

    def __init__(self, bin_dir: Path, work: Path, adb: str | None) -> None:
        self.bin_dir = bin_dir
        self.work = work
        self.adb = adb
        self.log = (work / "commands.log").open("a", encoding="utf-8")

    def _adb(self, *args: str, timeout: int = 600) -> subprocess.CompletedProcess:
        return subprocess.run(["adb", "-s", self.adb, *args], capture_output=True,
                              text=True, timeout=timeout)

    def prepare(self, cores: list[str]) -> None:
        if not self.adb:
            return
        self._adb("shell", f"rm -rf {DEVICE_DIR} && mkdir -p {DEVICE_DIR}")
        self._adb("push", str(ROM), f"{DEVICE_DIR}/rom.nes")
        for core in cores:
            self._adb("push", str(self.bin_dir / f"headless_{core}"), f"{DEVICE_DIR}/")
            self._adb("shell", f"chmod 755 {DEVICE_DIR}/headless_{core}")

    def run(self, core: str, args: list[str], tag: str) -> tuple[int, dict | None, str]:
        if self.adb:
            remote = " ".join(shlex.quote(a) for a in args)
            cmd = ["adb", "-s", self.adb, "shell",
                   f"cd {DEVICE_DIR} && ./headless_{core} {remote} --rom rom.nes; echo EXIT=$?"]
        else:
            exe = self.bin_dir / f"headless_{core}.exe"
            if not exe.exists():
                exe = self.bin_dir / f"headless_{core}"
            cmd = [str(exe), *args, "--rom", str(ROM)]
        self.log.write(f"[{tag}] {' '.join(cmd)}\n")
        self.log.flush()
        try:
            proc = subprocess.run(cmd, cwd=self.work, capture_output=True, text=True,
                                  timeout=TIMEOUT_S)
        except subprocess.TimeoutExpired:
            return -999, None, "TIMEOUT"
        out, err, code = proc.stdout, proc.stderr, proc.returncode
        if self.adb:
            code = -998
            for line in out.splitlines():
                if line.startswith("EXIT="):
                    code = int(line[5:])
        (self.work / f"{tag}.stdout.txt").write_text(out, encoding="utf-8")
        (self.work / f"{tag}.stderr.txt").write_text(err, encoding="utf-8")
        data = None
        for line in out.splitlines():
            if line.startswith("{"):
                try:
                    data = json.loads(line)
                except json.JSONDecodeError:
                    pass
        return code, data, err[-2000:]


KEYS_D1 = ("checkpoint_chain", "final_state", "wram_hash", "fb_hash", "audio_hash")


def evaluate_core(r: Runner, core: str, frames: int) -> dict:
    res: dict = {"core": core, "tests": {}}
    t = res["tests"]

    def record(test_id: str, verdict: str, detail: dict) -> None:
        t[test_id] = {"verdict": verdict, **detail}
        print(f"  {core:9s} {test_id}: {verdict}", flush=True)

    base = ["run", "--frames", str(frames), "--seed", "1", "--interval", "120"]
    c1, a, e1 = r.run(core, base, f"{core}_D1_a")
    c2, b, e2 = r.run(core, base, f"{core}_D1_b")
    if a and b and c1 == 0 and c2 == 0:
        diffs = [k for k in KEYS_D1 if a[k] != b[k]]
        record("D1", "PASS" if not diffs else "FAIL",
               {"differences": diffs, "run": a, "emu_fps_b": b["emu_fps"]})
    else:
        record("D1", "FAIL", {"exit": [c1, c2], "stderr": e1 + e2})

    perturb_at = frames // 2
    c3, p, e3 = r.run(core, base + ["--perturb", str(perturb_at)], f"{core}_D2")
    if a and p and c3 == 0:
        detected = p["final_state"] != a["final_state"]
        record("D2", "PASS" if detected else "FAIL",
               {"perturb_frame": perturb_at, "divergence_detected": detected})
    else:
        record("D2", "FAIL", {"exit": c3, "stderr": e3})

    rframes, rat = min(frames, 20000), min(frames, 20000) // 4
    rep = ["replay", "--frames", str(rframes), "--at", str(rat), "--interval", "60"]
    c4, q, e4 = r.run(core, rep, f"{core}_R1")
    record("R1", "PASS" if (c4 == 0 and q and q.get("result") == "PASS") else "FAIL",
           {"exit": c4, "replay": q, "stderr": "" if c4 == 0 else e4})

    bad = rat + (rframes - rat) // 2
    c5, q2, e5 = r.run(core, rep + ["--perturb", str(bad)], f"{core}_R2")
    caught = c5 == 4 and q2 is not None and q2.get("mismatches", 0) > 0 \
        and q2.get("first_mismatch_frame", 0) > bad
    record("R2", "PASS" if caught else "FAIL",
           {"exit": c5, "perturb_frame": bad,
            "first_mismatch_frame": q2.get("first_mismatch_frame") if q2 else None})

    xa = ["run", "--frames", str(rframes), "--seed", "3", "--at", str(rat)]
    c6, xs, e6 = r.run(core, xa + ["--state-out", "x1_state.bin"], f"{core}_X1_export")
    c7, xd, e7 = r.run(core, xa + ["--state-in", "x1_state.bin"], f"{core}_X1_import")
    if xs and xd and c6 == 0 and c7 == 0:
        same = xs["final_state"] == xd["final_state"] and xs["wram_hash"] == xd["wram_hash"]
        record("X1", "PASS" if same else "FAIL",
               {"export_final": xs["final_state"], "import_final": xd["final_state"],
                "wram_equal": xs["wram_hash"] == xd["wram_hash"]})
    else:
        record("X1", "FAIL", {"exit": [c6, c7], "stderr": e6 + e7})

    c8, bench, e8 = r.run(core, ["bench", "--frames", "20000", "--iters", "2000"], f"{core}_B1")
    record("B1", "MEASURED" if (c8 == 0 and bench) else "FAIL",
           {"bench": bench, "stderr": "" if c8 == 0 else e8})

    c9, fz, e9 = r.run(core, ["fuzzstate", "--iters", "3000", "--seed", "7"], f"{core}_F1")
    if c9 == 0 and fz and fz.get("completed"):
        record("F1", "PASS", {"fuzz": fz})
    else:
        record("F1", "FAIL", {"exit": c9, "fuzz": fz, "stderr_tail": e9[-600:]})
    return res


def cmd_run(args: argparse.Namespace) -> int:
    stamp = dt.datetime.now().strftime("%Y%m%d-%H%M%S")
    out = Path(args.out or ROOT / "tools" / "engine_eval" / "results" / "raw" /
               f"{args.platform}-{stamp}")
    out.mkdir(parents=True, exist_ok=True)
    cores = args.cores.split(",")
    runner = Runner(Path(args.bin_dir).resolve(), out, args.adb)
    runner.prepare(cores)
    rom_sha = hashlib.sha256(ROM.read_bytes()).hexdigest()
    git_sha = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"],
                             capture_output=True, text=True).stdout.strip()
    summary = {
        "platform": args.platform, "date": dt.datetime.now().isoformat(timespec="seconds"),
        "host": host_platform.platform(), "adb_serial": args.adb, "git_head": git_sha,
        "rom": ROM.name, "rom_sha256": rom_sha, "frames": args.frames, "cores": [],
    }
    for core in cores:
        summary["cores"].append(evaluate_core(runner, core, args.frames))
    result_file = out / "summary.json"
    result_file.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    failed = [(c["core"], k) for c in summary["cores"] for k, v in c["tests"].items()
              if v["verdict"] == "FAIL"]
    print(f"results: {result_file}")
    print(f"failed: {failed if failed else 'none'}")
    return 1 if failed else 0


def cmd_compare(args: argparse.Namespace) -> int:
    a = json.loads(Path(args.a).read_text(encoding="utf-8"))
    b = json.loads(Path(args.b).read_text(encoding="utf-8"))
    print(f"A={a['platform']}  B={b['platform']}  frames={a['frames']}/{b['frames']}")
    if a["rom_sha256"] != b["rom_sha256"] or a["frames"] != b["frames"]:
        print("not comparable: different ROM or frame count")
        return 2
    status = 0
    for ca in a["cores"]:
        cb = next((c for c in b["cores"] if c["core"] == ca["core"]), None)
        if not cb or "run" not in ca["tests"]["D1"] or "run" not in cb["tests"]["D1"]:
            print(f"  {ca['core']}: missing D1 data")
            status = 1
            continue
        ra, rb = ca["tests"]["D1"]["run"], cb["tests"]["D1"]["run"]
        diffs = [k for k in KEYS_D1 if ra[k] != rb[k]]
        print(f"  {ca['core']:9s} cross-platform D1: {'IDENTICAL' if not diffs else 'DIFF ' + str(diffs)}")
        status |= bool(diffs)
    return status


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--bin-dir", required=True)
    r.add_argument("--platform", required=True)
    r.add_argument("--frames", type=int, default=100000)
    r.add_argument("--cores", default="fceumm,quicknes,nestopia")
    r.add_argument("--adb")
    r.add_argument("--out")
    c = sub.add_parser("compare")
    c.add_argument("a")
    c.add_argument("b")
    args = ap.parse_args()
    return cmd_run(args) if args.cmd == "run" else cmd_compare(args)


if __name__ == "__main__":
    sys.exit(main())
