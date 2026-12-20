"""The two BSP trees the game keeps beside its meshes, made to follow an edited mesh.

- A track model's `.BDB` (`BspTree`, src/seg2/bsp_tree.cpp): `world_model` gives every triangle of
  an edited mesh a leaf and writes the GDB's commands leaf by leaf. The tree's planes stay. A
  triangle the model had keeps its leaf; others go down the planes (world units: the GDB's scale
  applies) and are cut where they cross one, as the exporter's were. A leaf whose triangles did
  not change keeps its commands; the others get new ones, a new box, and more visible-leaf
  entries (`_see_more`).
- A collision volume's `.BVB` (`GolBoundingVolume`, src/seg2/gol_bounding_volume.cpp):
  `collision_tree` builds the nodes from the faces. The original tool's trees are the same kind
  (checked by cutting the faces down them), but it picked splitting faces from a sample of a face
  order the files do not keep, so a new tree is not the original one. `ray_test` replays the
  game's query on either.
"""
from __future__ import annotations

import math

import _model as M
from _gamedata import round_f32

CUT = 0.5           # world units a triangle may reach over a plane (the exporter's: up to 0.6)
EPS = 1e-4          # a point on a collision plane (the original tool: 1e-4 to 1e-5)
CANDIDATES = 64     # splitting faces tried per collision node
CUT_COST = 6        # faces of imbalance one cut face is worth
SOLID, EMPTY = "solid", "empty"


# ---------------------------------------------------------------- world models (BDB)
def leaf_of_triangles(model: dict, bdb: dict) -> list:
    """The leaf node of each triangle the model's commands draw, in their order."""
    runs = sorted((n["first"], n["first"] + n["count"], i) for i, n in enumerate(bdb["nodes"]) if n["leaf"])
    out = []
    for first, end, i in runs:
        for c in model["commands"][first:end]:
            if c[0] == "Faces":
                out += [i] * c[2]
    if len(out) != sum(c[2] for c in model["commands"] if c[0] == "Faces"):
        raise M.FormatError("the .BDB's leaves do not cover the model's commands")
    return out


def _cut(poly: list, dist: list) -> tuple:
    """A polygon's parts in front of and behind a plane; corners are tuples of numbers."""
    front, back = [], []
    for k, (a, da) in enumerate(zip(poly, dist)):
        b, db = poly[(k + 1) % len(poly)], dist[(k + 1) % len(poly)]
        if da >= 0:
            front.append(a)
        if da <= 0:
            back.append(a)
        if da * db < 0:
            # from the same end whichever way the edge runs, so neighbours get the same point
            (p, dp), (q, dq) = sorted([(a, da), (b, db)])
            t = dp / (dp - dq)
            m = tuple(x + t * (y - x) for x, y in zip(p, q))
            front.append(m)
            back.append(m)
    return front, back


def _drop(tri, nodes: list, root: int, scale: float) -> list:
    """[(leaf, triangle)]: a triangle of stored corners cut down the tree."""
    out = []
    todo = [(root, [tuple(map(float, p + st + col)) for p, st, col, _ in tri[1]])]
    while todo:
        i, poly = todo.pop()
        n = nodes[i]
        if not n["leaf"]:
            nx, ny, nz, d = n["plane"]
            dist = [(nx * c[0] + ny * c[1] + nz * c[2]) * scale + d for c in poly]
            if n["back"] is None or (n["front"] is not None and min(dist) >= -CUT
                                     and (max(dist) > CUT or sum(dist) >= 0)):
                todo.append((n["front"], poly))
            elif n["front"] is None or max(dist) <= CUT:
                todo.append((n["back"], poly))
            else:
                f, b = _cut(poly, dist)
                todo += [(n["back"], b), (n["front"], f)]
            continue
        corners = []
        for c in poly:
            r = tuple(round(x) for x in c)
            r = (r[:3], r[3:5], r[5:9], None)
            if not corners or r[0] != corners[-1][0]:
                corners.append(r)
        while len(corners) > 1 and corners[0][0] == corners[-1][0]:
            corners.pop()
        out += [(i, (tri[0], (corners[0], corners[k], corners[k + 1]))) for k in range(1, len(corners) - 1)]
    return out


