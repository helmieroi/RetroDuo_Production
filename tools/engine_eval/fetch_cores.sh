#!/usr/bin/env bash
# Fetch the NES engine candidates evaluated in P00 at pinned commits.
# Sources land in third_party_eval/ (git-ignored): nothing third-party is
# committed before ADR-001 is approved. Re-running is idempotent.
#
# Usage: tools/engine_eval/fetch_cores.sh [dest_dir]
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
DEST="${1:-$ROOT/third_party_eval}"

# name|url|commit  (commits resolved 2026-12-15, see ADR-001)
CANDIDATES=(
  # 0ldsk00l/nestopia is now win32-GUI only; core upstream = gitlab.com/jgemu/nestopia,
  # libretro port = libretro/nestopia (evaluated here).
  "nestopia-libretro|https://github.com/libretro/nestopia.git|d071ee07c39b5501bb7de5122beae05e11649fc6"
  "fceumm|https://github.com/libretro/libretro-fceumm.git|fb919fb6fa881aaa6279b765d480220579e5c606"
  "quicknes|https://github.com/libretro/QuickNES_Core.git|26bb785c9deddb66a17717b21bb4e328f03ade32"
  "agnes|https://github.com/kgabis/agnes.git|0e4220b084c467e39c04805d955e78c463feadd0"
  # SourMesen/Mesen2 is archived (mid-2025); active fork is nesdev-org/MesenCE (desk review only).
  "mesence|https://github.com/nesdev-org/MesenCE.git|775651628f7c7339f22200746d80114ca6ba0deb"
  "libretro-common|https://github.com/libretro/libretro-common.git|ae22debd425c33fe355ac2e51d9a140d7e8b3fa6"
)

mkdir -p "$DEST"
for entry in "${CANDIDATES[@]}"; do
  IFS='|' read -r name url commit <<<"$entry"
  dir="$DEST/$name"
  if [ -d "$dir/.git" ] && [ "$(git -C "$dir" rev-parse HEAD)" = "$commit" ]; then
    echo "[ok]    $name @ $commit"
    continue
  fi
  rm -rf "$dir"
  git init -q "$dir"
  git -C "$dir" remote add origin "$url"
  git -C "$dir" -c protocol.version=2 fetch -q --depth 1 origin "$commit"
  git -C "$dir" -c advice.detachedHead=false checkout -q FETCH_HEAD
  actual="$(git -C "$dir" rev-parse HEAD)"
  if [ "$actual" != "$commit" ]; then
    echo "[FAIL]  $name: expected $commit got $actual" >&2
    exit 1
  fi
  echo "[fetch] $name @ $commit"
done
