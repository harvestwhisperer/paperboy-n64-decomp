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
"""
from __future__ import annotations

import re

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

    def name(self, value, context=""):
        if context not in self._ctx:
            self._ctx[context] = gol_bin.load_keys(self.ext, context)
        names = self._ctx[context]
        if value in names:
            return names[value]
        if context and value in self._ctx.setdefault("", gol_bin.load_keys(self.ext, "")):
            return self._ctx[""][value]
        return f"k{value:02x}" if value < 0x100 else f"x{value:04x}"


def camel(name):
    """`SourceFile` -> `sourceFile` (JSON field names from keyword names)."""
    return name[:1].lower() + name[1:] if name else name


def safe_name(s):
    return re.sub(r"[^A-Za-z0-9_.-]", "_", s)
