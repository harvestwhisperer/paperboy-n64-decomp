#!/usr/bin/env python3
"""Codec for the engine's binary token files (GolBinParser; `docs/formats/gol_bin.md`).

Most files in the LJAM archive (*.GDB, *.MDB, *.LDB, *.OBB, ...) are token streams that
`GolBinParser::nextToken` reads. This module

- decodes a stream into events that keep every encoding choice (`decode`), and encodes them
  back byte for byte (`encode`);
- compiles a plain token sequence the way the original tools did (`compile_tokens`), so a
  converter can write tokens and get the archive's bytes;
- prints them as text (`to_text`) and parses that text back (`from_text`), so a file can be
  read, edited and rebuilt;
- reads a stream the way the game does (`Reader`: typed values, struct and repeat expansion),
  for the per-format tools.

    gol_bin.py dump FILE [--keys EXT]       text form on stdout
    gol_bin.py build TEXT OUT               text form back to binary
    gol_bin.py check FILE...                decode -> text -> encode must give the same bytes,
                                            and so must compiling the plain tokens
    gol_bin.py tokens FILE                  the values the game's reader sees, one per line

Keyword names come from `tools/assets/keywords/<EXT>.tsv` (value, name, context, status,
evidence; `load_keys`); without a name a keyword prints as `k<hex>`.
"""

import argparse
import functools
import re
import struct
import sys
from fractions import Fraction
from pathlib import Path

KEYWORD_DIR = Path(__file__).resolve().parent / "keywords"

# token bytes (include/types/gol_file_parser.h, ParrotToken)
STRING, FLOAT, INT, LBRACE, RBRACE, LBRACKET, RBRACKET = 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
SBYTE, BYTE, SHORT, USHORT, FIX12, FIX5, SHORTF, NORMB, EXT, REPEAT, ARRAY, STRUCTDEF = range(0x0B, 0x17)
STRUCT0, NSTRUCTS = 0x17, 0x10
ARRAY_SEQ = (LBRACKET, INT, RBRACKET, RBRACKET)  # sArrayTokenSequence

# value types: token -> (text tag, payload size)
VALUE = {
    STRING: ("str", None),
    FLOAT: ("f32", 4),
    INT: ("i32", 4),
    SBYTE: ("i8", 1),
    BYTE: ("u8", 1),
    SHORT: ("i16", 2),
    USHORT: ("u16", 2),
    FIX12: ("q12", 2),
    FIX5: ("q5", 2),
    SHORTF: ("q0", 2),
    NORMB: ("n8", 1),
}
TAG = {tag: tok for tok, (tag, _) in VALUE.items()}
PUNCT = {LBRACE: "{", RBRACE: "}", LBRACKET: "[", RBRACKET: "]"}
PUNCT_TOK = {v: k for k, v in PUNCT.items()}
SCALE = {FIX12: 4096, FIX5: 32, SHORTF: 1}


class DecodeError(Exception):
    pass


# ---------------------------------------------------------------- events
# ("key", id, ext)             keyword (any token without a payload); ext: written as EXT + u16
# ("punct", tok)               { } [ ]
# ("val", tok, raw)            a value token and its raw payload (bytes; str without its NUL)
# ("def", sid, [(tok, ext)])   struct definition: sid 0..15, member token types
# ("inst", sid, [raw...])      one struct instance (token 0x17+sid); raw per member, None for
#                              members without payload
# ("repeat", count, type, ext, items)  REPEAT: items are raws (value type), member lists
#                              (struct type), or i32 raws (ARRAY type)
# ("array", raw)               ARRAY token: "[ i32 ] ]"


def _payload(data, pos, tok):
    if tok == STRING:
        end = data.find(b"\0", pos)
        if end < 0:
            raise DecodeError(f"unterminated string at {pos:#x}")
        return data[pos:end], end + 1
    size = VALUE[tok][1]
    if pos + size > len(data):
        raise DecodeError(f"truncated value at {pos:#x}")
    return data[pos : pos + size], pos + size


