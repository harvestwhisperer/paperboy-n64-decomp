"""OBB object behaviour scripts as readable text, with a JSON index; and back.

Writes `scripts/<archive path>.txt` for every .OBB: its sections as `Obb_Load`
(src/seg2/obb_loader.cpp) reads them, and each expression and trigger script compiled the way
`Obb_CompileScript` compiles it, then split into statements with the argument counts of
`ScriptedObject::interpret` (src/seg2/scripted_object.cpp; helper _obb.py). Every name is the
game's own (gObbKeywords, keywords/OBB.tsv, the context of each place). `scripts/index.json`
lists per file its variables, regions, effects, timers, groups, paths, motion and behaviour
states and trigger keys, and cross-references (events, classes, effects, motion states,
animation states, opcodes -> files). A file fails if the loader replay or the compiler's size
check does not hold, a statement does not fit interpret's argument counts, or its text does not
compile back to the same bytes.

The text is lossless: every token of the file is in it, in file order (record fields, number
forms: `5` an int, `5.0` a float), and counts, `Length` and block sizes are computed. Text in
parentheses and after `#` is commentary the compiler skips. Rebuild
(`tools/assets/rebuild.py scripts`): `compile_text` turns an edited `.OBB.txt` back into the
file's tokens (`_obb.write`); errors name the line. Syntax: docs/assets.md. Format:
docs/resources.md, research/assets/scripts.md.
"""
from __future__ import annotations

import json
import re
from collections import defaultdict
from pathlib import Path

import _obb
import gol_bin
import jamfs
from _gamedata import round_f32
from extract import Result

KIND = "scripts"
ORDER = 30
DOC = "scripts/GAMEDATA/.../<file>.OBB.txt: object behaviour scripts as readable text; index.json"

TICK_MS = 0x21  # Obb_Load: timer times x 0x21 (33 ms frames)

# entry labels per section; sections whose entries Obb_Load appends to (a second such section
# continues the numbering) and those it replaces
LABEL = {_obb.VARIABLES: "V", _obb.REGIONS: "R", _obb.EFFECTS: "F", _obb.TIMERS: "T",
         _obb.GROUPS: "G", _obb.PATHS: "P", _obb.MOTIONSTATES: "M", _obb.BEHAVIORSTATES: "B",
         _obb.EXPRESSIONS: "E"}
NOUN = {_obb.VARIABLES: "variable", _obb.REGIONS: "region", _obb.EFFECTS: "effect", _obb.TIMERS: "timer",
        _obb.GROUPS: "group", _obb.PATHS: "path", _obb.MOTIONSTATES: "motion state",
        _obb.BEHAVIORSTATES: "behaviour state", _obb.EXPRESSIONS: "expression"}
APPENDED = (_obb.VARIABLES, _obb.REGIONS, _obb.EFFECTS, _obb.TIMERS, _obb.GROUPS, _obb.PATHS,
            _obb.BEHAVIORSTATES)
BODIES = tuple(LABEL) + (_obb.TRIGGERSCRIPTS,)

# record fields Obb_Load reads, per section, and their values; any other keyword is a field
# it ignores (no value)
FIELDS = {
    _obb.REGIONS: {_obb.NAME: "str", _obb.RADIUS: "float", _obb.POSITION: "float3",
                   _obb.GLOBAL: None, _obb.LOCAL: None},
    _obb.EFFECTS: {_obb.NAME: "str"},
    _obb.TIMERS: {_obb.EVENT: "event", _obb.NAME: "str", _obb.TIME: "int", _obb.LOOPTIME: "int",
                  _obb.LOOPCOUNT: "int"},
    _obb.GROUPS: {_obb.G: "int", _obb.NAME: "str", _obb.CLASS: "str", _obb.IDS: "ids"},
    _obb.PATHS: {_obb.NAME: "str", _obb.GLOBAL: None, _obb.LOCAL: None, _obb.FIXED: None,
                 _obb.SPLINE: None, _obb.LOOSE: None},
}


