"""OBB object behaviour scripts: the loader, the script compiler, a disassembler and a writer.

`load(data)` replays `Obb_Load` (src/seg2/obb_loader.cpp) on a file's tokens (gol_bin.Reader,
the values GolBinParser hands the game) and returns an `Obb`; each script block goes through
`compile_script`, which replays `Obb_CompileScript` and yields the same byte code the game
builds (CompiledScript::code). `disasm(code)` splits a code body into statements with the
argument counts of `ScriptedObject::interpret` (src/seg2/scripted_object.cpp; that function is
a NON_MATCHING draft, so an argument count there is a reading of the asm, checked here against
every file: a statement that does not fit is reported). `Obb.sections` keeps the file's tokens
as they are, and `write(sections)` is the reverse of `load`: the file's bytes, compiled as the
original tools did. Keyword names: keywords/OBB.tsv, one context per place (see CTX). Format
notes: research/assets/scripts.md.
"""
from __future__ import annotations

from dataclasses import dataclass, field

import gol_bin

# keyword contexts (keywords/OBB.tsv): the names each place uses, first match wins
CTX = {
    "file": ("",),            # sections and record fields (Obb_Load, Obb_CompileScript)
    "var": ("VAR",),          # variable ids (Obb_FindKeywordName(token, "VAR_"))
    "op": ("op", ""),         # code: opcodes and argument tags (interpret, readArg)
    "anim": ("AS",),          # BehaviorStates AnimationState
    "motion": ("MS",),        # MotionStates
    "event": ("EV",),         # trigger keys, timer messages
}

# file keywords (context "")
VARIABLES, EXPRESSIONS, REGIONS, EFFECTS, TIMERS, GROUPS, PATHS = range(0x27, 0x2E)
BEHAVIORSTATES, MOTIONSTATE, MOTIONSTATES, ANIMATIONSTATE, TRIGGERSCRIPTS = 0x2F, 0x30, 0x31, 0x32, 0x33
REPEAT, LENGTH, IDS, CLASS, NAME = 0x34, 0x35, 0x36, 0x37, 0x38
GLOBAL, LOCAL, FIXED, SPLINE, LOOSE, RADIUS, POSITION = 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43
G, R, TIME, LOOPTIME, LOOPCOUNT, EVENT = 0x44, 0x46, 0x62, 0x63, 0x64, 0x66
BYTE = 0x28  # the code block (context op)
B, E, V, I, S, T, F, P = 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x45
SKIPPED = (0x2E, MOTIONSTATE, ANIMATIONSTATE)  # Obb_Load: `continue`, no closing brace
RECORD_SECTIONS = (REGIONS, EFFECTS, TIMERS, GROUPS, PATHS)

# Obb_CompileScript: inside a code block these tokens carry an int byte, EVENT a keyword, S a string
INT_ITEMS = (0x3D, 0x3E, 0x3F, 0x40, 0x42, 0x43, 0x44, 0x45, 0x46)