def decode(data):
    """Decode a token stream into events (see above)."""
    ev = []
    defs = {}
    pos = 0
    n = len(data)

    def u8():
        nonlocal pos
        if pos >= n:
            raise DecodeError("truncated")
        pos += 1
        return data[pos - 1]

    def u16():
        nonlocal pos
        if pos + 2 > n:
            raise DecodeError("truncated")
        pos += 2
        return data[pos - 2] | data[pos - 1] << 8

    def member(tok):
        nonlocal pos
        if tok in VALUE:
            raw, pos = _payload(data, pos, tok)
            return raw
        if tok == STRING:
            raise AssertionError
        return None

    def instance(sid):
        if sid not in defs:
            raise DecodeError(f"struct {sid + STRUCT0:#x} used before its definition at {pos:#x}")
        return [member(t) for t, _ in defs[sid]]

    while pos < n:
        at = pos
        tok = u8()
        if tok in VALUE:
            raw, pos = _payload(data, pos, tok)
            ev.append(("val", tok, raw))
        elif tok in PUNCT:
            ev.append(("punct", tok))
        elif tok == EXT:
            ev.append(("key", u16(), True))
        elif tok == STRUCTDEF:
            sid = u8() - STRUCT0
            count = u8()
            if not 0 <= sid < NSTRUCTS:
                raise DecodeError(f"bad struct id at {at:#x}")
            members = []
            for _ in range(count):
                t = u8()
                members.append((u16(), True) if t == EXT else (t, False))
            defs[sid] = members
            ev.append(("def", sid, members))
        elif tok == REPEAT:
            count = u16()
            t = u8()
            ext = t == EXT
            if ext:
                t = u16()
            if STRUCT0 <= t < STRUCT0 + NSTRUCTS:
                items = [instance(t - STRUCT0) for _ in range(count)]
            elif t == ARRAY:
                items = []
                for _ in range(count):
                    raw, pos = _payload(data, pos, INT)
                    items.append(raw)
            elif t in VALUE:
                items = []
                for _ in range(count):
                    raw, pos = _payload(data, pos, t)
                    items.append(raw)
            else:  # payload-less token repeated
                items = [None] * count
            ev.append(("repeat", count, t, ext, items))
        elif tok == ARRAY:
            raw, pos = _payload(data, pos, INT)
            ev.append(("array", raw))
        elif STRUCT0 <= tok < STRUCT0 + NSTRUCTS:
            ev.append(("inst", tok - STRUCT0, instance(tok - STRUCT0)))
        else:
            ev.append(("key", tok, False))
    return ev


def encode(events):
    out = bytearray()

    def tok_bytes(t, ext):
        return bytes([EXT]) + struct.pack("<H", t) if ext else bytes([t])

    def raw_bytes(t, raw):
        return raw + b"\0" if t == STRING else raw

    defs = {}
    for e in events:
        k = e[0]
        if k == "key":
            out += tok_bytes(e[1], e[2])
        elif k == "punct":
            out.append(e[1])
        elif k == "val":
            out.append(e[1])
            out += raw_bytes(e[1], e[2])
        elif k == "def":
            defs[e[1]] = e[2]
            out += bytes([STRUCTDEF, e[1] + STRUCT0, len(e[2])])
            for t, ext in e[2]:
                out += tok_bytes(t, ext)
        elif k == "inst":
            out.append(e[1] + STRUCT0)
            for (t, _), raw in zip(defs[e[1]], e[2]):
                if raw is not None:
                    out += raw_bytes(t, raw)
        elif k == "repeat":
            _, count, t, ext, items = e
            out.append(REPEAT)
            out += struct.pack("<H", count)
            out += tok_bytes(t, ext)
            for it in items:
                if STRUCT0 <= t < STRUCT0 + NSTRUCTS:
                    for (mt, _), raw in zip(defs[t - STRUCT0], it):
                        if raw is not None:
                            out += raw_bytes(mt, raw)
                elif it is not None:
                    out += raw_bytes(INT if t == ARRAY else t, it)
        elif k == "array":
            out.append(ARRAY)
            out += e[1]
    return bytes(out)


