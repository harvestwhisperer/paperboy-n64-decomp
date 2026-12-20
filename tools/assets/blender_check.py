#!/usr/bin/env python3
"""The .glb import against real Blender: converts the model sets (`models`) and collision meshes
(`volumes`), has Blender open and export each one, and reads the exports back.

    python3 tools/assets/blender_check.py [NAME ...] [--edits] [--blender PATH] [--jobs 5] [--keep DIR]

NAME: stems (`STBASIC`) or directories (`TRACKS/STBASIC`); default all. Without --edits nothing
was changed, so every part must read back as the archive has it. --edits makes changes in
Blender instead (_blender_job.py) on a few sets, or the named ones, and checks what they build:
the mesh draws what was asked, and a track's BSP leaves, boxes and lists hold together.

Blender: --blender, $BLENDER, `blender` on the path, or under WSL the newest
`/mnt/c/Program Files/Blender Foundation/*/blender.exe`. It runs in the background with factory
settings; about a minute and a half for everything with five processes. Nothing is written
outside a temporary directory (--keep: DIR).
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import _bsp  # noqa: E402
import _import_glb as I  # noqa: E402
import _model as M  # noqa: E402
import jamfs  # noqa: E402
import models  # noqa: E402
import volumes  # noqa: E402

EDITED = ["TRACKS/STBASIC/STBASIC", "TRACKS/SBBASIC/SBBASIC", "TRACKS/FTTWO/FTTWO", "TRACKS/TTBASIC/TTBASIC",
          "TRACKS/STBASIC/COLLIDE", "TRACKOBJ/G/GORAMP", "AADOG", "HAHELL", "TOWDW", "ZAMK2"]


def find_blender(given: str | None) -> str:
    for c in (given, os.environ.get("BLENDER"), shutil.which("blender")):
        if c:
            return c
    found = sorted(Path("/mnt/c/Program Files/Blender Foundation").glob("*/blender.exe"),
                   key=lambda p: [int(x) for x in p.parent.name.split()[-1].split(".") if x.isdigit()])
    if not found:
        sys.exit("error: no Blender found; pass --blender or set BLENDER")
    return str(found[-1])


def run_blender(blender: str, jobs: list, tmp: Path, processes: int) -> list:
    """Runs [(input, output, edit)] through Blender; returns the problems."""
    windows = blender.lower().endswith(".exe")

    def path(p: Path) -> str:
        return subprocess.check_output(["wslpath", "-w", str(p)], text=True).strip() if windows else str(p)

    (tmp / "in").mkdir(parents=True, exist_ok=True)
    base, sep = path(tmp), "\\" if windows else "/"

    def inside(p: Path) -> str:
        return sep.join([base, *p.relative_to(tmp).parts])

    def run(k: int) -> list:
        mine = jobs[k::processes]
        if not mine:
            return []
        listing = tmp / f"jobs{k}.json"
        listing.write_text(json.dumps([[inside(a), inside(b), e] for a, b, e in mine]))
        r = subprocess.run([blender, "--background", "--factory-startup", "--python", path(HERE / "_blender_job.py"),
                            "--", inside(listing)], capture_output=True, text=True, errors="replace")
        (tmp / f"blender{k}.log").write_text(r.stdout + r.stderr)
        bad = [] if "JOBS DONE" in r.stdout else [f"Blender process {k} ended early: {(r.stdout + r.stderr)[-300:]}"]
        return bad + [f"{b.relative_to(tmp / 'out')}: Blender wrote nothing" for _, b, _ in mine if not b.exists()]

    for _, out, _ in jobs:
        out.parent.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(processes) as pool:
        return [p for ps in pool.map(run, range(processes)) for p in ps]


def _convert(job: tuple) -> str:
    """Writes one item's .glb; its name under in/ and out/."""
    tmp, item = job
    if isinstance(item, str):
        rel, data = f"{item}.glb", volumes._document(item)[0]
    else:
        rel, data = f"{item[0]}/{item[1]}.glb", models.convert_set(*item, [])[0]
    f = tmp / "in" / rel
    f.parent.mkdir(parents=True, exist_ok=True)
    f.write_bytes(data)
    return rel


def _read_back(job: tuple) -> list:
    """The parts of an item that its export changes."""
    data, item = job[0].read_bytes(), job[1]
    try:
        if isinstance(item, str):
            info = volumes._document(item)[1]
            return [] if volumes.read_bvb_glb(data, info) is info else ["the mesh reads as changed"]
        info = models.convert_set(*item, [])[1]
        return [f"its {p} reads as changed" for p in I.read_set(data, item[1], info) if p != "animationData"]
    except (I.ImportFailed, *models.ERRORS) as ex:
        return [f"{type(ex).__name__}: {ex}"]


