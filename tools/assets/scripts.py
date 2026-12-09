"""OBB object behaviour scripts as readable text, with a JSON index.

Writes `scripts/<archive path>.txt` for every .OBB: its sections as `Obb_Load`
(src/seg2/obb_loader.cpp) reads them, and each expression and trigger script compiled the way
`Obb_CompileScript` compiles it, then split into statements with the argument counts of
`ScriptedObject::interpret` (src/seg2/scripted_object.cpp; helper _obb.py). Every name is the
game's own (gObbKeywords, keywords/OBB.tsv, the context of each place). `scripts/index.json`
lists per file its variables, regions, effects, timers, groups, paths, motion and behaviour
states and trigger keys, and cross-references (events, classes, effects, motion states,
animation states, opcodes -> files). A file fails if the loader replay or the compiler's size
check does not hold, or a statement does not fit interpret's argument counts.
Format: research/assets/scripts.md.
"""
from __future__ import annotations

import json
from collections import defaultdict
from pathlib import Path

import _obb
import gol_bin
import jamfs
from extract import Result

KIND = "scripts"
ORDER = 30
DOC = "scripts/GAMEDATA/.../<file>.OBB.txt: object behaviour scripts as readable text; index.json"

TICK_MS = 0x21  # Obb_Load: timer times x 0x21 (33 ms frames)


class Names:
    def __init__(self):
        self.ctx = {c: [gol_bin.load_keys("OBB", x) for x in ctxs] for c, ctxs in _obb.CTX.items()}

    def __call__(self, ctx, v):
        for table in self.ctx[ctx]:
            if v in table:
                return table[v]
        return f"k{v:02x}"


def _q(s):
    return '"' + (s or "").replace("\\", "\\\\").replace('"', '\\"') + '"'


def _num(v):
    return f"{v:g}" if isinstance(v, float) else str(v)


def _secs(n):
    return f"{n * TICK_MS / 1000:g} s"