# The original tools' struct definitions, per format: struct id -> member tokens (value types, or
# the keyword that starts the struct). Every file of a format uses these and no others.
STRUCTS = {
    "MDB": {0: (0x28, INT, INT, INT, INT), 1: (0x29, INT, INT, INT, INT)},
    "TDB": {0: (0x2C, INT, INT, INT)},
    "GDB": {0: (SHORTF, SHORTF, SHORTF, FIX12, FIX12, BYTE, BYTE, BYTE, BYTE),  # a colour vertex
            2: (BYTE, BYTE, BYTE),                                              # a face
            3: (0x31, BYTE, USHORT, USHORT), 4: (0x2D, USHORT, USHORT),         # LoadVertices, Faces
            5: (0x27, USHORT), 6: (0x32, USHORT)},                              # Material, Bone
    "ADB": {0: (FIX5, FIX5, FIX5), 1: (NORMB, NORMB, NORMB, NORMB), 2: (SHORT,)},
    "SDB": {0: (0x28, FLOAT, FLOAT, FLOAT), 1: (0x29, FLOAT, FLOAT, FLOAT, FLOAT)},
    "BVB": {0: (USHORT, USHORT, USHORT, USHORT)},
    "BDB": {0: (0x28, USHORT, USHORT, USHORT, FIX12, FIX12, FIX12, FLOAT),
            1: (0x29, USHORT, USHORT, USHORT, SHORT, SHORT, SHORT)},
    "WDB": {0: (0x31, FLOAT, FLOAT, FLOAT), 1: (0x32, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT, FLOAT),
            2: (0x33, INT, INT, INT, FLOAT)},
}
_INT_FMT = {BYTE: "<B", SBYTE: "<b", SHORT: "<h", USHORT: "<H", INT: "<i"}
_INT_RANGE = {BYTE: (0, 0xFF), SBYTE: (-0x80, 0x7F), SHORT: (-0x8000, 0x7FFF), USHORT: (0, 0xFFFF),
              INT: (-0x80000000, 0x7FFFFFFF)}


def _fit(member, kind, v):
    """The payload of token (kind, v) as a struct member of type `member`, or None if it does
    not fit: integers by range, fixed point by range too (the fraction is truncated), `NORMB`
    for -1 < v <= 1 (v * 127, truncated)."""
    if member not in VALUE:
        return b"" if kind == "key" and v == member else None
    if member in _INT_FMT:
        lo, hi = _INT_RANGE[member]
        return struct.pack(_INT_FMT[member], v) if kind == "int" and lo <= v <= hi else None
    if kind == "float+":
        if member == NORMB and v < 0:
            return None
    elif kind != "float":
        return None
    if member == FLOAT:
        return struct.pack("<f", v)
    if member == NORMB:
        # a multiple of 1/127 comes back as itself whatever its float rounding
        return struct.pack("<b", int(v * 127 + (1e-4 if v > 0 else -1e-4))) if -1.0 < v <= 1.0 else None
    raw = struct.unpack("<f", struct.pack("<f", v))[0] * SCALE[member]  # as an f32: a short decimal is exact again
    return struct.pack("<h", int(raw)) if -32768 < raw < 32768 else None


def _units(tokens, structs):
    """The tokens as units (type bytes, payload): plain tokens, and struct instances where the
    original compiler makes them. It reads tokens with every struct still possible and drops
    those a token does not fit; the longest struct completed wins and reading resumes after it.
    When none completes, every token read so far is plain, the one that failed included (so a
    struct starting inside them is missed: `38 (34 5 255)` beside `(38 34 5) 255` in the GDBs)."""
    members = [(bytes([STRUCT0 + sid]), ms) for sid, ms in sorted((structs or {}).items())]
    out = []
    i, n = 0, len(tokens)
    while i < n:
        alive = [(tb, ms, b"") for tb, ms in members]
        best = None
        read = 0
        while alive and i + read < n:
            kind, v = tokens[i + read]
            read += 1
            left = []
            for tb, ms, payload in alive:
                raw = _fit(ms[read - 1], kind, v)
                if raw is None:
                    continue
                if len(ms) == read:
                    if best is None or best[0] < read:
                        best = (read, tb, payload + raw)
                else:
                    left.append((tb, ms, payload + raw))
            alive = left
        if best:
            out.append(best[1:])
            i += best[0]
        else:
            read = max(read, 1)
            out += [_plain(*t) for t in tokens[i:i + read]]
            i += read
    return out


