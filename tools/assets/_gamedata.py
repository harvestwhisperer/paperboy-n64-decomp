"""Shared reading for the game-data token formats (levels, objects, routes, level lists, demo,
effects, headlines): a strict parser that replays GolFileParser's calls, and keyword naming.

`Parser` wraps gol_bin.Reader (the stream as GolBinParser::nextToken hands it out) with the
calls the format readers make (src/main/gol_file_parser.cpp):

- `next()`        nextToken: the next token, any kind;
- `expect(tok)`   expectToken: consumes one token; the game does not check it, this does;
- `read_int()`    readInt: the next token must be an integer form;
- `read_float()`  readFloat: the next token must be a float form;
- `read_str()`    nextToken + stringValue: the next token must be a string.

The game takes a mismatched token silently (readInt of a float keeps the last int); here it is
a FormatError, so a converter fails loudly where the file and the reader disagree.

`Writer` is the reverse, for rebuilding a file from its converted form: the same calls append
plain tokens, and `bytes()` compiles them as the original tools did (`gol_bin.compile_tokens`).
`same_json(path, obj)` tells whether a converted JSON file still holds what the converter would
write now (a rebuild skips it then).
"""
from __future__ import annotations

import json
import re
from pathlib import Path

import gol_bin

LBRACE, RBRACE, LBRACKET, RBRACKET = "{", "}", "[", "]"
PUNCT_TOK = {0x05: "{", 0x06: "}", 0x07: "[", 0x08: "]"}


class FormatError(Exception):
    pass


class Parser:
    def __init__(self, data: bytes):
        self.r = gol_bin.Reader(data)
        self.count = 0  # tokens taken

    def next(self):
        """(kind, value): kind "key" (value the id), "str", "int", "float", "{", "}", "[", "]",
        or (None, None) at the end."""
        self.count += 1
        return self.r.next()

    def at_end(self):
        t = self.r.next()
        self.r.push_back(t)
        return t[0] is None

    def peek(self):
        t = self.r.next()
        self.r.push_back(t)
        return t

    def key(self):
        """nextToken where the game uses the token's id (a keyword)."""
        k, v = self.next()
        if k == "key":
            return v
        if k in ("{", "}", "[", "]"):
            return {"{": 5, "}": 6, "[": 7, "]": 8}[k]
        raise FormatError(f"token {self.count}: expected a keyword, got {k} {v!r}")

    def expect(self, tok):
        """expectToken(tok): tok is a punctuation string or a keyword id."""
        k, v = self.next()
        if isinstance(tok, str):
            if k != tok:
                raise FormatError(f"token {self.count}: expected {tok!r}, got {k} {v!r}")
        elif not (k == "key" and v == tok):
            raise FormatError(f"token {self.count}: expected keyword {tok:#x}, got {k} {v!r}")

    def read_int(self):
        k, v = self.next()
        if k != "int":
            raise FormatError(f"token {self.count}: expected an integer, got {k} {v!r}")
        return v

    def read_float(self):
        k, v = self.next()
        if k != "float":
            raise FormatError(f"token {self.count}: expected a float, got {k} {v!r}")
        return round_f32(v)

    def read_str(self):
        k, v = self.next()
        if k != "str":
            raise FormatError(f"token {self.count}: expected a string, got {k} {v!r}")
        return v

    def read_vec(self, n=3):
        return [self.read_float() for _ in range(n)]

    def begin_array(self):
        """`[ n ] {` (GolFileParser::beginArray): n."""
        self.expect("[")
        n = self.read_int()
        self.expect("]")
        self.expect("{")
        return n

    def counted(self):
        """`[ n ]` alone: n."""
        self.expect("[")
        n = self.read_int()
        self.expect("]")
        return n