def edits_for(item) -> list:
    """[(label, edit)] to try on a model set or collision mesh (_blender_job.EDITS)."""
    if not isinstance(item, str) and not jamfs.find(f"{item[0]}/{item[1]}.BDB"):
        return [("vertex", ["vertex", 0.1])]
    return [("vertex", ["vertex", 0.1]), ("cube", ["cube", 0.2]), ("delete", ["delete", 20])]


def count(label: str, before: list, after: list, bad: list) -> tuple:
    """(triangles added, triangles gone); appends to `bad` when they do not fit the edit."""
    pool: dict = {}
    for t in before:
        pool[t] = pool.get(t, 0) + 1
    kept = 0
    for t in after:
        if pool.get(t):
            pool[t] -= 1
            kept += 1
    added, gone = len(after) - kept, len(before) - kept
    if not {"vertex": added > 0 and 0 < gone <= 60, "cube": added >= 12 and not gone,
            "delete": not added and 0 < gone <= 20}[label]:
        bad.append(f"{added} triangles added, {gone} gone")
    return added, gone


def check_volume(label: str, data: bytes, path: str) -> tuple:
    """check_edit for a collision mesh: its new tree must find what a search of all faces finds."""
    info = volumes._document(path)[1]
    new = volumes.read_bvb_glb(data, info)
    if new is info:
        return ["the edit was not seen"], ""
    bad: list = []

    def triangles(j):
        out = []
        for f in j["faces"]:
            c = [tuple(j["vertices"][v]) for v in f[:3]]
            if len(set(c)) == 3:
                out.append((j["materials"][f[3]]["name"], min(tuple(c[k:] + c[:k]) for k in range(3))))
        return out

    added, gone = count(label, triangles(info), triangles(new), bad)
    new = volumes.new_nodes(new)
    M.read_bvb(M.write_bvb(new))
    wrong = {n: rays(j) for n, j in (("new", new), ("old", info))}
    if wrong["new"] > wrong["old"] + 3:
        bad.append(f"{wrong['new']} of 200 rays hit something else ({wrong['old']} in the original)")
    return bad, f"+{added} -{gone} faces, {len(new['nodes'])} nodes (was {len(info['nodes'])})"


def rays(j: dict, n: int = 200) -> int:
    """How many of n segments through the volume hit something else in its tree than the nearest
    face (the game's query does so now and then: it tests whole faces at each node)."""
    import random
    r = random.Random(1)
    v, faces = j["vertices"], j["faces"]
    planes = [_bsp.face_plane([v[i] for i in f[:3]]) for f in faces]
    lo, hi = ([fn(p[k] for p in v) for k in range(3)] for fn in (min, max))
    wrong = 0
    for k in range(n):
        a = [r.uniform(lo[i], hi[i]) for i in range(3)]
        b = [a[i] + r.uniform(-0.1, 0.1) * (hi[i] - lo[i]) for i in range(3)]
        if k % 2:
            a[2], b = hi[2] + 1, [a[0], a[1], lo[2] - 1]
        best = None
        for f, p in zip(faces, planes):
            if p is None:
                continue
            da, db = (sum(x * y for x, y in zip(p[0], q)) + p[1] for q in (a, b))
            if (da <= 0) != (db <= 0):
                t = abs(da) / (abs(da) + abs(db))
                if (best is None or t < best) and \
                        _bsp._contains([v[i] for i in f[:3]], [x + (y - x) * t for x, y in zip(a, b)]):
                    best = t
        hit = _bsp.ray_test(v, faces, j["nodes"], a, b)
        wrong += (hit is None) != (best is None) or (hit is not None and abs(hit[1] - best) > 1e-4)
    return wrong


def check_edit(label: str, data: bytes, item) -> tuple:
    """(problems, what happened) of one edited export."""
    if isinstance(item, str):
        return check_volume(label, data, item)
    d, stem, files = item
    info = models.convert_set(d, stem, files, [])[1]
    parts = I.read_set(data, stem, info)
    bad = []
    if extra := set(parts) - {"model", "bdb", "notes"}:
        bad.append(f"also changed: {', '.join(sorted(extra))}")
    if "model" not in parts:
        return bad + ["the edit was not seen"], ""
    new = M.read_gdb(M.write_gdb(parts["model"]))
    bones = len(info["skeleton"]) if any(c[0] == "Bone" for c in info["model"]["commands"]) else None
    before, after = (I.triangle_set([t for t in I.stored_triangles(m, bones) if not I.degenerate(t[1])])
                     for m in (M.read_gdb(M.write_gdb(info["model"])), new))
    added, gone = count(label, before, after, bad)
    if "bdb" in parts:
        bad += check_tree(parts["model"], parts["bdb"])
    size = len(M.write_gdb(parts["model"])), len(jamfs.read(files["GDB"]))
    return bad, f"+{added} -{gone} triangles, GDB {size[0]} bytes (was {size[1]}); " + "; ".join(parts.get("notes", []))


