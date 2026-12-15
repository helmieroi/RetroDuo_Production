#!/usr/bin/env python3
"""Generate the RetroDuo determinism test ROM (iNES, mapper 0 / NROM-128).

Copyright (c) 2026 SwiftUp Solutions. Original work written for RetroDuo:
no third-party code, graphics or music. Internal test asset (not shipped in
the release build); licence of the repository applies, see ADR-001.

Why a synthetic ROM: P00 needs a test ROM whose redistribution rights are
certain. This program exercises what netplay determinism depends on:
  * CPU: arithmetic, branches, stack, zero-page/absolute/indexed addressing;
  * PPU: NMI every frame, OAM DMA, VRAM writes, palette, scrolling, sprites;
  * APU: pulse, triangle and noise register writes, frame-counter mode;
  * Input: both controller ports read every frame through $4016/$4017.
Inputs are folded into an LFSR and into RAM, so any input or timing
divergence between two runs propagates into the emulated state.

Usage: python -I tools/testrom/make_testrom.py [output.nes]
Prints the SHA-256 of the produced ROM; the output is byte-for-byte
reproducible.
"""
from __future__ import annotations

import hashlib
import sys
from pathlib import Path

# --- minimal 6502 assembler -------------------------------------------------

OPCODES = {
    ("LDA", "imm"): 0xA9, ("LDA", "zp"): 0xA5, ("LDA", "abs"): 0xAD,
    ("LDA", "absx"): 0xBD, ("LDA", "absy"): 0xB9, ("LDA", "zpx"): 0xB5,
    ("LDX", "imm"): 0xA2, ("LDX", "zp"): 0xA6, ("LDX", "abs"): 0xAE,
    ("LDY", "imm"): 0xA0, ("LDY", "zp"): 0xA4,
    ("STA", "zp"): 0x85, ("STA", "abs"): 0x8D, ("STA", "absx"): 0x9D,
    ("STA", "absy"): 0x99, ("STA", "zpx"): 0x95,
    ("STX", "zp"): 0x86, ("STX", "abs"): 0x8E,
    ("STY", "zp"): 0x84, ("STY", "abs"): 0x8C,
    ("TAX", "imp"): 0xAA, ("TXA", "imp"): 0x8A, ("TAY", "imp"): 0xA8,
    ("TYA", "imp"): 0x98, ("TXS", "imp"): 0x9A,
    ("INX", "imp"): 0xE8, ("INY", "imp"): 0xC8, ("DEX", "imp"): 0xCA,
    ("DEY", "imp"): 0x88,
    ("INC", "zp"): 0xE6, ("DEC", "zp"): 0xC6,
    ("ADC", "imm"): 0x69, ("ADC", "zp"): 0x65, ("SBC", "imm"): 0xE9,
    ("CLC", "imp"): 0x18, ("SEC", "imp"): 0x38,
    ("AND", "imm"): 0x29, ("ORA", "imm"): 0x09, ("EOR", "imm"): 0x49,
    ("EOR", "zp"): 0x45,
    ("ASL", "acc"): 0x0A, ("LSR", "acc"): 0x4A, ("ROL", "zp"): 0x26,
    ("ROL", "acc"): 0x2A,
    ("CMP", "imm"): 0xC9, ("CMP", "zp"): 0xC5, ("CPX", "imm"): 0xE0,
    ("BIT", "abs"): 0x2C,
    ("BPL", "rel"): 0x10, ("BMI", "rel"): 0x30, ("BNE", "rel"): 0xD0,
    ("BEQ", "rel"): 0xF0, ("BCC", "rel"): 0x90, ("BCS", "rel"): 0xB0,
    ("JMP", "abs"): 0x4C, ("JSR", "abs"): 0x20, ("RTS", "imp"): 0x60,
    ("RTI", "imp"): 0x40, ("PHA", "imp"): 0x48, ("PLA", "imp"): 0x68,
    ("SEI", "imp"): 0x78, ("CLD", "imp"): 0xD8, ("NOP", "imp"): 0xEA,
}
SIZES = {"imp": 1, "acc": 1, "imm": 2, "zp": 2, "zpx": 2, "rel": 2,
         "abs": 3, "absx": 3, "absy": 3}