class Writer:
    """Plain tokens in Parser's terms; `bytes()` gives the file. `ext` is the format's extension,
    for the formats whose files use structs (gol_bin.STRUCTS)."""

    def __init__(self, ext=None):
        self.toks = []
        self.ext = ext

    def key(self, k):
        """A keyword by id (punctuation ids 5-8 as punctuation)."""
        self.toks.append({5: ("{", None), 6: ("}", None), 7: ("[", None), 8: ("]", None)}.get(k, ("key", k)))

    def punct(self, p):
        self.toks.append((p, None))

    def int(self, v):
        if isinstance(v, bool) or not isinstance(v, int):
            raise FormatError(f"expected an integer, got {v!r}")
        self.toks.append(("int", v))

    def float(self, v):
        if isinstance(v, bool) or not isinstance(v, (int, float)):
            raise FormatError(f"expected a number, got {v!r}")
        self.toks.append(("float", float(v)))

    def str(self, v):
        if not isinstance(v, str):
            raise FormatError(f"expected a string, got {v!r}")
        self.toks.append(("str", v))

    def vec(self, vs, n=3):
        if len(vs) != n:
            raise FormatError(f"expected {n} numbers, got {vs!r}")
        for v in vs:
            self.float(v)

    def value(self, kind, v):
        """A token as `Parser.next()` returned it: (kind, value)."""
        if kind == "key":
            self.key(v)
        elif kind in ("{", "}", "[", "]"):
            self.punct(kind)
        else:
            getattr(self, kind)(v)

    def begin_array(self, n):
        """`[ n ] {`"""
        self.counted(n)
        self.punct("{")

    def counted(self, n):
        """`[ n ]`"""
        self.punct("[")
        self.int(n)
        self.punct("]")

    def bytes(self):
        return gol_bin.compile_tokens(self.toks, self.ext)


def same_json(path, obj):
    """True if the JSON file at `path` holds `obj` (as written: tuples are lists), key order
    included, since writers follow it."""
    try:
        return json.dumps(json.loads(Path(path).read_text())) == json.dumps(obj)
    except (OSError, ValueError):
        return False


def dumps(obj, indent: int = 0, width: int = 100) -> str:
    """JSON with every list or object that fits in `width` characters on one line."""
    flat = json.dumps(obj)
    if len(flat) + indent <= width or not isinstance(obj, (list, dict)) or not obj:
        return flat
    pad = " " * (indent + 1)
    if isinstance(obj, list):
        items = [pad + dumps(v, indent + 1, width) for v in obj]
        return "[\n" + ",\n".join(items) + "\n" + " " * indent + "]"
    items = [f"{pad}{json.dumps(k)}: {dumps(v, indent + 1, width)}"
             for k, v in obj.items()]
    return "{\n" + ",\n".join(items) + "\n" + " " * indent + "}"


def round_f32(v):
    """A float as the shortest decimal that gives the same f32 (for JSON)."""
    import struct

    raw = struct.pack("<f", v)
    for prec in range(1, 18):
        s = f"{v:.{prec}g}"
        if struct.pack("<f", float(s)) == raw:
            return float(s)
    return v


class Keys:
    """A format's keyword names (tools/assets/keywords/<EXT>.tsv), by context."""

    def __init__(self, ext):
        self.ext = ext
        self._ctx = {}
        self._inv = {}

    def name(self, value, context=""):
        if context not in self._ctx:
            self._ctx[context] = gol_bin.load_keys(self.ext, context)
        names = self._ctx[context]
        if value in names:
            return names[value]
        if context and value in self._ctx.setdefault("", gol_bin.load_keys(self.ext, "")):
            return self._ctx[""][value]
        return f"k{value:02x}" if value < 0x100 else f"x{value:04x}"

    def id(self, name, context=""):
        """The reverse of `name`: a keyword id from its name (the context's rows first, then the
        plain ones; `k<hex2>`/`x<hex4>` for unnamed keywords)."""
        for ctx in dict.fromkeys((context, "")):
            self.name(0, ctx)  # loads the context
            inv = self._inv.setdefault(ctx, {n: v for v, n in self._ctx[ctx].items()})
            if name in inv:
                return inv[name]
        if isinstance(name, str) and re.fullmatch(r"k[0-9a-f]{2}|x[0-9a-f]{4}", name):
            return int(name[1:], 16)
        raise FormatError(f"{self.ext}: no keyword named {name!r}")


def camel(name):
    """`SourceFile` -> `sourceFile` (JSON field names from keyword names)."""
    return name[:1].lower() + name[1:] if name else name


def safe_name(s):
    return re.sub(r"[^A-Za-z0-9_.-]", "_", s)