def _plain(k, v):
    if k == "key":
        if not 0x27 <= v <= 0xFFFF:
            raise ValueError(f"keyword {v:#x} out of range")
        return (bytes([EXT]) + struct.pack("<H", v) if v >= 0x100 else bytes([v])), b""
    if k in PUNCT_TOK:
        return bytes([PUNCT_TOK[k]]), b""
    if k == "int":
        return bytes([INT]), struct.pack("<i", v)
    if k in ("float", "float+"):
        return bytes([FLOAT]), struct.pack("<f", v)
    if k == "str":
        if "\0" in v:
            raise ValueError("a string with a NUL")
        return bytes([STRING]), v.encode("latin1") + b"\0"
    raise ValueError(f"token kind {k!r}")


def compile_tokens(tokens, ext=None):
    """The original compiler's bytes for a plain token sequence (`Reader` tuples: ("key", id),
    ("int", v), ("float", v), ("str", s), ("{"/"}"/"["/"]", None)) of a file of format `ext`
    (STRUCTS; without one, or for a format not listed, no structs). Its rules, which reproduce
    every token file in the archive:
    - ints are i32 and floats f32; keywords from 0x100 use EXT; values in a struct take its
      member types (`_fit`, `_units`);
    - a run of 4 or more units of the same type (the same keyword or punctuation, values of the
      same type, instances of the same struct) is one REPEAT (at most 0xFFFF);
    - a struct is defined once, just before the run of equal units that precedes its first use.

    A `Reader` reads NORMB unsigned, as the game does (253 is 1.992; only a rotation's s8 makes it
    -3/127 again): give such values signed (-3/127). A negative number the game keeps as a float
    must not become a NORMB: ("float+", v) never does (the original tool did not mind)."""
    structs = STRUCTS.get((ext or "").upper(), {})
    units = _units(tokens, structs)
    runs = []  # (type bytes, encoded)
    i = 0
    while i < len(units):
        t = units[i][0]
        j = i + 1
        while j < len(units) and units[j][0] == t and j - i < 0xFFFF:
            j += 1
        if j - i >= 4:
            runs.append((t, bytes([REPEAT]) + struct.pack("<H", j - i) + t + b"".join(u[1] for u in units[i:j])))
        else:
            runs.append((t, b"".join(t + u[1] for u in units[i:j])))
        i = j
    defs_at = {}
    seen = set()
    for k, (t, _) in enumerate(runs):
        sid = t[0] - STRUCT0
        if len(t) == 1 and sid in structs and t not in seen:
            seen.add(t)
            defs_at.setdefault(max(k - 1, 0), []).append(
                bytes([STRUCTDEF, t[0], len(structs[sid])])
                + b"".join(bytes([m]) if m < 0x100 else bytes([EXT]) + struct.pack("<H", m) for m in structs[sid]))
    return b"".join(b"".join(defs_at.get(k, [])) + r for k, (_, r) in enumerate(runs))


def plain_tokens(data):
    """A file as the plain tokens `compile_tokens` takes: `Reader`'s, with NORMB signed."""
    r = Reader(data)
    r.signed = True
    return list(r)


# ---------------------------------------------------------------- values
def value(tok, raw):
    """The value the game sees for a value token's raw payload."""
    if tok == STRING:
        return raw.decode("latin1")
    if tok == FLOAT:
        return struct.unpack("<f", raw)[0]
    if tok == INT:
        return struct.unpack("<i", raw)[0]
    if tok in (SBYTE, BYTE):  # the reader takes both bytes unsigned
        return raw[0]
    if tok == SHORT:
        return struct.unpack("<h", raw)[0]
    if tok == USHORT:
        return struct.unpack("<H", raw)[0]
    if tok in SCALE:
        return struct.unpack("<h", raw)[0] / SCALE[tok]
    if tok == NORMB:
        return raw[0] * 0.007874015719
    raise ValueError(tok)