def check_tree(model: dict, bdb: dict) -> list:
    """A track's model and BSP tree: the leaves' runs stand alone and cover the commands once,
    their triangles are on their side of every plane above and inside their box."""
    out = []
    tree = M.read_bdb(M.write_bdb(bdb))
    scale = model["scale"] or 1.0
    used = [0] * len(model["commands"])
    for i, n in enumerate(tree.nodes):
        if not n.leaf:
            continue
        for k in range(n.first, n.first + n.count):
            used[k] += 1
        run = {**model, "commands": model["commands"][n.first:n.first + n.count]}
        if n.count and run["commands"][0][0] != "Material":
            out.append(f"leaf {i} starts without a material")
        # raises when a triangle uses a slot the run did not load
        tris = I.stored_triangles(M.read_gdb(M.write_gdb(run)), None)
        points = [[x * scale for x in c[0]] for t in tris for c in t[1]]
        lo, hi = tree.bounds[n.bound]
        if any(not lo[k] - 0.13 * max(1, scale * 8) <= p[k] <= hi[k] + 0.13 * max(1, scale * 8)
               for p in points for k in range(3)):
            out.append(f"leaf {i} reaches out of its box")
        c, up = i, n.parent
        while up is not None:
            q = tree.nodes[up]
            side = 1 if q.front == c else -1
            far = max((-side * (sum(a * b for a, b in zip(q.plane, p)) + q.plane[3]) for p in points), default=0)
            if far > _bsp.CUT + 1.5 * scale and far > 1.4:  # the exporter's own go to 1.33 (SBBASIC)
                out.append(f"leaf {i} reaches {far:.2f} over the plane of node {up}")
            c, up = up, q.parent
        seen = tree.vis[n.vis_start:n.vis_start + n.vis_count]
        if any(not tree.nodes[v].leaf for v in seen) or i in seen:
            out.append(f"leaf {i}: its visible list names {seen}")
    if set(used) != {1}:
        out.append("the leaves do not cover the commands once")
    return out


def _check_edit(job: tuple) -> tuple:
    path, label, item = job
    try:
        return check_edit(label, path.read_bytes(), item)
    except (I.ImportFailed, *models.ERRORS) as ex:
        return [f"{type(ex).__name__}: {ex}"], ""


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", metavar="NAME")
    ap.add_argument("--edits", action="store_true", help="change things in Blender and check the results")
    ap.add_argument("--blender", help="the Blender program")
    ap.add_argument("--jobs", type=int, default=5, help="Blender processes (default 5)")
    ap.add_argument("--keep", type=Path, help="keep the files in this directory")
    a = ap.parse_args()
    blender = find_blender(a.blender)
    items: list = sorted(models.model_sets()) + jamfs.by_ext("BVB")
    names = [n.upper() for n in (a.names or (EDITED if a.edits else []))]
    if names:
        def wanted(it):
            path = it.rpartition(".")[0] if isinstance(it, str) else f"{it[0]}/{it[1]}"
            return any(path.endswith("/" + n) or f"/{n}/" in path for n in names)
        items = [it for it in items if wanted(it)]
    if not items:
        ap.error("nothing of that name")
    t = time.time()
    with tempfile.TemporaryDirectory(prefix="blender-") as made:
        tmp = (a.keep or Path(made)).resolve()
        rels = list(jamfs.parallel(_convert, [(tmp, it) for it in items]))
        if a.edits:
            jobs, checks = [], []
            for rel, it in zip(rels, items):
                for label, edit in edits_for(it) if isinstance(it, str) or "GDB" in it[2] else []:
                    out = tmp / "out" / f"{rel[:-4]}.{label}.glb"
                    jobs.append((tmp / "in" / rel, out, edit))
                    checks.append((out, label, it))
        else:
            jobs = [(tmp / "in" / rel, tmp / "out" / rel, None) for rel in rels]
        problems = run_blender(blender, jobs, tmp, max(1, min(a.jobs, len(jobs))))
        if a.edits:
            checks = [c for c in checks if c[0].exists()]
            for (_, label, it), (bad, what) in zip(checks, jamfs.parallel(_check_edit, checks)):
                name = it if isinstance(it, str) else f"{it[0]}/{it[1]}"
                print(f"  {name} {label}: {what or 'failed'}")
                problems += [f"{name} {label}: {b}" for b in bad]
        else:
            done = [(j[1], it) for j, it in zip(jobs, items) if j[1].exists()]
            for (path, _), bad in zip(done, jamfs.parallel(_read_back, done)):
                problems += [f"{path.relative_to(tmp / 'out')}: {b}" for b in bad]
    for p in problems:
        print(f"  {p}")
    print(f"blender_check: {len(jobs)} files through Blender, {len(problems)} problems ({time.time() - t:.0f}s)")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