# ScriptedObject::interpret: arguments after each opcode. An int is the number of readArg
# arguments (tagged items: V n a variable by index, I/T/F/G/P/R n a signed byte); 'raw' opcodes
# carry their byte in the item itself (B n, E n, P n, R n, V n, I n, EVENT token); 'in' is
# IFIN/IFNIN (a G argument first takes a second one); 'shoot' is six arguments and an S string.
ARGS = {
    0x29: 1, 0x2A: 1, 0x2B: 2, 0x2C: 2, 0x2D: 2, 0x2E: 2, 0x2F: 2, 0x30: 2, 0x31: "in", 0x32: "in",
    0x33: 0, 0x34: 1, 0x35: 0,
    0x36: 2, 0x37: 2, 0x38: 2, 0x39: 2, 0x3A: 1, 0x3B: 1, 0x3C: 1,
    0x3D: "raw", 0x3E: "raw", 0x3F: "raw", 0x40: "raw", 0x45: "raw", 0x46: "raw", 0x66: "raw",
    0x47: 0, 0x48: 1, 0x49: 1, 0x4B: 0, 0x4C: "shoot", 0x4D: 0, 0x4E: 0, 0x4F: 0,
    0x50: 0, 0x51: 0, 0x52: 0, 0x53: 2, 0x54: 1, 0x55: 1, 0x56: 1, 0x57: 0,
    0x58: 2, 0x59: 0, 0x5A: 1, 0x5B: 1, 0x5C: 1, 0x5D: 1, 0x5E: 1, 0x5F: 1, 0x60: 1, 0x61: 1,
    0x62: 2, 0x63: 2, 0x64: 2, 0x65: 1, 0x67: 1, 0x68: 1, 0x6A: 0, 0x6B: 0, 0x6C: 0, 0x6D: 0,
    0x6E: 1, 0x6F: 1, 0x70: 1, 0x71: 1, 0x72: 2, 0x73: 1, 0x74: 2, 0x76: 0, 0x77: 1,
    0x78: 0, 0x79: 0, 0x7A: 0, 0x7B: 0, 0x7C: 0, 0x7D: 0, 0x7E: 0, 0x7F: 0, 0x80: 0, 0x81: 0,
    0x82: 1, 0x83: 1, 0x84: 1, 0x85: 1, 0x86: 0, 0x87: 0, 0x88: 1, 0x89: 0,
    0x8A: 2, 0x8B: 1, 0x8C: 1, 0x8D: 2, 0x8E: 1, 0x8F: 0, 0x91: 1, 0x92: 1, 0x93: 0,
    0x94: 1, 0x95: 1, 0x96: 1, 0x97: 1, 0x98: 1, 0x99: 1, 0x9A: 2, 0x9B: 0, 0x9C: 2, 0x9D: 0,
    0x9E: 1, 0x9F: 0, 0xA0: 0,
}
ARGS.update({op: 0 for op in range(0xA1, 0x107)})  # sounds: playSound(op), bank slot op - 0xA1
TESTS = range(0x29, 0x33)  # set cond; ELSEIF 0x34 and ELSE 0x35 change it; ENDIF 0x33 ends the run
ENDIF, ELSEIF, ELSE = 0x33, 0x34, 0x35
SENDS = (0x8A, 0x8B, 0x8C, 0x8D, 0x8E)  # the last argument n sends message 0x5A + n (EV_Send<n>)