class Names:
    """Keyword names per context (_obb.CTX), both ways."""

    def __init__(self):
        self.ctx = {c: [gol_bin.load_keys("OBB", x) for x in ctxs] for c, ctxs in _obb.CTX.items()}
        self.rev = {}
        for c, tables in self.ctx.items():
            rev = self.rev[c] = {}
            for table in tables:
                for v, name in table.items():
                    if name not in rev and self(c, v) == name:
                        rev[name] = v

    def __call__(self, ctx, v):
        for table in self.ctx[ctx]:
            if v in table:
                return table[v]
        return f"k{v:02x}"

    def known(self, ctx, v):
        return any(v in t for t in self.ctx[ctx])

    def value(self, ctx, word):
        """The keyword a word names in a context (its name or `k<hex>`), or None."""
        if word in self.rev[ctx]:
            return self.rev[ctx][word]
        m = re.fullmatch(r"k([0-9a-f]{2,4})", word)
        if m and 0x27 <= int(m[1], 16) <= 0xFFFF:
            return int(m[1], 16)
        return None


# ---------------------------------------------------------------- text form
def _q(s):
    """A string literal: `\\`, `\"` and `\\xHH` (bytes outside printable ASCII) escaped."""
    out = []
    for c in s or "":
        if c in '"\\':
            out.append("\\" + c)
        elif " " <= c <= "~":
            out.append(c)
        else:
            out.append(f"\\x{ord(c):02x}")
    return '"' + "".join(out) + '"'