class Assembler:
    def __init__(self, origin: int) -> None:
        self.origin = origin
        self.pc = origin
        self.items: list[tuple] = []
        self.labels: dict[str, int] = {}

    def label(self, name: str) -> None:
        if name in self.labels:
            raise ValueError(f"duplicate label {name}")
        self.labels[name] = self.pc

    def op(self, mnemonic: str, mode: str = "imp", operand=None) -> None:
        if (mnemonic, mode) not in OPCODES:
            raise ValueError(f"unsupported {mnemonic} {mode}")
        self.items.append(("op", self.pc, mnemonic, mode, operand))
        self.pc += SIZES[mode]

    def data(self, values: bytes) -> None:
        self.items.append(("data", self.pc, bytes(values)))
        self.pc += len(values)

    def resolve(self, operand) -> int:
        if isinstance(operand, str):
            return self.labels[operand]
        return operand

    def assemble(self) -> bytes:
        out = bytearray()
        for item in self.items:
            if item[0] == "data":
                out += item[2]
                continue
            _, pc, mnemonic, mode, operand = item
            out.append(OPCODES[(mnemonic, mode)])
            if mode in ("imp", "acc"):
                continue
            value = self.resolve(operand)
            if mode == "rel":
                offset = value - (pc + 2)
                if not -128 <= offset <= 127:
                    raise ValueError(f"branch out of range at {pc:04X}")
                out.append(offset & 0xFF)
            elif mode in ("imm", "zp", "zpx"):
                if not 0 <= value <= 0xFF:
                    raise ValueError(f"8-bit operand overflow at {pc:04X}")
                out.append(value)
            else:
                out += value.to_bytes(2, "little")
        return bytes(out)


# --- program ---------------------------------------------------------------

NMI_COUNT, PAD1, PAD2, SEED = 0x00, 0x01, 0x02, 0x03
X1, Y1, X2, Y2 = 0x04, 0x05, 0x06, 0x07
NT_LO, NT_HI, TILE, SCROLL_X, SCROLL_Y, FREQ = 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D
COUNT_LO, COUNT_HI = 0x0E, 0x0F

PALETTE = bytes([
    0x0F, 0x11, 0x21, 0x31, 0x0F, 0x16, 0x26, 0x36,
    0x0F, 0x19, 0x29, 0x39, 0x0F, 0x13, 0x23, 0x33,
    0x0F, 0x15, 0x25, 0x35, 0x0F, 0x1A, 0x2A, 0x3A,
    0x0F, 0x17, 0x27, 0x37, 0x0F, 0x12, 0x22, 0x32,
])