# what each opcode does (ScriptedObject::interpret), for the index and the notes
OP_DOC = {
    0x29: "cond = a != 0", 0x2A: "cond = a == 0", 0x2B: "cond = a == b", 0x2C: "cond = a != b",
    0x2D: "cond = a < b", 0x2E: "cond = a <= b", 0x2F: "cond = a > b", 0x30: "cond = a >= b",
    0x31: "cond = it (or any of group G) is inside region R", 0x32: "cond = not inside region R",
    0x33: "end of the conditional run", 0x34: "if not cond: cond = a", 0x35: "cond = not cond",
    0x36: "b = a", 0x37: "b = a + b", 0x38: "b = b - a", 0x39: "b = b * a", 0x3A: "a += 1",
    0x3B: "a -= 1", 0x3C: "a = not a",
    0x3D: "enter behaviour state n (enterBehavior)", 0x3E: "run expression n",
    0x3F: "select variable (by token)", 0x40: "skip a byte", 0x45: "the strict-path action's path",
    0x46: "the region a variant needs (unk10C)", 0x66: "handle message (handleEvent)",
    0x47: "back to the record's place and reset the actions", 0x48: "perform(0x48, a)",
    0x49: "perform(0x49, a)", 0x4B: "sink by its radius", 0x4C: "launch an object (offset, part offset, class)",
    0x4D: "perform(0x4D)", 0x4E: "hit the target (message 0x2E; a player takes damage)",
    0x4F: "bump the target (message 0x2C)", 0x50: "target the message's sender", 0x51: "target the player",
    0x52: "target itself", 0x53: "target member b of group / point b of path / centre of region a",
    0x54: "target a random member/point", 0x55: "target the nearest member/point",
    0x56: "target the farthest member/point", 0x57: "no target",
    0x58: "rumble a (x 33 ms), b", 0x59: "stop the rumble", 0x5A: "start timer a", 0x5B: "cancel timer a",
    0x5C: "enable effect a", 0x5D: "disable effect a", 0x5E: "emit effect a",
    0x5F: "enable the player's effect a", 0x60: "disable the player's effect a",
    0x61: "emit the player's effect a", 0x62: "timer a time = b x 33 ms", 0x63: "timer a period = b x 33 ms",
    0x64: "timer a repeat = b", 0x65: "custom(a)", 0x67: "a = the difficulty", 0x68: "a = its speed",
    0x6A: "strict path: jump to the node nearest the target", 0x6B: "remove", 0x6C: "disappear",
    0x6D: "appear", 0x6E: "show model part a", 0x6F: "a = the target's quadrant",
    0x70: "a = the target is ahead", 0x71: "a = the target is to the left", 0x72: "b = group a holds the sender",
    0x73: "bounce off the target (a)", 0x74: "b = random below a", 0x76: "back to the previous state",
    0x77: "head to intercept the target at speed a", 0x78: "face away from the target point",
    0x79: "face away from the target object", 0x7A: "face the target point", 0x7B: "face the target object",
    0x7C: "reverse the current action", 0x7D: "the house in the slot: damage",
    0x7E: "the house: delivery", 0x7F: "the house: perfect delivery", 0x80: "the house: stunt",
    0x81: "the house: big stunt", 0x82: "(reads one argument, does nothing)",
    0x83: "a = the player can throw", 0x84: "a = the distance to the player", 0x85: "a = the player's sideways distance",
    0x86: "pass through", 0x87: "stop passing through", 0x88: "turn a degrees", 0x89: "kind bonus",
    0x8A: "send EV_Send<b> to group a, from it", 0x8B: "send EV_Send<a> to the next instance",
    0x8C: "send EV_Send<a> to the target", 0x8D: "send EV_Send<b> to group a", 0x8E: "send EV_Send<a> to the parent",
    0x8F: "stop moving", 0x91: "animation delay a frames", 0x92: "a = the route's subscribers (+3 on hard)",
    0x93: "drop the parent", 0x94: "the near distance = a", 0x95: "queue headline a",
    0x96: "add a seconds to the clock", 0x97: "add a health", 0x98: "add a lives",
    0x99: "a = the player's height above it", 0x9A: "freeze for a s at rate 1/b", 0x9B: "unfreeze",
    0x9C: "freeze the target for a s at rate 1/b", 0x9D: "unfreeze the target", 0x9E: "set player action bit a",
    0x9F: "stop its sound", 0xA0: "stop its looping sounds", 0xE6: "play sound slot 0x45 unless the player is idle",
}


class ObbError(Exception):
    pass


# A raw token as gol_bin.Reader hands it out: ("int", v), ("float", v), ("str", s), ("key", k).
def _ival(tok):
    """readInt's value of a number token (a float truncated)."""
    return int(tok[1])


@dataclass
class Script:
    """One compiled script (CompiledScript): its header and its byte code."""
    size: int                  # Length: the code size the file declares
    code: bytes = b""
    items: list = field(default_factory=list)   # code items: (tok, payload) per compiler item
    event: int | None = None   # EVENT: CompiledScript::unk0
    group: int | None = None   # G: unk4 (0xFF any)
    region: int | None = None  # R: unk5 (0xFF any)
    header_order: list = field(default_factory=list)
    # the tokens after Length in file order: (EVENT, ("key", k)), (G, num), (R, num),
    # (REPEAT, num) or (BYTE, [(item token, its payload token or None)])
    parts: list = field(default_factory=list)