class Renderer:
    def __init__(self, o: _obb.Obb, names: Names):
        self.o = o
        self.n = names

    def ref(self, kind, i, items, label):
        name = items[i] if 0 <= i < len(items) else None
        if isinstance(name, dict):
            name = name.get("name")
        return f"{kind}{i}" + (f"({label(name)})" if name is not None else "")

    def var(self, i):
        if i < len(self.o.variables):
            return f"V{i}({self.n('var', self.o.variables[i][0])})"
        return f"V{i}(?)"  # readArg clamps the index to the last variable

    def arg(self, tag, raw, op=None):
        sv = raw - 256 if isinstance(raw, int) and raw >= 128 else raw
        o = self.o
        if tag == _obb.V:
            return self.var(raw)
        if tag == _obb.S:
            return "S" + _q(raw)
        if tag == _obb.T:
            return self.ref("T", sv, o.timers, _q)
        if tag == _obb.F:
            return self.ref("F", sv, o.effects, _q)
        if tag == _obb.G:
            return self.ref("G", sv, o.groups, _q)
        if tag == _obb.P:
            return self.ref("P", sv, o.paths, _q)
        if tag == _obb.R:
            return self.ref("R", sv, o.regions, _q)
        if tag == _obb.I and op in _obb.SENDS:
            return f"I{sv}({self.n('event', 0x5A + sv)})"
        return f"I{sv}"

    def state(self, i):
        if i < len(self.o.behaviors):
            return f"{i} ({self.n('anim', self.o.behaviors[i][1])})"
        return f"{i} (no such state: enterBehavior ignores it)"

    def stmt(self, op, pay, args):
        name = self.n("op", op)
        if op == _obb.B:
            return f"{name} {self.state(pay)}"
        if op == _obb.E:
            ok = "" if pay < len(self.o.expressions) else " (no such expression)"
            return f"{name} {pay}{ok}"
        if op == _obb.EVENT:
            return f"{name} {self.n('event', pay)}"
        if op == _obb.V:
            return f"{name} {self.n('var', pay)}"  # select the variable with that id
        if op in (_obb.P, _obb.R, _obb.I, _obb.G, _obb.T, _obb.F):
            return f"{name} {pay - 256 if pay >= 128 else pay}"
        if op == _obb.S:
            return f"{name} {_q(pay)}"
        return " ".join([name] + [self.arg(t, v, op) for t, v in args])

    def body(self, code, indent):
        stmts, problems = _obb.disasm(code)
        lines = []
        depth = 0
        for op, pay, args in stmts:
            if op in (_obb.ENDIF, _obb.ELSE, _obb.ELSEIF) or op in _obb.TESTS:
                depth = 0
            lines.append("  " * (indent + depth) + self.stmt(op, pay, args))
            if op in _obb.TESTS or op in (_obb.ELSE, _obb.ELSEIF):
                depth = 1
        return lines or ["  " * indent + "-"], problems

    def render(self, path):
        o, n = self.o, self.n
        out = [f"# {path}: object behaviour script (Obb_Load)", ""]
        problems = []
        for sec in o.order:
            title = n("file", sec)
            if sec == _obb.VARIABLES:
                out.append(f"{title}  # V<i>: id = initial value")
                for i, (t, v) in enumerate(o.variables):
                    out.append(f"  V{i} {n('var', t)} = {v}")
            elif sec == _obb.REGIONS:
                out.append(f"{title}  # spheres")
                for i, r in enumerate(o.regions):
                    w = []
                    if r["radius"] is not None:
                        w.append(f"Radius {_num(r['radius'])}")
                    if r["position"] is not None:
                        w.append("Position " + " ".join(_num(x) for x in r["position"]))
                    if r["attached"] is not None:
                        w.append(("Global", "Local")[r["attached"]])
                    out.append(f"  R{i} {_q(r['name'])}: " + ", ".join(w))
            elif sec == _obb.EFFECTS:
                out.append(f"{title}  # MASTER.EDB effects")
                for i, e in enumerate(o.effects):
                    out.append(f"  F{i} {_q(e)}")
            elif sec == _obb.TIMERS:
                out.append(f"{title}  # times in 33 ms ticks")
                for i, t in enumerate(o.timers):
                    out.append(f"  T{i} {_q(t['name'])}: EVENT {n('event', t['event'])}, Time {t['time']} "
                               f"({_secs(t['time'])}), LoopTime {t['period']}, LoopCount {t['repeat']}")
            elif sec == _obb.GROUPS:
                out.append(title)
                for i, g in enumerate(o.groups):
                    ids = f", IDs {g['ids']}" if g["ids"] is not None else ""
                    out.append(f"  G{i} {_q(g['name'])}: Class {_q(g['class'])}, G {g['g']}{ids}")
            elif sec == _obb.PATHS:
                out.append(title)
                for i, p in enumerate(o.paths):
                    w = [{1: "Global", 0: "Local"}.get(p["global"]), {1: "Fixed", 2: "Spline", 3: "Loose"}.get(p["type"])]
                    out.append(f"  P{i} {_q(p['name'])}: " + ", ".join(x for x in w if x))
            elif sec == _obb.MOTIONSTATES:
                out.append(f"{title}  # M<i>: the action of a behaviour state (MotionStateFactory)")
                for i, m in enumerate(o.motions):
                    out.append(f"  M{i} {n('motion', m)}")
            elif sec == _obb.BEHAVIORSTATES:
                out.append(f"{title}  # B<i>: MotionState, AnimationState")
                for i, (m, a) in enumerate(o.behaviors):
                    ms = n("motion", o.motions[m]) if m < len(o.motions) else "?"
                    out.append(f"  B{i} M{m}({ms}) {n('anim', a)}")
            elif sec == _obb.EXPRESSIONS:
                out.append(f"{title}  # E<i>: run by E i")
                for i, s in enumerate(o.expressions):
                    out.append(f"  E{i}:")
                    lines, pr = self.body(_obb.expression_body(s.code), 2)
                    out += lines
                    problems += [f"E{i} {p}" for p in pr]
            elif sec == _obb.TRIGGERSCRIPTS:
                out.append(f"{title}  # on a message: the code of the current behaviour state")
                for i, s in enumerate(o.triggers):
                    head = f"  on {n('event', s.event) if s.event is not None else '?'}"
                    if s.group is not None and s.group != 0xFF:
                        head += f" from {self.ref('G', s.group, o.groups, _q)}"
                    if s.region is not None and s.region != 0xFF:
                        head += f" in {self.ref('R', s.region, o.regions, _q)}"
                    out.append(head + ":")
                    for first, cnt, code in _obb.trigger_entries(s.code):
                        states = f"B{first}" if cnt == 1 else f"B{first}-B{first + cnt - 1}"
                        if not code:
                            out.append(f"    {states}: -")
                            continue
                        out.append(f"    {states}:")
                        lines, pr = self.body(code, 3)
                        out += lines
                        problems += [f"trigger {i} {states} {p}" for p in pr]
            else:
                out.append(f"{title}  # skipped by Obb_Load")
            out.append("")
        for note in o.notes:
            out.append(f"# note: {note}")
        return "\n".join(out).rstrip() + "\n", problems