def _gap(a: dict, b: dict) -> float:
    """The distance between two boxes."""
    return math.sqrt(sum(max(0.0, a["min"][k] - b["max"][k], b["min"][k] - a["max"][k]) ** 2 for k in range(3)))


def _overlap(a: dict, lo: list, hi: list) -> bool:
    return all(a["min"][k] <= hi[k] and lo[k] <= a["max"][k] for k in range(3))


def _see_more(nodes: list, bounds: list, old_bounds: list, grown: set, cleared: set) -> int:
    """Adds to the visible lists what an edit can have brought into view. The lists are the
    original tool's, mostly a matter of distance: no pair farther apart than the farthest that
    it listed is added, and the game still tests every entry's box against the frustum, far
    plane included. A leaf with new geometry is listed from everywhere in reach; where geometry
    went, so are the pairs that had it between them. Returns the number added."""
    leaves = [i for i, n in enumerate(nodes) if n["leaf"] and n["bound"] >= 0]
    box = {i: bounds[nodes[i]["bound"]] for i in leaves}
    old = {i: old_bounds[nodes[i]["bound"]] for i in leaves}
    reach = max((_gap(old[i], old[k]) for i in leaves for k in nodes[i]["visible"] if k in old), default=0.0)
    added = 0
    for i in leaves:
        seen = set(nodes[i]["visible"])
        if not seen:
            continue  # no list: the game draws the eye's leaf alone
        for k in leaves:
            if k == i or k in seen or _gap(box[i], box[k]) > reach:
                continue
            if k not in grown:
                lo = [min(box[i]["min"][a], box[k]["min"][a]) for a in range(3)]
                hi = [max(box[i]["max"][a], box[k]["max"][a]) for a in range(3)]
                if not any(_overlap(old[c], lo, hi) for c in cleared):
                    continue
            nodes[i]["visible"].append(k)
            added += 1
    return added


def world_model(model: dict, bdb: dict, materials: list, tris: list, partner: list, old: list, build,
                every: bool = False) -> tuple:
    """(the `model` JSON, the BDB's JSON, what was done) for the edited triangles `tris` (stored
    corners); partner[i]: the index in `old` (the model's triangles, in their order) of the one
    it is, or None. build(triangles) -> (vertices, faces, commands). every: new commands for
    all the leaves (the round-trip check)."""
    scale = 1.0 if model["scale"] is None else model["scale"]
    home = leaf_of_triangles(model, bdb)
    nodes = [dict(n) for n in bdb["nodes"]]
    content: dict = {i: [] for i, n in enumerate(nodes) if n["leaf"]}
    grown, cut = set(), 0
    for t, p in zip(tris, partner):
        if p is not None:
            content[home[p]].append(t)
            continue
        parts = _drop(t, nodes, bdb["root"], scale)
        cut += len(parts) > 1
        for leaf, part in parts:
            content[leaf].append(part)
            grown.add(leaf)
    kept = {p for p in partner if p is not None}
    cleared = {home[i] for i in range(len(old)) if i not in kept and len({c[0] for c in old[i][1]}) == 3}
    changed = set(content) if every else grown | cleared

    vertices, faces, commands = [], [], []
    bounds = [dict(b) for b in bdb["bounds"]]
    for i in sorted(content, key=lambda i: nodes[i]["first"]):
        n = nodes[i]
        run = model["commands"][n["first"]:n["first"] + n["count"]]
        n["first"] = len(commands)
        if i in changed:
            order = list(dict.fromkeys(c[1] for c in run if c[0] == "Material"))
            rank = {m: k for k, m in enumerate(order)}
            vs, fs, cs = build(sorted(content[i], key=lambda t: rank.get(t[0], len(order) + (t[0] or 0))))
            v0, f0 = len(vertices), len(faces)
            vertices += vs
            faces += fs
            commands += [["LoadVertices", c[1], c[2] + v0, c[3]] if c[0] == "LoadVertices" else
                         ["Faces", c[1] + f0, c[2]] if c[0] == "Faces" else c for c in cs]
            points = [c[0] for t in content[i] for c in t[1]]
            if points and n["bound"] >= 0 and not every:
                bounds[n["bound"]] = {
                    "min": [round_f32(min(p[k] for p in points) * scale) for k in range(3)],
                    "max": [round_f32(max(p[k] for p in points) * scale) for k in range(3)]}
        else:
            for c in run:
                if c[0] == "LoadVertices":
                    commands.append([c[0], c[1], len(vertices), c[3]])
                    vertices += model["vertices"][c[2]:c[2] + c[3]]
                elif c[0] == "Faces":
                    commands.append([c[0], len(faces), c[2]])
                    faces += model["faces"][c[1]:c[1] + c[2]]
                else:
                    commands.append(c)
        n["count"] = len(commands) - n["first"]
    if len(vertices) > 0xFFFF or len(faces) > 0xFFFF:
        raise M.FormatError(f"{len(vertices)} vertices, {len(faces)} triangles: at most 65535")

    seen = list(bdb["visibleLeaves"])
    added = 0
    if seen and (grown or cleared):
        for n in nodes:
            if n["leaf"]:
                n["visible"] = seen[n["vis_start"]:n["vis_start"] + n["vis_count"]]
        added = _see_more(nodes, bounds, bdb["bounds"], grown, cleared)
        if added:
            seen = []
            for n in sorted((n for n in nodes if n["leaf"] and n["vis_start"] >= 0), key=lambda n: n["vis_start"]):
                n["vis_start"], n["vis_count"] = len(seen), len(n["visible"])
                seen += n["visible"]
        for n in nodes:
            n.pop("visible", None)
    note = f"{len(grown | cleared)} of {len(content)} BSP leaves rebuilt, {cut} triangles cut, " \
           f"{added} visible-leaf entries added"
    return ({**model, "materials": materials, "vertices": vertices, "faces": faces, "commands": commands},
            {**bdb, "nodes": nodes, "bounds": bounds, "visibleLeaves": seen}, note)