@dataclass
class Section:
    """A top-level section as the file has it, raw tokens (`write` is the reverse of `load`).
    body: Variables [(VAR key, num)]; Regions/Effects/Timers/Groups/Paths [record], a record
    [(field key, [value tokens])] (IDs: the member numbers); MotionStates [MS key];
    BehaviorStates [(num, AS key)]; Expressions/TriggerScripts [Script]; None: a lone keyword
    Obb_Load skips."""
    tok: int
    body: list | None


@dataclass
class Obb:
    variables: list = field(default_factory=list)      # (token, initial value)
    expressions: list = field(default_factory=list)    # Script
    triggers: list = field(default_factory=list)       # Script
    regions: list = field(default_factory=list)        # dict
    effects: list = field(default_factory=list)        # names
    timers: list = field(default_factory=list)         # dict
    groups: list = field(default_factory=list)         # dict
    paths: list = field(default_factory=list)          # dict
    behaviors: list = field(default_factory=list)      # (motion index, AS token)
    motions: list = field(default_factory=list)        # MS tokens
    order: list = field(default_factory=list)          # section tokens in file order
    notes: list = field(default_factory=list)          # oddities seen while loading
    sections: list = field(default_factory=list)       # Section, in file order


class _In:
    """The parser calls Obb_Load makes, on gol_bin.Reader."""

    def __init__(self, data):
        self.r = gol_bin.Reader(data)

    def next(self):
        return self.r.next()

    def key(self):
        k, v = self.r.next()
        if k != "key":
            raise ObbError(f"expected a keyword, got {k} {v!r}")
        return v

    def expect(self, kind):
        k, v = self.r.next()
        if k != kind:
            raise ObbError(f"expected {kind}, got {k} {v!r}")

    def num(self):
        """A number token as it is: ("int", v) or ("float", v)."""
        k, v = self.r.next()
        if k not in ("int", "float"):
            raise ObbError(f"expected a number, got {k} {v!r}")
        return (k, v)

    def int(self):
        return _ival(self.num())

    def string(self):
        k, v = self.r.next()
        if k != "str":
            raise ObbError(f"expected a string, got {k} {v!r}")
        return v

    def count(self):
        """`[ n ] {`: a section's count."""
        self.expect("[")
        n = self.int()
        self.expect("]")
        self.expect("{")
        return n

    def record(self):
        """The keywords of one `{ ... }` record, with a reader for each field's value."""
        self.expect("{")
        while True:
            k, v = self.r.next()
            if k == "}":
                return
            if k != "key":
                raise ObbError(f"expected a field keyword, got {k} {v!r}")
            yield v


def compile_script(inp: _In) -> Script:
    """Obb_CompileScript: `{ Length n ... }` into a CompiledScript."""
    inp.expect("{")
    inp.expect("key")  # Length (0x35)
    size = inp.int()
    s = Script(size=size)
    code = bytearray()
    while len(code) < size:
        tok = inp.key()
        if tok in (R, G):
            v = inp.num()
            if tok == R:
                s.region = _ival(v) & 0xFF
            else:
                s.group = _ival(v) & 0xFF
            s.header_order.append(tok)
            s.parts.append((tok, v))
        elif tok == EVENT:
            k = inp.key()
            s.event = k & 0xFF
            s.header_order.append(tok)
            s.parts.append((tok, ("key", k)))
        elif tok == REPEAT:
            v = inp.num()
            n = _ival(v)
            code += bytes([tok, n & 0xFF])
            s.items.append((REPEAT, n))
            s.parts.append((tok, v))
        elif tok == BYTE:
            code.append(tok)
            inp.expect("[")
            n = inp.int() & 0xFF
            code.append(n)
            inp.expect("]")
            inp.expect("{")
            s.items.append((BYTE, n))
            block = []
            s.parts.append((tok, block))
            i = 0
            while i < n:
                t = inp.key()
                code.append(t & 0xFF)
                if t in INT_ITEMS:
                    pv = inp.num()
                    v = _ival(pv)
                    code.append(v & 0xFF)
                    i += 1
                    s.items.append((t, v))
                    block.append((t, pv))
                elif t == EVENT:
                    i += 1
                    k = inp.key()
                    code.append(k & 0xFF)
                    s.items.append((t, k))
                    block.append((t, ("key", k)))
                elif t == S:
                    st = inp.string()
                    b = st.encode("latin1") + b"\0"
                    code += b
                    i += len(b)
                    s.items.append((t, st))
                    block.append((t, ("str", st)))
                else:
                    s.items.append((t, None))
                    block.append((t, None))
                i += 1
            inp.expect("}")
        else:
            raise ObbError(f"script: token {tok:#x} outside a code block (Obb_CompileScript ignores it)")
    inp.expect("}")
    if len(code) != size:
        raise ObbError(f"script: compiled {len(code)} bytes, Length says {size}")
    s.code = bytes(code)
    return s