def _fmt_float(raw):
    f = struct.unpack("<f", raw)[0]
    if f != f or f in (float("inf"), float("-inf")):
        return f"0x{struct.unpack('<I', raw)[0]:08x}f"
    for prec in range(1, 18):
        s = f"{f:.{prec}g}"
        if struct.pack("<f", float(s)) == raw:
            break
    if "e" not in s and "." not in s:
        s += ".0"
    return s


def _fmt_fixed(raw, scale):
    v = Fraction(struct.unpack("<h", raw)[0], scale)
    if v.denominator == 1:
        return f"{v.numerator}"
    # an exact decimal: the denominator is a power of two
    digits = v.denominator.bit_length() - 1
    s = f"{float(v):.{digits}f}".rstrip("0")
    return s


def fmt_value(tok, raw, tagged=True):
    if tok == STRING:
        s = raw.decode("latin1")
        s = s.replace("\\", "\\\\").replace('"', '\\"')
        s = re.sub(r"[\x00-\x1f\x7f-\xff]", lambda m: f"\\x{ord(m.group()):02x}", s)
        return f'"{s}"'
    if tok == FLOAT:
        return _fmt_float(raw)
    if tok == INT:
        return str(struct.unpack("<i", raw)[0])
    if tok in SCALE:
        s = _fmt_fixed(raw, SCALE[tok])
    elif tok == NORMB:
        s = str(raw[0])
    else:
        s = str(value(tok, raw))
    return f"{s}{VALUE[tok][0]}" if tagged else s


def parse_value(tok, text):
    if tok == STRING:
        if not (text.startswith('"') and text.endswith('"')):
            raise ValueError(f"expected a string: {text}")
        body = text[1:-1]
        out = bytearray()
        i = 0
        while i < len(body):
            c = body[i]
            if c == "\\":
                if body[i + 1] == "x":
                    out.append(int(body[i + 2 : i + 4], 16))
                    i += 4
                    continue
                out.append(ord(body[i + 1]))
                i += 2
                continue
            out.append(ord(c))
            i += 1
        return bytes(out)
    if tok == FLOAT:
        if text.startswith("0x"):
            return struct.pack("<I", int(text[:-1], 16))
        return struct.pack("<f", float(text))
    if tok == INT:
        return struct.pack("<i", int(text))
    tag = VALUE[tok][0]
    if text.endswith(tag):
        text = text[: -len(tag)]
    if tok in (SBYTE, BYTE, NORMB):
        return bytes([int(text)])
    if tok == SHORT:
        return struct.pack("<h", int(text))
    if tok == USHORT:
        return struct.pack("<H", int(text))
    if tok in SCALE:
        v = Fraction(text) * SCALE[tok]
        if v.denominator != 1:
            raise ValueError(f"{text} is not a multiple of 1/{SCALE[tok]}")
        return struct.pack("<h", int(v))
    raise ValueError(tok)


# ---------------------------------------------------------------- keyword names
@functools.lru_cache(maxsize=None)
def load_keys(ext, context=""):
    """{id: name} from tools/assets/keywords/<EXT>.tsv, the rows of one context.

    Columns: value, name, context, status, evidence. A format whose keyword values mean
    different things in different places (OBB) gives each place a context; the generic dump
    uses the rows with an empty context."""
    path = KEYWORD_DIR / f"{ext.upper()}.tsv"
    names = {}
    if path.exists():
        for line in path.read_text().splitlines():
            if not line or line.startswith("#") or line.startswith("value\t"):
                continue
            f = line.split("\t")
            if (f[2] if len(f) > 2 else "") != context:
                continue
            if f[1] in RESERVED or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", f[1]) \
                    or re.fullmatch(r"(k[0-9a-f]{2}|x[0-9a-f]{4}|s[0-9a-f]{2})", f[1]):
                sys.exit(f"{path}: keyword name {f[1]!r} is reserved or not an identifier")
            v = int(f[0], 0)
            if v in names:
                sys.exit(f"{path}: two names for {v:#x} in context {context!r}")
            names[v] = f[1]
    return names