def build_prg() -> bytes:
    a = Assembler(0xC000)

    # RESET: standard init, two vblank waits, clear RAM, load palette.
    a.label("reset")
    a.op("SEI"); a.op("CLD")
    a.op("LDX", "imm", 0x40); a.op("STX", "abs", 0x4017)   # APU frame IRQ off
    a.op("LDX", "imm", 0xFF); a.op("TXS")
    a.op("INX")                                            # X = 0
    a.op("STX", "abs", 0x2000); a.op("STX", "abs", 0x2001)
    a.op("STX", "abs", 0x4010)                             # DMC IRQ off
    a.op("BIT", "abs", 0x2002)
    a.label("vwait1")
    a.op("BIT", "abs", 0x2002); a.op("BPL", "rel", "vwait1")
    a.op("LDA", "imm", 0x00); a.op("TAX")
    a.label("clear")
    for page in range(8):
        a.op("STA", "absx", page * 0x100)
    a.op("INX"); a.op("BNE", "rel", "clear")
    a.label("vwait2")
    a.op("BIT", "abs", 0x2002); a.op("BPL", "rel", "vwait2")
    a.op("LDA", "imm", 0x3F); a.op("STA", "abs", 0x2006)
    a.op("LDA", "imm", 0x00); a.op("STA", "abs", 0x2006)
    a.op("LDX", "imm", 0x00)
    a.label("palette_loop")
    a.op("LDA", "absx", "palette"); a.op("STA", "abs", 0x2007)
    a.op("INX"); a.op("CPX", "imm", 32); a.op("BNE", "rel", "palette_loop")
    a.op("LDA", "imm", 0x0F); a.op("STA", "abs", 0x4015)   # APU channels on
    for addr, value in ((SEED, 0xA5), (X1, 0x40), (Y1, 0x60), (X2, 0xB0),
                        (Y2, 0x60), (NT_HI, 0x20), (NT_LO, 0x00)):
        a.op("LDA", "imm", value); a.op("STA", "zp", addr)
    a.op("LDA", "imm", 0x80); a.op("STA", "abs", 0x2000)   # NMI on
    a.op("LDA", "imm", 0x1E); a.op("STA", "abs", 0x2001)   # BG + sprites

    # Main loop: wait for NMI, read pads, update game logic.
    a.label("main")
    a.op("LDA", "zp", NMI_COUNT)
    a.label("wait_nmi")
    a.op("CMP", "zp", NMI_COUNT); a.op("BEQ", "rel", "wait_nmi")
    a.op("JSR", "abs", "read_pads")
    a.op("JSR", "abs", "update")
    a.op("JMP", "abs", "main")

    # read_pads: strobe, then 8 bits from each port (A first -> bit 7).
    a.label("read_pads")
    a.op("LDA", "imm", 0x01); a.op("STA", "abs", 0x4016)
    a.op("LDA", "imm", 0x00); a.op("STA", "abs", 0x4016)
    a.op("LDX", "imm", 0x08)
    a.label("read_loop")
    a.op("LDA", "abs", 0x4016); a.op("LSR", "acc"); a.op("ROL", "zp", PAD1)
    a.op("LDA", "abs", 0x4017); a.op("LSR", "acc"); a.op("ROL", "zp", PAD2)
    a.op("DEX"); a.op("BNE", "rel", "read_loop")
    a.op("RTS")

    # update: input-dependent LFSR, movement, OAM, RAM churn, PPU/APU params.
    a.label("update")
    a.op("LDA", "zp", SEED); a.op("ASL", "acc"); a.op("BCC", "rel", "no_tap")
    a.op("EOR", "imm", 0x1D)
    a.label("no_tap")
    a.op("EOR", "zp", PAD1); a.op("CLC"); a.op("ADC", "zp", PAD2)
    a.op("BNE", "rel", "seed_ok"); a.op("LDA", "imm", 0x01)  # never lock at 0
    a.label("seed_ok")
    a.op("STA", "zp", SEED)
    # Pad bit order after read: A B Select Start Up Down Left Right (bit7..0)
    for pad, xx, yy, tag in ((PAD1, X1, Y1, "p1"), (PAD2, X2, Y2, "p2")):
        for bit, target, action in ((0x01, xx, "INC"), (0x02, xx, "DEC"),
                                    (0x04, yy, "INC"), (0x08, yy, "DEC")):
            skip = f"{tag}_skip_{bit:02x}"
            a.op("LDA", "zp", pad); a.op("AND", "imm", bit)
            a.op("BEQ", "rel", skip); a.op(action, "zp", target)
            a.label(skip)
    for base, (yy, tile, attr, xx) in ((0x0200, (Y1, 1, 0, X1)),
                                        (0x0204, (Y2, 2, 1, X2))):
        a.op("LDA", "zp", yy); a.op("STA", "abs", base)
        a.op("LDA", "imm", tile); a.op("STA", "abs", base + 1)
        a.op("LDA", "imm", attr); a.op("STA", "abs", base + 2)
        a.op("LDA", "zp", xx); a.op("STA", "abs", base + 3)
    a.op("LDX", "zp", COUNT_LO)
    a.op("LDA", "zp", SEED); a.op("STA", "absx", 0x0300)
    a.op("EOR", "zp", X1); a.op("STA", "absx", 0x0400)
    a.op("EOR", "zp", Y2); a.op("STA", "absx", 0x0500)
    a.op("INC", "zp", NT_LO); a.op("BNE", "rel", "nt_no_carry")
    a.op("INC", "zp", NT_HI)
    a.label("nt_no_carry")
    a.op("LDA", "zp", NT_HI); a.op("CMP", "imm", 0x23); a.op("BNE", "rel", "nt_ok")
    a.op("LDA", "zp", NT_LO); a.op("CMP", "imm", 0xC0); a.op("BNE", "rel", "nt_ok")
    a.op("LDA", "imm", 0x00); a.op("STA", "zp", NT_LO)
    a.op("LDA", "imm", 0x20); a.op("STA", "zp", NT_HI)
    a.label("nt_ok")
    a.op("LDA", "zp", SEED); a.op("STA", "zp", TILE); a.op("STA", "zp", FREQ)
    a.op("LDA", "zp", X1); a.op("STA", "zp", SCROLL_X)
    a.op("LDA", "zp", Y2); a.op("AND", "imm", 0x7F); a.op("STA", "zp", SCROLL_Y)
    a.op("INC", "zp", COUNT_LO); a.op("BNE", "rel", "count_ok")
    a.op("INC", "zp", COUNT_HI)
    a.label("count_ok")
    a.op("RTS")

    # NMI: OAM DMA, one VRAM write, scroll, APU registers.
    a.label("nmi")
    a.op("PHA"); a.op("TXA"); a.op("PHA"); a.op("TYA"); a.op("PHA")
    a.op("LDA", "imm", 0x00); a.op("STA", "abs", 0x2003)
    a.op("LDA", "imm", 0x02); a.op("STA", "abs", 0x4014)
    a.op("LDA", "abs", 0x2002)
    a.op("LDA", "zp", NT_HI); a.op("STA", "abs", 0x2006)
    a.op("LDA", "zp", NT_LO); a.op("STA", "abs", 0x2006)
    a.op("LDA", "zp", TILE); a.op("STA", "abs", 0x2007)
    a.op("LDA", "zp", SCROLL_X); a.op("STA", "abs", 0x2005)
    a.op("LDA", "zp", SCROLL_Y); a.op("STA", "abs", 0x2005)
    a.op("LDA", "imm", 0x80); a.op("STA", "abs", 0x2000)
    a.op("LDA", "imm", 0xBF); a.op("STA", "abs", 0x4000)   # pulse 1
    a.op("LDA", "imm", 0x08); a.op("STA", "abs", 0x4001)
    a.op("LDA", "zp", FREQ); a.op("STA", "abs", 0x4002)
    a.op("LDA", "imm", 0xC1); a.op("STA", "abs", 0x4008)   # triangle
    a.op("LDA", "zp", SEED); a.op("STA", "abs", 0x400A)
    a.op("LDA", "imm", 0x3A); a.op("STA", "abs", 0x400C)   # noise
    a.op("LDA", "zp", SEED); a.op("AND", "imm", 0x0F); a.op("STA", "abs", 0x400E)
    a.op("LDA", "zp", COUNT_LO); a.op("AND", "imm", 0x0F)
    a.op("BNE", "rel", "no_retrigger")
    a.op("LDA", "imm", 0x09); a.op("STA", "abs", 0x4003)
    a.op("LDA", "imm", 0x0A); a.op("STA", "abs", 0x400B)
    a.op("LDA", "imm", 0x18); a.op("STA", "abs", 0x400F)
    a.label("no_retrigger")
    a.op("INC", "zp", NMI_COUNT)
    a.op("PLA"); a.op("TAY"); a.op("PLA"); a.op("TAX"); a.op("PLA")
    a.op("RTI")

    a.label("irq")
    a.op("RTI")

    a.label("palette")
    a.data(PALETTE)

    code = a.assemble()
    if len(code) > 0x4000 - 6:
        raise ValueError("program does not fit in 16 KiB")
    prg = bytearray([0xFF] * 0x4000)
    prg[: len(code)] = code
    vectors = (a.labels["nmi"], a.labels["reset"], a.labels["irq"])
    for i, vec in enumerate(vectors):
        prg[0x3FFA + 2 * i: 0x3FFC + 2 * i] = vec.to_bytes(2, "little")
    return bytes(prg)


def build_chr() -> bytes:
    """8 KiB of procedurally generated tiles (original, deterministic)."""
    chr_rom = bytearray()
    for tile in range(512):
        plane0 = bytes(((tile * 37 + row * 11) ^ (row << 4)) & 0xFF
                       for row in range(8))
        plane1 = bytes(((tile * 13) ^ (row * 29) ^ 0x5A) & 0xFF
                       for row in range(8))
        chr_rom += plane0 + plane1
    return bytes(chr_rom)


def build_rom() -> bytes:
    header = b"NES\x1a" + bytes([1, 1, 0x00, 0x00]) + bytes(8)
    return header + build_prg() + build_chr()


def main(argv: list[str]) -> int:
    root = Path(__file__).resolve().parent
    out = Path(argv[1]) if len(argv) > 1 else root / "retroduo_determinism.nes"
    rom = build_rom()
    out.write_bytes(rom)
    print(f"{out.name} {len(rom)} bytes sha256={hashlib.sha256(rom).hexdigest()}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