def load(data: bytes) -> Obb:
    """Obb_Load: the sections of an OBB file."""
    inp = _In(data)
    o = Obb()
    while True:
        k, tok = inp.next()
        if k is None:
            break
        if k != "key":
            raise ObbError(f"top level: expected a section keyword, got {k} {tok!r}")
        o.order.append(tok)
        body = []
        o.sections.append(Section(tok, body))
        if tok == REGIONS:
            for _ in range(inp.count()):
                reg = {"name": None, "radius": None, "position": None, "attached": None}
                rec = []
                for f in inp.record():
                    vals = []
                    if f == NAME:
                        reg["name"] = inp.string()
                        vals = [("str", reg["name"])]
                    elif f == RADIUS:
                        vals = [inp.num()]
                        reg["radius"] = float(vals[0][1])
                    elif f == POSITION:
                        vals = [inp.num() for _ in range(3)]
                        reg["position"] = [float(x[1]) for x in vals]
                    elif f in (GLOBAL, LOCAL):
                        reg["attached"] = int(f == LOCAL)  # Region::setAttached
                    else:
                        o.notes.append(f"region field {f:#x} ignored")
                    rec.append((f, vals))
                o.regions.append(reg)
                body.append(rec)
        elif tok == EFFECTS:
            for _ in range(inp.count()):
                name = None
                rec = []
                for f in inp.record():
                    vals = []
                    if f == NAME:
                        name = inp.string()
                        vals = [("str", name)]
                    else:
                        o.notes.append(f"effect field {f:#x} ignored")
                    rec.append((f, vals))
                o.effects.append(name)
                body.append(rec)
        elif tok == TIMERS:
            for _ in range(inp.count()):
                t = {"name": None, "event": None, "time": None, "period": None, "repeat": None}
                rec = []
                for f in inp.record():
                    vals = []
                    if f in (TIME, LOOPTIME, LOOPCOUNT):
                        vals = [inp.num()]
                        t[{TIME: "time", LOOPTIME: "period", LOOPCOUNT: "repeat"}[f]] = _ival(vals[0])
                    elif f == EVENT:
                        t["event"] = inp.key()
                        vals = [("key", t["event"])]
                    elif f == NAME:  # not a case in Obb_Load: the name string is skipped as a token
                        t["name"] = inp.string()
                        vals = [("str", t["name"])]
                    else:
                        o.notes.append(f"timer field {f:#x} ignored")
                    rec.append((f, vals))
                o.timers.append(t)
                body.append(rec)
        elif tok == GROUPS:
            for _ in range(inp.count()):
                g = {"name": None, "class": None, "g": None, "ids": None}
                rec = []
                for f in inp.record():
                    vals = []
                    if f == G:
                        vals = [inp.num()]
                        g["g"] = _ival(vals[0])
                    elif f == NAME:
                        g["name"] = inp.string()
                        vals = [("str", g["name"])]
                    elif f == CLASS:
                        g["class"] = inp.string()
                        vals = [("str", g["class"])]
                    elif f == IDS:
                        inp.expect("[")
                        n = inp.int()
                        inp.expect("]")
                        vals = [inp.num() for _ in range(n)]
                        g["ids"] = [_ival(x) for x in vals]
                    else:
                        o.notes.append(f"group field {f:#x} ignored")
                    rec.append((f, vals))
                o.groups.append(g)
                body.append(rec)
        elif tok == PATHS:
            for _ in range(inp.count()):
                p = {"name": None, "global": None, "type": None}
                rec = []
                for f in inp.record():
                    vals = []
                    if f == NAME:
                        p["name"] = inp.string()
                        vals = [("str", p["name"])]
                    elif f in (GLOBAL, LOCAL):
                        p["global"] = int(f == GLOBAL)  # Path::unk10
                    elif f in (FIXED, SPLINE, LOOSE):
                        p["type"] = f - FIXED + 1  # Path::type
                    else:
                        o.notes.append(f"path field {f:#x} ignored")
                    rec.append((f, vals))
                o.paths.append(p)
                body.append(rec)
        elif tok == VARIABLES:
            for _ in range(inp.count()):
                k, v = inp.key(), inp.num()
                o.variables.append((k, _ival(v)))
                body.append((k, v))
        elif tok == MOTIONSTATES:
            n = inp.count()
            o.motions = [inp.key() for _ in range(n)]
            body += o.motions
        elif tok == BEHAVIORSTATES:
            for _ in range(inp.count()):
                inp.expect("{")
                if inp.key() != MOTIONSTATE:
                    raise ObbError("behaviour state: expected MotionState")
                m = inp.num()
                if inp.key() != ANIMATIONSTATE:
                    raise ObbError("behaviour state: expected AnimationState")
                a = inp.key()
                o.behaviors.append((_ival(m), a))
                body.append((m, a))
                inp.expect("}")
        elif tok == EXPRESSIONS:
            o.expressions = [compile_script(inp) for _ in range(inp.count())]
            body += o.expressions
        elif tok == TRIGGERSCRIPTS:
            o.triggers = [compile_script(inp) for _ in range(inp.count())]
            body += o.triggers
        else:
            o.notes.append(f"top-level token {tok:#x} skipped")
            o.sections[-1].body = None
            continue
        inp.expect("}")
    return o