RESERVED = {"def", "repeat", "end", "array", "nan", "inf"} | set(TAG)


def key_text(t, ext, names):
    """A keyword's word: its name, `k<hex>` without one; written as EXT + u16: `x<hex4>`/`name!`."""
    if ext:
        return f"{names[t]}!" if t in names else f"x{t:04x}"
    return names.get(t, f"k{t:02x}")


def type_text(t, ext, names):
    if not ext and t in VALUE:
        return VALUE[t][0]
    if not ext and t in PUNCT:
        return PUNCT[t]
    return key_text(t, ext, names)


# ---------------------------------------------------------------- text form
WRAP = 12


def to_text(events, names=None, header=None):
    names = names or {}
    lines = []
    if header:
        lines.append(f"# {header}")
    depth = 0
    cur = []
    defs = {}

    def flush():
        if cur:
            lines.append("  " * depth + " ".join(cur))
            cur.clear()

    def inst_text(sid, raws):
        parts = []
        for (t, ext), raw in zip(defs[sid], raws):
            parts.append(type_text(t, ext, names) if raw is None else fmt_value(t, raw, tagged=False))
        return f"({sid + STRUCT0:02x}: " + " ".join(parts) + ")"

    for e in events:
        k = e[0]
        if k == "key":
            flush()
            cur.append(key_text(e[1], e[2], names))
        elif k == "punct":
            if e[1] == LBRACE:
                cur.append("{")
                flush()
                depth += 1
            elif e[1] == RBRACE:
                flush()
                depth = max(depth - 1, 0)
                lines.append("  " * depth + "}")
            else:
                cur.append(PUNCT[e[1]])
        elif k == "val":
            cur.append(fmt_value(e[1], e[2]))
        elif k == "def":
            flush()
            defs[e[1]] = e[2]
            members = " ".join(type_text(t, x, names) for t, x in e[2])
            lines.append("  " * depth + f"def {e[1] + STRUCT0:02x}: {members} ;")
        elif k == "inst":
            cur.append(inst_text(e[1], e[2]))
        elif k == "repeat":
            _, count, t, ext, items = e
            flush()
            if STRUCT0 <= t < STRUCT0 + NSTRUCTS and not ext:
                lines.append("  " * depth + f"repeat {count} s{t:02x}:")
                for it in items:
                    lines.append("  " * (depth + 1) + inst_text(t - STRUCT0, it))
            elif t == ARRAY and not ext:
                vals = [str(struct.unpack("<i", r)[0]) for r in items]
                lines.append("  " * depth + f"repeat {count} array: " + " ".join(vals))
            elif t in VALUE and not ext:
                vals = [fmt_value(t, r, tagged=False) for r in items]
                head = "  " * depth + f"repeat {count} {VALUE[t][0]}:"
                if len(vals) <= WRAP:
                    lines.append(head + " " + " ".join(vals))
                else:
                    lines.append(head)
                    for i in range(0, len(vals), WRAP):
                        lines.append("  " * (depth + 1) + " ".join(vals[i : i + WRAP]))
            else:
                lines.append("  " * depth + f"repeat {count} {type_text(t, ext, names)}:")
            lines.append("  " * depth + "end")
        elif k == "array":
            cur.append(f"array {struct.unpack('<i', e[1])[0]}")
    flush()
    return "\n".join(lines) + "\n"


_TOKEN_RE = re.compile(r'"(?:[^"\\]|\\.)*"|\(|\)|[^\s()]+')