# ---------------------------------------------------------------- collision volumes (BVB)
def face_plane(p) -> tuple | None:
    """(unit normal, d) of a triangle, its front the side it is seen counterclockwise from;
    None without an area."""
    a, b, c = p
    u, v = [b[k] - a[k] for k in range(3)], [c[k] - a[k] for k in range(3)]
    n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
    ln = math.hypot(*n)
    if ln < 1e-12:
        return None
    n = [x / ln for x in n]
    return n, -sum(n[k] * a[k] for k in range(3))


def collision_tree(vertices: list, faces: list) -> tuple:
    """(faces in their new order, nodes as the `volumes` JSON has them). A node holds the faces on
    its plane as one run; a face cut by a plane stays whole and is in the run of a node on each
    side (as in the original files). Faces without an area go last, in no node."""
    import numpy as np
    planes = [face_plane([vertices[v] for v in f[:3]]) for f in faces]
    normals = np.array([p[0] if p else (0.0, 0.0, 0.0) for p in planes])
    ds = np.array([p[1] if p else 0.0 for p in planes])
    nodes: list = []          # {"front", "back", "face", "on"}
    # fragments: (face, polygon); taken front side first, children numbered in pairs
    start = [(i, [tuple(map(float, vertices[v])) for v in f[:3]]) for i, f in enumerate(faces) if planes[i]]
    if not start:
        raise M.FormatError("no faces with an area")
    nodes.append(None)
    todo = [(0, start)]
    while todo:
        at, frags = todo.pop()
        ids = [i for i, _ in frags]
        points = np.array([p for _, poly in frags for p in poly])
        starts = np.cumsum([0] + [len(poly) for _, poly in frags[:-1]])
        tried = list(dict.fromkeys(ids))
        if len(tried) > CANDIDATES:
            tried = [tried[k * len(tried) // CANDIDATES] for k in range(CANDIDATES)]
        dist = points @ normals[tried].T + ds[tried]
        low, high = np.minimum.reduceat(dist, starts), np.maximum.reduceat(dist, starts)
        ahead, behind = high > EPS, low < -EPS
        cuts = (ahead & behind).sum(axis=0)
        cost = CUT_COST * cuts + np.abs((ahead & ~behind).sum(axis=0) - (behind & ~ahead).sum(axis=0))
        best = int(cost.argmin())
        face = tried[best]
        front, back, on = [], [], []
        for k, (i, poly) in enumerate(frags):
            if ahead[k, best] and behind[k, best]:
                d = dist[starts[k]:starts[k] + len(poly), best]
                f, b = _cut(poly, [0.0 if abs(x) <= EPS else float(x) for x in d])
                front.append((i, f))
                back.append((i, b))
            elif ahead[k, best]:
                front.append((i, poly))
            elif behind[k, best]:
                back.append((i, poly))
            else:
                on.append(i)
        on = [face] + [i for i in dict.fromkeys(on) if i != face]
        two_sided = any(float(normals[i] @ normals[face]) < 0 for i in on)
        node = {"front": SOLID, "back": SOLID if two_sided else EMPTY, "face": face, "on": on}
        nodes[at] = node
        for side, part in (("front", front), ("back", back)):
            if part:
                node[side] = len(nodes)
                nodes.append(None)
        if len(nodes) >= 0xFFFE:
            raise M.FormatError("more than 65533 BSP nodes")
        todo += [(node[side], part) for side, part in (("back", back), ("front", front)) if part]

    # the order of the faces: those that share a node together, so each node's are one run
    up = list(range(len(faces)))

    def top(i):
        while up[i] != i:
            up[i] = i = up[up[i]]
        return i

    for n in nodes:
        for i in n["on"][1:]:
            up[top(i)] = top(n["on"][0])
    groups: dict = {}
    for n in nodes:
        for i in n["on"]:
            groups.setdefault(top(i), {})[i] = None
    order = [i for g in groups.values() for i in g]
    place = {i: k for k, i in enumerate(order)}
    out = []
    for n in nodes:
        at = [place[i] for i in n["on"]]
        out.append({"front": n["front"], "back": n["back"],
                    "normal": [round(x * (1 << 30)) / (1 << 30) for x in planes[n["face"]][0]],
                    "faceStart": min(at), "faceCount": max(at) - min(at) + 1})
    rest = [i for i in range(len(faces)) if i not in place]
    return [list(faces[i]) for i in order + rest], out


def ray_test(vertices: list, faces: list, nodes: list, start, end) -> tuple | None:
    """GolBoundingVolume::rayTest: (the face hit, how far along the segment), or None."""
    def dist(n, p):
        v = vertices[faces[n["faceStart"]][0]]
        return sum((p[k] - v[k]) * n["normal"][k] for k in range(3))

    todo = [0]
    while todo:
        step = todo.pop()
        if isinstance(step, int):
            n = nodes[step]
            a = dist(n, start)
            todo.append((n, a))
            near = n["back"] if a <= 0 else n["front"]
            if isinstance(near, int):
                todo.append(near)
            continue
        n, a = step
        b = dist(n, end)
        if (a <= 0) == (b <= 0):
            continue
        t = abs(a) / (abs(a) + abs(b))
        hit = [start[k] + (end[k] - start[k]) * t for k in range(3)]
        for i in range(n["faceStart"], n["faceStart"] + n["faceCount"]):
            if _contains([vertices[v] for v in faces[i][:3]], hit):
                return i, t
        far = n["back"] if b <= 0 else n["front"]
        if isinstance(far, int):
            todo.append(far)
    return None


def _contains(tri, p) -> bool:
    """tri_contains_point: p (on the plane) inside the triangle, seen along its largest axis."""
    plane = face_plane(tri)
    if plane is None:
        return False
    drop = max(range(3), key=lambda k: abs(plane[0][k]))
    x, y = [k for k in range(3) if k != drop]
    s = [(b[x] - a[x]) * (p[y] - a[y]) - (b[y] - a[y]) * (p[x] - a[x]) for a, b in zip(tri, tri[1:] + tri[:1])]
    return all(v >= 0 for v in s) or all(v <= 0 for v in s)