# ---------------------------------------------------------------- writing
def block_size(items) -> int:
    """The code bytes of a BYTE block's items: Obb_CompileScript's count `[n]`."""
    n = 0
    for t, pay in items:
        if t == S:
            n += 2 + len(pay[1].encode("latin1"))
        else:
            n += 1 if pay is None else 2
    return n


def script_size(parts) -> int:
    """Length: the code bytes of a script's parts (header items take none)."""
    return sum(2 if tok == REPEAT else 2 + block_size(v) if tok == BYTE else 0 for tok, v in parts)


def write(sections) -> bytes:
    """The file from its sections, the reverse of `load` token for token (counts, Length and
    block sizes computed), compiled as the original tools did (_gamedata.Writer)."""
    from _gamedata import Writer

    w = Writer()
    for sec in sections:
        w.key(sec.tok)
        if sec.body is None:
            continue
        w.begin_array(len(sec.body))
        for item in sec.body:
            if sec.tok == VARIABLES:
                w.key(item[0])
                w.value(*item[1])
            elif sec.tok in RECORD_SECTIONS:
                w.punct("{")
                for f, vals in item:
                    w.key(f)
                    if f == IDS and sec.tok == GROUPS:
                        w.counted(len(vals))
                    for v in vals:
                        w.value(*v)
                w.punct("}")
            elif sec.tok == MOTIONSTATES:
                w.key(item)
            elif sec.tok == BEHAVIORSTATES:
                w.punct("{")
                w.key(MOTIONSTATE)
                w.value(*item[0])
                w.key(ANIMATIONSTATE)
                w.key(item[1])
                w.punct("}")
            else:  # EXPRESSIONS, TRIGGERSCRIPTS
                w.punct("{")
                w.key(LENGTH)
                w.int(script_size(item.parts))
                for tok, v in item.parts:
                    w.key(tok)
                    if tok != BYTE:
                        w.value(*v)
                        continue
                    w.begin_array(block_size(v))
                    for t, pay in v:
                        w.key(t)
                        if pay is not None:
                            w.value(*pay)
                    w.punct("}")
                w.punct("}")
        w.punct("}")
    return w.bytes()