def from_text(text, names=None):
    names = names or {}
    by_name = {v: k for k, v in names.items()}
    words = []
    for line in text.splitlines():
        s = line.strip()
        if s.startswith("#"):
            continue
        words += _TOKEN_RE.findall(s)
    words.append(None)
    i = 0
    ev = []
    defs = {}

    def peek():
        return words[i]

    def take():
        nonlocal i
        i += 1
        return words[i - 1]

    def parse_key(w):
        if w.endswith("!"):
            return by_name[w[:-1]], True
        if re.fullmatch(r"x[0-9a-f]{4}", w):
            return int(w[1:], 16), True
        if re.fullmatch(r"k[0-9a-f]{2}", w):
            return int(w[1:], 16), False
        if w in by_name:
            return by_name[w], False
        raise ValueError(f"unknown word {w!r}")

    def parse_type(w):
        if w in TAG:
            return TAG[w], False
        if w in PUNCT_TOK:
            return PUNCT_TOK[w], False
        return parse_key(w)

    def literal(w):
        """A value word outside a struct: its token comes from its form."""
        if w.startswith('"'):
            return STRING, parse_value(STRING, w)
        for tag, tok in TAG.items():
            if tok not in (STRING, FLOAT, INT) and w.endswith(tag) and re.match(r"-?[0-9.]", w):
                return tok, parse_value(tok, w)
        if re.fullmatch(r"-?[0-9]+", w):
            return INT, parse_value(INT, w)
        if re.fullmatch(r"-?[0-9.]+(e[-+]?[0-9]+)?|0x[0-9a-f]{8}f|-?inf|nan", w):
            return FLOAT, parse_value(FLOAT, w)
        return None

    def instance():
        assert take() == "("
        sid = int(take()[:-1], 16) - STRUCT0
        raws = []
        for t, _ext in defs[sid]:
            w = take()
            raws.append(parse_value(t, w) if t in VALUE else None)
        assert take() == ")"
        return sid, raws

    while peek() is not None:
        w = peek()
        if w == "def":
            take()
            sid = int(take()[:-1], 16) - STRUCT0
            members = []
            while peek() != ";":
                members.append(parse_type(take()))
            take()
            defs[sid] = members
            ev.append(("def", sid, members))
        elif w == "repeat":
            take()
            count = int(take())
            tw = take().rstrip(":")
            if re.fullmatch(r"s[0-9a-f]{2}", tw):
                t, ext = int(tw[1:], 16), False
            else:
                t, ext = parse_type(tw)
            items = []
            while peek() != "end":
                if STRUCT0 <= t < STRUCT0 + NSTRUCTS and not ext:
                    items.append(instance()[1])
                elif t == ARRAY and not ext:
                    items.append(parse_value(INT, take()))
                else:
                    items.append(parse_value(t, take()))
            take()
            if not items and not (t in VALUE or t == ARRAY or STRUCT0 <= t < STRUCT0 + NSTRUCTS):
                items = [None] * count
            ev.append(("repeat", count, t, ext, items))
        elif w == "(":
            sid, raws = instance()
            ev.append(("inst", sid, raws))
        elif w == "array":
            take()
            ev.append(("array", parse_value(INT, take())))
        elif w in PUNCT_TOK:
            take()
            ev.append(("punct", PUNCT_TOK[w]))
        else:
            take()
            lit = literal(w)
            if lit:
                ev.append(("val", *lit))
            else:
                ev.append(("key", *parse_key(w)))
    return ev