def _num(tok):
    """A number token: an int as written, a float always with a point or exponent."""
    kind, v = tok
    if kind == "int":
        return str(v)
    s = repr(round_f32(v))
    return s if re.search(r"[.e]", s) else s + ".0"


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
        if 0 <= i < len(self.o.variables):
            return f"V{i}({self.n('var', self.o.variables[i][0])})"
        return f"V{i}(?)"  # readArg clamps the index to the last variable

    def arg(self, tag, tok, op):
        """An argument item: its tag and number glued (`V5`, `I-2`), commentary in parentheses."""
        if tag == _obb.S:
            return "S" + _q(tok[1])
        name = self.n("op", tag)
        if tok[0] != "int":
            return f"{name} {_num(tok)}"
        v = tok[1]
        o = self.o
        if tag == _obb.V:
            return self.var(v)
        if tag == _obb.T:
            return self.ref("T", v, o.timers, _q)
        if tag == _obb.F:
            return self.ref("F", v, o.effects, _q)
        if tag == _obb.G:
            return self.ref("G", v, o.groups, _q)
        if tag == _obb.P:
            return self.ref("P", v, o.paths, _q)
        if tag == _obb.R:
            return self.ref("R", v, o.regions, _q)
        if tag == _obb.I and op in _obb.SENDS:
            return f"I{v}({self.n('event', 0x5A + v)})"
        if v > 127:  # readArg takes the byte signed
            return f"{name}{v}(read as {v - 256})"
        return f"{name}{v}"

    def state(self, i):
        if 0 <= i < len(self.o.behaviors):
            return f"{i} ({self.n('anim', self.o.behaviors[i][1])})"
        return f"{i} (no such state: enterBehavior ignores it)"

    def stmt(self, items):
        (op, pay), args = items[0], items[1:]
        name = self.n("op", op)
        if pay is None:
            head = name
        elif op == _obb.S:
            head = f"{name} {_q(pay[1])}"
        elif op == _obb.EVENT:
            head = f"{name} {self.n('event', pay[1])}"
        elif pay[0] != "int":
            head = f"{name} {_num(pay)}"
        elif op == _obb.B:
            head = f"{name} {self.state(pay[1])}"
        elif op == _obb.E:
            head = f"{name} {pay[1]}" + ("" if 0 <= pay[1] < len(self.o.expressions) else " (no such expression)")
        elif op == _obb.V and pay[1] >= 0 and self.n.known("var", pay[1]):
            head = f"{name} {self.n('var', pay[1])}"  # select the variable with that id
        else:
            head = f"{name} {pay[1]}"
        return " ".join([head] + [self.arg(t, v, op) for t, v in args])

    def block(self, items, indent):
        groups, _ = _obb.statements(items)
        lines = []
        depth = 0
        for a, b in groups:
            op = items[a][0]
            if op in (_obb.ENDIF, _obb.ELSE, _obb.ELSEIF) or op in _obb.TESTS:
                depth = 0
            lines.append("  " * (indent + depth) + self.stmt(items[a:b]))
            if op in _obb.TESTS or op in (_obb.ELSE, _obb.ELSEIF):
                depth = 1
        return lines

    def script(self, label, s: _obb.Script, indent):
        """A script: `label clauses:`, its own block's statements, then `B<a>-B<b>:` entries."""
        parts = list(s.parts)
        head = [label]
        while parts and parts[0][0] in (_obb.EVENT, _obb.G, _obb.R):
            tok, v = parts.pop(0)
            if tok == _obb.EVENT:
                head.append(self.n("event", v[1]))
            elif v[0] != "int":
                raise _obb.ObbError(f"{label}: a float {_num(v)} in the script header")
            elif tok == _obb.G:
                head.append("from " + self.ref("G", v[1], self.o.groups, _q))
            else:
                head.append("in " + self.ref("R", v[1], self.o.regions, _q))
        lines = [" " * indent + " ".join(head) + ":"]
        if parts and parts[0][0] == _obb.BYTE:
            items = parts.pop(0)[1]
            if items:
                lines += self.block(items, indent // 2 + 1)
            else:
                lines[-1] += " -"
        first = 0
        while parts:
            if len(parts) < 2 or parts[0][0] != _obb.REPEAT or parts[1][0] != _obb.BYTE \
                    or parts[0][1][0] != "int" or not 1 <= parts[0][1][1] <= 0xFF:
                raise _obb.ObbError(f"{label}: code the text form cannot express (a header item after "
                                    f"the code, or not `Repeat n BYTE` entries)")
            n, items = parts[0][1][1], parts[1][1]
            parts = parts[2:]
            states = f"B{first}" if n == 1 else f"B{first}-B{first + n - 1}"
            first += n
            if not items:
                lines.append(" " * (indent + 2) + f"{states}: -")
                continue
            lines.append(" " * (indent + 2) + f"{states}:")
            lines += self.block(items, indent // 2 + 2)
        return lines

    def field(self, f, vals):
        name = self.n("file", f)
        if f == _obb.IDS and all(v[0] in ("int", "float") for v in vals):
            return f"{name} [{', '.join(_num(v) for v in vals)}]"
        words = [name]
        for v in vals:
            if v[0] == "str":
                words.append(_q(v[1]))
            elif v[0] == "key":
                words.append(self.n("event", v[1]))
            else:
                words.append(_num(v))
                if f in (_obb.TIME, _obb.LOOPTIME) and v[0] == "int" and v[1]:
                    words.append(f"({_secs(v[1])})")
        return " ".join(words)

    def render(self, path):
        o, n = self.o, self.n
        out = [f"# {path}: object behaviour script (Obb_Load); syntax: docs/assets.md", ""]
        problems = []
        count = defaultdict(int)
        for sec in o.sections:
            title = n("file", sec.tok)
            if sec.body is None:
                out += [f"{title}  # skipped by Obb_Load", ""]
                continue
            if sec.tok not in APPENDED:
                count[sec.tok] = 0
            label = LABEL.get(sec.tok, "")
            out.append(title + {
                _obb.VARIABLES: "  # V<i> id = initial value",
                _obb.REGIONS: "  # spheres",
                _obb.EFFECTS: "  # MASTER.EDB effects",
                _obb.TIMERS: "  # times in 33 ms ticks",
                _obb.MOTIONSTATES: "  # M<i>: the action of a behaviour state (MotionStateFactory)",
                _obb.BEHAVIORSTATES: "  # B<i> MotionState AnimationState",
                _obb.EXPRESSIONS: "  # E<i>: run by E i",
                _obb.TRIGGERSCRIPTS: "  # on a message: per behaviour state, its code",
            }.get(sec.tok, ""))
            for item in sec.body:
                i = count[sec.tok]
                count[sec.tok] += 1
                if sec.tok == _obb.VARIABLES:
                    out.append(f"  V{i} {n('var', item[0])} = {_num(item[1])}")
                elif sec.tok in _obb.RECORD_SECTIONS:
                    out.append(f"  {label}{i}:" + (" " + ", ".join(self.field(f, v) for f, v in item) if item else ""))
                elif sec.tok == _obb.MOTIONSTATES:
                    out.append(f"  M{i} {n('motion', item)}")
                elif sec.tok == _obb.BEHAVIORSTATES:
                    m, a = item
                    ms = f"({n('motion', o.motions[m[1]])})" if m[0] == "int" and 0 <= m[1] < len(o.motions) else ""
                    out.append(f"  B{i} M{_num(m)}{ms} {n('anim', a)}")
                elif sec.tok == _obb.EXPRESSIONS:
                    out += self.script(f"E{i}", item, 2)
                else:
                    out += self.script("on", item, 2)
            out.append("")
        for i, e in enumerate(o.expressions):
            problems += [f"E{i} {p}" for p in _obb.disasm(_obb.expression_body(e.code))[1]]
        for i, s in enumerate(o.triggers):
            for first, cnt, code in _obb.trigger_entries(s.code):
                states = f"B{first}" if cnt == 1 else f"B{first}-B{first + cnt - 1}"
                problems += [f"trigger {i} {states} {p}" for p in _obb.disasm(code)[1]]
        for note in o.notes:
            out.append(f"# note: {note}")
        return "\n".join(out).rstrip() + "\n", problems


def render(path, names):
    return Renderer(_obb.load(jamfs.read(path)), names).render(path)


# ---------------------------------------------------------------- the compiler
class ScriptError(Exception):
    pass


PUNCT = ":,=[]"
INT_RE = re.compile(r"[-+]?\d+")
FLOAT_RE = re.compile(r"[-+]?(?:\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)")


def _unquote(line, i, ln):
    """The string literal at line[i] ('"'): (its text, the index after it)."""
    out = []
    i += 1
    while i < len(line):
        c = line[i]
        if c == '"':
            return "".join(out), i + 1
        if c == "\\":
            nxt = line[i + 1 : i + 2]
            if nxt in ('"', "\\"):
                out.append(nxt)
                i += 2
                continue
            m = re.match(r"x([0-9a-fA-F]{2})", line[i + 1 : i + 4])
            if not m:
                raise ScriptError(f"line {ln}: a string escape is \\\\, \\\" or \\xHH")
            out.append(chr(int(m[1], 16)))
            i += 4
            continue
        out.append(c)
        i += 1
    raise ScriptError(f"line {ln}: a string without its closing quote")


def tokenize(line, ln):
    """A line's words, strings and punctuation (`: , = [ ]`); `# ...` and `( ... )` skipped."""
    toks = []
    i = 0
    while i < len(line):
        c = line[i]
        if c.isspace():
            i += 1
        elif c == "#":
            break
        elif c == '"':
            s, i = _unquote(line, i, ln)
            toks.append(("str", s))
        elif c == "(":
            depth = 0
            while True:
                if i >= len(line):
                    raise ScriptError(f"line {ln}: '(' without its ')'")
                if line[i] == '"':
                    _, i = _unquote(line, i, ln)
                    continue
                depth += {"(": 1, ")": -1}.get(line[i], 0)
                i += 1
                if depth == 0:
                    break
        elif c == ")":
            raise ScriptError(f"line {ln}: ')' without '('")
        elif c in PUNCT:
            toks.append(("p", c))
            i += 1
        else:
            j = i
            while j < len(line) and not line[j].isspace() and line[j] not in PUNCT + '#"()':
                j += 1
            toks.append(("w", line[i:j]))
            i = j
    return toks


def _show(tok):
    k, v = tok
    return "the end of the line" if k is None else {"str": f"the string {_q(v)}"}.get(k, f"'{v}'")


class Line:
    """One line's tokens, read in order; errors carry the line number."""

    def __init__(self, ln, toks):
        self.ln, self.toks, self.i = ln, toks, 0

    def err(self, msg):
        return ScriptError(f"line {self.ln}: {msg}")

    def peek(self):
        return self.toks[self.i] if self.i < len(self.toks) else (None, None)

    def at(self, kind, v=None):
        k, x = self.peek()
        return k == kind and (v is None or x == v)

    def take(self, kind, what):
        tok = self.peek()
        if tok[0] != kind:
            raise self.err(f"expected {what}, found {_show(tok)}")
        self.i += 1
        return tok[1]

    def word(self, what):
        return self.take("w", what)

    def punct(self, c):
        if not self.at("p", c):
            raise self.err(f"expected '{c}', found {_show(self.peek())}")
        self.i += 1

    def string(self, what):
        s = self.take("str", what)
        try:
            s.encode("latin1")
        except UnicodeEncodeError:
            raise self.err(f"the string {_q(s)} has a character beyond \\xff") from None
        if "\0" in s:
            raise self.err("a string cannot hold \\x00")
        return ("str", s)

    def int(self, what, lo=-2**31, hi=2**31 - 1, word=None):
        w = word if word is not None else self.word(what)
        if not INT_RE.fullmatch(w):
            if FLOAT_RE.fullmatch(w):
                raise self.err(f"{what} is an integer (the game reads it with readInt), not {w}")
            raise self.err(f"expected {what} (an integer), found '{w}'")
        v = int(w)
        if not lo <= v <= hi:
            raise self.err(f"{what} {v} is out of range ({lo}..{hi})")
        return ("int", v)

    def float(self, what):
        w = self.word(what)
        if FLOAT_RE.fullmatch(w):
            return ("float", float(w))
        if INT_RE.fullmatch(w):
            raise self.err(f"{what} is a float (readFloat): write {w}.0")
        raise self.err(f"expected {what} (a number), found '{w}'")

    def tagged(self, letter, what, lo=-2**31, hi=2**31 - 1):
        """`<letter><n>` (or `<letter> <n>`): the number."""
        w = self.word(f"{letter}<n>")
        if w == letter:
            return self.int(what, lo, hi)
        if not w.startswith(letter):
            raise self.err(f"expected {letter}<n> ({what}), found '{w}'")
        return self.int(what, lo, hi, word=w[len(letter):])

    def end(self):
        if self.i < len(self.toks):
            raise self.err(f"unexpected {_show(self.peek())}")


class Compiler:
    """Readable text -> sections (`_obb.Section`, as `_obb.load` gives them)."""

    def __init__(self, names: Names):
        self.n = names

    def keyword(self, L, ctx, what):
        w = L.word(what)
        v = self.n.value(ctx, w)
        if v is None:
            raise L.err(f"unknown {what} '{w}'")
        return ("key", v)

    def label(self, L, letter, want, what):
        w = L.word(f"{letter}{want}")
        m = re.fullmatch(re.escape(letter) + r"(\d+)", w)
        if not m:
            raise L.err(f"expected the {what} label {letter}{want}, found '{w}'")
        if int(m[1]) != want:
            raise L.err(f"this is {what} {want}: label it {letter}{want}, not {w} (labels count from 0 in order)")

    def compile(self, text):
        sections = []
        sec = None
        count = defaultdict(int)
        self.script = None
        for ln, raw in enumerate(text.splitlines(), 1):
            toks = tokenize(raw, ln)
            if not toks:
                continue
            L = Line(ln, toks)
            if not raw[0].isspace():
                self.close()
                w = L.word("a section name")
                tok = self.n.value("file", w)
                if tok is None:
                    names = ", ".join(self.n("file", t) for t in BODIES)
                    raise L.err(f"unknown section '{w}' (sections: {names}; lines inside a section are indented)")
                L.end()
                sec = _obb.Section(tok, [] if tok in BODIES else None)
                sections.append(sec)
                if tok not in APPENDED:
                    count[tok] = 0
                continue
            if sec is None:
                raise L.err("an indented line before the first section")
            if sec.body is None:
                raise L.err(f"{self.n('file', sec.tok)} has no entries: Obb_Load skips the keyword alone")
            if sec.tok in (_obb.EXPRESSIONS, _obb.TRIGGERSCRIPTS):
                self.script_line(L, sec, count)
                continue
            i = count[sec.tok]
            self.label(L, LABEL[sec.tok], i, NOUN[sec.tok])
            if sec.tok == _obb.VARIABLES:
                k = self.keyword(L, "var", "variable id (VAR_...)")[1]
                L.punct("=")
                sec.body.append((k, L.int("the initial value")))
            elif sec.tok == _obb.MOTIONSTATES:
                sec.body.append(self.keyword(L, "motion", "motion state (MS_...)")[1])
            elif sec.tok == _obb.BEHAVIORSTATES:
                m = L.tagged("M", "the motion state index")
                sec.body.append((m, self.keyword(L, "anim", "animation state (AS_...)")[1]))
            else:
                sec.body.append(self.record(L, sec.tok))
            L.end()
            count[sec.tok] += 1
        self.close()
        return sections

    def record(self, L, sec):
        L.punct(":")
        rec = []
        spec = FIELDS[sec]
        while not L.at(None):
            if rec:
                L.punct(",")
            f = self.keyword(L, "file", "field")[1]
            kind = spec.get(f)
            name = self.n("file", f)
            if kind == "str":
                vals = [L.string(f"{name}'s string")]
            elif kind == "float":
                vals = [L.float(name)]
            elif kind == "float3":
                vals = [L.float(f"{name} {c}") for c in "xyz"]
            elif kind == "int":
                vals = [L.int(name)]
            elif kind == "event":
                vals = [self.keyword(L, "event", "event (EV_...)")]
            elif kind == "ids":
                L.punct("[")
                vals = []
                while not L.at("p", "]"):
                    if vals:
                        L.punct(",")
                    vals.append(L.int(f"{name} member"))
                L.punct("]")
            else:
                vals = []
                if not L.at(None) and not L.at("p", ","):
                    known = ", ".join(self.n("file", k) for k in spec)
                    raise L.err(f"{name} takes no value here ({self.n('file', sec)} fields: {known}; "
                                f"any other keyword is ignored by Obb_Load)")
            rec.append((f, vals))
        return rec

    # scripts: a head line, statements (the script's own block), `B<a>-B<b>:` entries
    def script_line(self, L, sec, count):
        if not any(t == ("p", ":") for t in L.toks):
            self.statement(L)
            return
        k, w = L.peek()
        if k == "w" and re.fullmatch(r"B\d+(-B\d+)?", w):
            self.entry(L)
            return
        self.close()
        i = count[sec.tok]
        if sec.tok == _obb.EXPRESSIONS:
            self.label(L, "E", i, "expression")
        elif L.word("on (a trigger script's head)") != "on":
            raise L.err("a trigger script starts `on EV_... [from G<n>] [in R<n>]:`")
        count[sec.tok] += 1
        s = self.script = _obb.Script(size=0)
        self.head_ln = L.ln
        self.block = None
        self.direct = True
        self.first = 0
        self.entry_ln = None
        sec.body.append(s)
        while not L.at("p", ":"):
            w = L.word("an event, `from G<n>`, `in R<n>` or ':'")
            if w == "from":
                s.parts.append((_obb.G, L.tagged("G", "the group (255: any)", 0, 255)))
            elif w == "in":
                s.parts.append((_obb.R, L.tagged("R", "the region (255: any)", 0, 255)))
            elif (ev := self.n.value("event", w)) is not None:
                s.parts.append((_obb.EVENT, ("key", ev)))
            else:
                raise L.err(f"unknown event '{w}' in the script head")
        L.punct(":")
        if L.at("w", "-"):
            L.i += 1
            s.parts.append((_obb.BYTE, []))
            self.direct = False
        L.end()

    def entry(self, L):
        if self.script is None:
            raise L.err("a state entry before any script head")
        self.close_block()
        m = re.fullmatch(r"B(\d+)(?:-B(\d+))?", L.word("B<a>-B<b>"))
        a = int(m[1])
        b = int(m[2]) if m[2] is not None else a
        if a != self.first:
            raise L.err(f"this entry starts at B{self.first} (after the states of the entries before it), not B{a}")
        if not 1 <= b - a + 1 <= 0xFF:
            raise L.err(f"an entry covers 1 to 255 states, not B{a}-B{b}")
        self.first = b + 1
        self.direct = False
        L.punct(":")
        block = []
        self.script.parts += [(_obb.REPEAT, ("int", b - a + 1)), (_obb.BYTE, block)]
        if L.at("w", "-"):
            L.i += 1
        else:
            self.block = block
            self.entry_ln = L.ln
        L.end()

    def statement(self, L):
        if self.script is None:
            raise L.err("a statement before any script head")
        if self.block is None:
            if not self.direct:
                raise L.err("a statement outside a block (after `-`, or between entries)")
            self.block = []
            self.script.parts.append((_obb.BYTE, self.block))
            self.direct = False
        items = []
        while not L.at(None):
            items.append(self.item(L))
        groups, probs = _obb.statements(items)
        short = any("expects" in msg for _, msg in probs)
        if short or len(groups) != 1:
            op = self.n("op", items[0][0])
            spec = _obb.ARGS.get(items[0][0] & 0xFF)
            n = {"in": "1 argument (2 when the first is G)", "shoot": "7 arguments", "raw": "no arguments",
                 None: "no arguments", 0: "no arguments", 1: "1 argument"}.get(spec, f"{spec} arguments")
            if not short:
                extra = self.n("op", items[groups[1][0]][0])
                raise L.err(f"one statement per line: {op} takes {n}, and '{extra}' starts another")
            got = groups[0][1] - groups[0][0] - 1
            raise L.err(f"{op} takes {n} ({' '.join(self.n('op', t) for t in _obb.ARG_TAGS)} items), found {got}")
        self.block += items

    def item(self, L):
        """One code item: `NAME`, `NAME payload` or a glued `<tag><n>`."""
        w = L.word("an opcode or argument")
        t = self.n.value("op", w)
        if t is None:
            m = re.fullmatch(r"([A-Za-z]+)([-+]?\d+)", w)
            t = self.n.value("op", m[1]) if m else None
            if t is None or t not in _obb.INT_ITEMS:
                raise L.err(f"unknown opcode or argument '{w}'")
            return (t, L.int(f"{m[1]}'s value (a code byte)", -128, 255, word=m[2]))
        name = self.n("op", t)
        if t == _obb.S:
            return (t, L.string(f"{name}'s string"))
        if t == _obb.EVENT:
            return (t, self.keyword(L, "event", "event (EV_...)"))
        if t in _obb.INT_ITEMS:
            if t == _obb.V and L.at("w") and (v := self.n.value("var", L.peek()[1])) is not None:
                L.i += 1
                return (t, ("int", v))
            return (t, L.int(f"{name}'s value (a code byte)", -128, 255))
        return (t, None)

    def close_block(self):
        if self.block is not None and not self.block and self.entry_ln is not None:
            raise ScriptError(f"line {self.entry_ln}: an entry without statements: write `B<a>-B<b>: -` for an empty one")
        self.block = None
        self.entry_ln = None

    def close(self):
        if self.script is None:
            return
        self.close_block()
        s = self.script
        if s.parts and not _obb.script_size(s.parts):
            raise ScriptError(f"line {self.head_ln}: a script with a header needs code "
                              f"(Obb_CompileScript reads nothing when Length is 0)")
        self.script = None


def compile_text(text, names=None) -> bytes:
    """An `.OBB.txt` back to the file's bytes."""
    return _obb.write(Compiler(names or Names()).compile(text))


# ---------------------------------------------------------------- extract / rebuild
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
        data = jamfs.read(path)
        try:
            o = _obb.load(data)
            text, problems = Renderer(o, names).render(path)
        except (_obb.ObbError, gol_bin.DecodeError, ValueError, IndexError) as e:
            r.problems.append(f"{path}: {e}")
            continue
        r.problems += [f"{path}: {p}" for p in problems if (path, p) not in KNOWN]
        try:
            if compile_text(text, names) != data:
                r.problems.append(f"{path}: the text compiles to different bytes")
        except (ScriptError, _obb.ObbError, ValueError) as e:
            r.problems.append(f"{path}: the text does not compile back: {e}")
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


def rebuild(src: Path, every: bool) -> tuple:
    """OBB files from `src/GAMEDATA/.../<file>.OBB.txt`: those whose text differs from what
    extract writes for the archive's file (every=True: all)."""
    r = Result()
    names = Names()
    files = {}
    for path in jamfs.by_ext("OBB"):
        f = src / f"{path}.txt"
        if not f.exists():
            continue
        try:
            text = f.read_text()
        except (OSError, UnicodeDecodeError) as e:
            r.problems.append(f"{path}: {e}")
            continue
        if not every:
            try:
                if text == render(path, names)[0]:
                    continue
            except (_obb.ObbError, gol_bin.DecodeError, ValueError, IndexError):
                pass
        try:
            files[path] = compile_text(text, names)
        except (ScriptError, _obb.ObbError, ValueError) as e:
            r.problems.append(f"{path}.txt: {e}")
    r.summary = f"{len(jamfs.by_ext('OBB'))} scripts"
    return r, files