# ---------------------------------------------------------------- the byte code
def trigger_entries(code: bytes):
    """CompiledScript::findEntry's walk: (first state, state count, body) per entry."""
    out = []
    pos = 0
    first = 0
    while pos < len(code):
        if code[pos] != REPEAT or pos + 4 > len(code) or code[pos + 2] != BYTE:
            raise ObbError(f"trigger code: no `Repeat n BYTE len` entry at {pos}")
        n, ln = code[pos + 1], code[pos + 3]
        out.append((first, n, code[pos + 4 : pos + 4 + ln]))
        first += n
        pos += 4 + ln
    return out


def expression_body(code: bytes) -> bytes:
    if not code:
        return b""
    if code[0] != BYTE or code[1] != len(code) - 2:
        raise ObbError("expression code: not one `BYTE len` block")
    return code[2:]


def code_items(body: bytes):
    """A code body as the compiler's items: (offset, tok, payload)."""
    out = []
    pos = 0
    while pos < len(body):
        t = body[pos]
        if t in INT_ITEMS or t == EVENT:
            if pos + 1 >= len(body):
                raise ObbError(f"code: item {t:#x} cut at the end")
            out.append((pos, t, body[pos + 1]))  # the raw byte: readArg reads I..R signed
            pos += 2
        elif t == S:
            end = body.index(0, pos + 1)
            out.append((pos, t, body[pos + 1 : end].decode("latin1")))
            pos = end + 1
        else:
            out.append((pos, t, None))
            pos += 1
    return out


ARG_TAGS = (V, I, S, T, F, G, P, R)


def arg_count(op, items, i):
    """interpret's argument count for opcode `op` whose arguments start at items[i] (items:
    (tok, ...) tuples); "raw" when the opcode item carries its own byte; None: no case."""
    spec = ARGS.get(op & 0xFF)
    if spec == "in":
        return 2 if i < len(items) and items[i][0] == G else 1
    if spec == "shoot":
        return 7
    return spec


def statements(items):
    """Group code items ((tok, payload) per item) into statements the way interpret reads
    them: [(start, end)] item ranges, with problems (offsets are item indices)."""
    out = []
    problems = []
    i = 0
    while i < len(items):
        start = i
        op = items[i][0]
        i += 1
        n = arg_count(op, items, i)
        if n is None:
            problems.append((start, f"opcode {op & 0xFF:#x} has no case in interpret"))
            n = 0
        if n != "raw":
            for _ in range(n):
                if i >= len(items) or items[i][0] not in ARG_TAGS:
                    problems.append((start, f"opcode {op & 0xFF:#x} expects {n} arguments"))
                    break
                i += 1
        out.append((start, i))
    return out, problems


def disasm(body: bytes):
    """Statements of a code body: (op, payload, [args]), each arg (tag, value); with problems."""
    items = code_items(body)
    groups, probs = statements([it[1:] for it in items])
    stmts = [(items[a][1], items[a][2], [it[1:] for it in items[a + 1 : b]]) for a, b in groups]
    return stmts, [f"+{items[i][0]}: {msg}" for i, msg in probs]
