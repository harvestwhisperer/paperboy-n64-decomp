#!/usr/bin/env python3
"""Play the same inputs on the matching ROM and on moved ones, and compare their screenshots.

    tools/emu/boot_test.py [-v VERSION] [-s SCRIPT] [LAYOUT ...]    (default: every shift layout)

Runs mupen64plus without a window, one process per ROM side by side, each on one core with its own
save and config folders. SCRIPT (tools/emu/boot.input) is the button script that input_script.c
documents. The
emulator drops a screenshot asked for while the game draws nothing, the same ones for every ROM, so
shots go by number. Output: build/<ver>/emu/<layout>/ (shots, logs) and build/<ver>/emu/sheet.png, a row
per ROM for every COLS screenshots. Exit status 1 when a run fails or a screenshot differs from the matching ROM's by more
than LIMIT (mean difference per channel, 0-255).
"""
from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageStat

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "tools/emu/input_script.c"
PLUGIN = ROOT / "build/emu/mupen64plus-input-script.so"
LIMIT = 4.0
COLS = 10
MIN_SHOTS = 12
TIMEOUT = 240


def run(rom: Path, out: Path, script: Path, core: int) -> list[Path]:
    if out.exists():
        shutil.rmtree(out)
    for d in ("shots", "save", "config"):
        (out / d).mkdir(parents=True)
    log = out / "harness.log"
    cmd = ["taskset", "-c", str(core), "nice", "-n", "19", "mupen64plus", "--nosaveoptions", "--noosd",
           "--configdir", str(out / "config"), "--sshotdir", str(out / "shots"),
           "--gfx", "mupen64plus-video-glide64mk2", "--input", str(PLUGIN),
           "--set", f"Core[SaveSRAMPath]={out / 'save'}", "--set", f"Core[SaveStatePath]={out / 'save'}",
           "--audio", "dummy", "--nospeedlimit", str(rom)]
    env = dict(os.environ, M64H_SCRIPT=str(script), M64H_LOG=str(log), SDL_VIDEODRIVER="offscreen")
    try:
        p = subprocess.run(cmd, env=env, capture_output=True, text=True, timeout=TIMEOUT)
        (out / "mupen64plus.log").write_text(p.stdout + p.stderr)
    except subprocess.TimeoutExpired:
        print(f"{out.name}: no end after {TIMEOUT} s (see {log})")
    return sorted((out / "shots").glob("*.png"))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="us")
    ap.add_argument("-s", "--script", type=Path, default=ROOT / "tools/emu/boot.input")
    ap.add_argument("layouts", nargs="*", default=["shift", "shift-pad", "shift-scatter"],
                    help="`none`: the matching ROM alone")
    a = ap.parse_args()
    if not PLUGIN.exists() or PLUGIN.stat().st_mtime < SRC.stat().st_mtime:
        PLUGIN.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["cc", "-shared", "-fPIC", "-O2", "-o", str(PLUGIN), str(SRC), "-ldl"], check=True)
    base = ROOT / "build" / a.version
    roms = {"matching": base, **{la: base / la for la in a.layouts if la != "none"}}
    cores = sorted(os.sched_getaffinity(0))[-len(roms):]
    with ThreadPoolExecutor(len(roms)) as ex:
        shots = dict(zip(roms, ex.map(lambda kv: run(kv[0][1] / f"paperboy.{a.version}.z64",
                                                     base / "emu" / kv[0][0], a.script.resolve(), kv[1]),
                                      zip(roms.items(), cores))))
    bad = 0
    want = len(shots["matching"])
    if want < MIN_SHOTS:
        print(f"matching: only {want} screenshots; the script did not play (see its harness.log)")
        bad += 1
    blocks = max(1, (max(map(len, shots.values())) + COLS - 1) // COLS)
    sheet = Image.new("RGB", (160 * COLS, 130 * len(roms) * blocks))
    for row, (la, pngs) in enumerate(shots.items()):
        if len(pngs) != want:
            print(f"{la}: {len(pngs)} screenshots, the matching ROM {want}")
            bad += 1
        diffs = []
        for i, png in enumerate(pngs):
            im = Image.open(png).convert("RGB")
            x, y = 160 * (i % COLS), 130 * (i // COLS * len(roms) + row)
            sheet.paste(im.resize((160, 120)), (x, y + 10))
            ImageDraw.Draw(sheet).text((x + 2, y - 1), f"{la} {i}")
            if i < want:
                ref = Image.open(shots["matching"][i]).convert("RGB")
                diffs.append(sum(ImageStat.Stat(ImageChops.difference(ref, im)).mean) / 3)
        over = [f"{i}: {d:.1f}" for i, d in enumerate(diffs) if d > LIMIT]
        bad += bool(over)
        print(f"{la}: {len(pngs)} screenshots, largest difference {max(diffs, default=0):.2f}"
              + (f"; DIFFERENT: {', '.join(over)}" if over else ""))
    sheet.save(base / "emu/sheet.png")
    print(f"sheet: {(base / 'emu/sheet.png').relative_to(ROOT)}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