# problems the data really has, documented in research/assets/scripts.md
KNOWN = {
    ("GAMEDATA/OBF/WAFROG.OBB", "E4 +0: opcode 0x75 has no case in interpret"),
    ("GAMEDATA/OBF/WAFROG.OBB", "E5 +0: opcode 0x75 has no case in interpret"),
    ("GAMEDATA/OBF/HCIGOR2.OBB", "E9 +1: opcode 0x44 has no case in interpret"),
}


def index_entry(o: _obb.Obb, n: Names):
    return {
        "variables": [{"id": n("var", t), "value": v} for t, v in o.variables],
        "regions": o.regions,
        "effects": o.effects,
        "timers": [dict(t, event=n("event", t["event"]) if t["event"] is not None else None) for t in o.timers],
        "groups": o.groups,
        "paths": o.paths,
        "motion_states": [n("motion", m) for m in o.motions],
        "behavior_states": [{"motion": m, "anim": n("anim", a)} for m, a in o.behaviors],
        "expressions": len(o.expressions),
        "triggers": [{"event": n("event", s.event) if s.event is not None else None,
                      "group": None if s.group in (None, 0xFF) else s.group,
                      "region": None if s.region in (None, 0xFF) else s.region,
                      "states": [[f, c] for f, c, code in _obb.trigger_entries(s.code) if code]}
                     for s in o.triggers],
    }


def extract(out: Path) -> Result:
    r = Result()
    names = Names()
    files = {}
    xref = {k: defaultdict(set) for k in ("events", "classes", "effects", "motion_states", "anim_states", "opcodes")}
    nstmt = 0
    for path in jamfs.by_ext("OBB"):
        try:
            o = _obb.load(jamfs.read(path))
            text, problems = Renderer(o, names).render(path)
        except (_obb.ObbError, gol_bin.DecodeError, ValueError, IndexError) as e:
            r.problems.append(f"{path}: {e}")
            continue
        r.problems += [f"{path}: {p}" for p in problems if (path, p) not in KNOWN]
        dest = out / f"{path}.txt"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(text)
        files[path] = index_entry(o, names)
        for s in o.triggers:
            if s.event is not None:
                xref["events"][names("event", s.event)].add(path)
        for t in o.timers:
            if t["event"] is not None:
                xref["events"][names("event", t["event"])].add(path)
        for g in o.groups:
            xref["classes"][g["class"]].add(path)
        for e in o.effects:
            xref["effects"][e].add(path)
        for m in o.motions:
            xref["motion_states"][names("motion", m)].add(path)
        for _, a in o.behaviors:
            xref["anim_states"][names("anim", a)].add(path)
        bodies = [_obb.expression_body(s.code) for s in o.expressions]
        bodies += [c for s in o.triggers for _, _, c in _obb.trigger_entries(s.code)]
        for b in bodies:
            stmts, _ = _obb.disasm(b)
            nstmt += len(stmts)
            for op, _, _ in stmts:
                xref["opcodes"][names("op", op)].add(path)
    index = {"files": files}
    index.update({k: {name: sorted(v) for name, v in sorted(d.items(), key=lambda kv: str(kv[0]))}
                  for k, d in xref.items()})
    out.mkdir(parents=True, exist_ok=True)
    (out / "index.json").write_text(json.dumps(index, indent=1) + "\n")
    r.summary = f"{len(files)} scripts, {nstmt} statements"
    return r