# ---------------------------------------------------------------- the game's view
class Reader:
    """Reads a token stream the way GolBinParser::nextToken does: structs, repeats and arrays
    expand into plain tokens; compact numbers become INT/FLOAT. `next()` returns
    (kind, value) with kind "key", "str", "int", "float", "{", "}", "[", "]", or None at the end."""

    def __init__(self, data):
        self.data = data
        self.pos = 0
        self.queue = []
        self.defs = {}
        self.pushed = None
        self.signed = False  # NORMB as signed / 127 (plain_tokens), not as the game reads it

    def _flat(self, tok, raw):
        if tok == STRING:
            return ("str", value(tok, raw))
        if tok == NORMB and self.signed:
            return ("float", struct.unpack("b", raw)[0] / 127)
        if tok in (FLOAT, FIX12, FIX5, SHORTF, NORMB):
            return ("float", value(tok, raw))
        return ("int", value(tok, raw))

    def _member(self, tok):
        if tok in VALUE:
            raw, self.pos = _payload(self.data, self.pos, tok)
            return self._flat(tok, raw)
        if tok in PUNCT:
            return (PUNCT[tok], None)
        return ("key", tok)

    def _u8(self):
        self.pos += 1
        return self.data[self.pos - 1]

    def _u16(self):
        self.pos += 2
        return self.data[self.pos - 2] | self.data[self.pos - 1] << 8

    def _expand(self, kind, n, t=None):
        """Queue the member token types of n repeats; payloads are read lazily, in order."""
        if kind == "struct":
            self.queue += [m for _ in range(n) for m, _x in self.defs[t]]
        elif kind == "array":
            self.queue += list(ARRAY_SEQ) * n
        else:
            self.queue += [t] * n

    def next(self):
        if self.pushed is not None:
            tok, self.pushed = self.pushed, None
            return tok
        while True:
            if self.queue:
                return self._member(self.queue.pop(0))
            if self.pos >= len(self.data):
                return (None, None)
            tok = self._u8()
            if tok in VALUE:
                raw, self.pos = _payload(self.data, self.pos, tok)
                return self._flat(tok, raw)
            if tok in PUNCT:
                return (PUNCT[tok], None)
            if tok == EXT:
                return ("key", self._u16())
            if tok == STRUCTDEF:
                sid = self._u8() - STRUCT0
                count = self._u8()
                members = []
                for _ in range(count):
                    t = self._u8()
                    members.append((self._u16(), True) if t == EXT else (t, False))
                self.defs[sid] = members
                continue
            if tok == REPEAT:
                count = self._u16()
                t = self._u8()
                if t == EXT:
                    t = self._u16()
                if STRUCT0 <= t < STRUCT0 + NSTRUCTS:
                    self._expand("struct", count, t - STRUCT0)
                elif t == ARRAY:
                    self._expand("array", count)
                else:
                    self._expand("value", count, t)
                continue
            if tok == ARRAY:
                self._expand("array", 1)
                continue
            if STRUCT0 <= tok < STRUCT0 + NSTRUCTS:
                self._expand("struct", 1, tok - STRUCT0)
                continue
            return ("key", tok)

    def push_back(self, tok):
        self.pushed = tok

    def __iter__(self):
        while True:
            t = self.next()
            if t[0] is None:
                return
            yield t


# ---------------------------------------------------------------- CLI
def ext_of(path):
    return Path(path).suffix.lstrip(".").upper()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("dump")
    p.add_argument("file")
    p.add_argument("--keys", help="keyword table (default: the file's extension)")
    p = sub.add_parser("build")
    p.add_argument("text")
    p.add_argument("out")
    p.add_argument("--keys", help="keyword table (default: the extension before .txt)")
    p = sub.add_parser("check")
    p.add_argument("files", nargs="+")
    p = sub.add_parser("tokens")
    p.add_argument("file")
    a = ap.parse_args()

    if a.cmd == "dump":
        data = Path(a.file).read_bytes()
        names = load_keys(a.keys or ext_of(a.file))
        sys.stdout.write(to_text(decode(data), names, header=Path(a.file).name))
    elif a.cmd == "build":
        stem = Path(a.text).name
        ext = a.keys or ext_of(stem[:-4] if stem.lower().endswith(".txt") else stem)
        Path(a.out).write_bytes(encode(from_text(Path(a.text).read_text(), load_keys(ext))))
    elif a.cmd == "check":
        bad = 0
        for f in a.files:
            data = Path(f).read_bytes()
            names = load_keys(ext_of(f))
            try:
                ev = decode(data)
                if encode(ev) != data:
                    raise DecodeError("encode(decode) differs")
                if encode(from_text(to_text(ev, names), names)) != data:
                    raise DecodeError("text round trip differs")
                if compile_tokens(plain_tokens(data), ext_of(f)) != data:
                    raise DecodeError("compile_tokens differs")
            except (DecodeError, ValueError, KeyError, AssertionError, IndexError) as e:
                print(f"{f}: {e}")
                bad += 1
        print(f"{len(a.files) - bad}/{len(a.files)} round-trip")
        sys.exit(1 if bad else 0)
    elif a.cmd == "tokens":
        for kind, v in Reader(Path(a.file).read_bytes()):
            print(kind if v is None else f"{kind}\t{v:#x}" if kind == "key" else f"{kind}\t{v!r}")


if __name__ == "__main__":
    main()
