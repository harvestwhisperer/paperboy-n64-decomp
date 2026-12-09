"""The LZSS codec of the archive's .BMP images: `lzss_decompress` (src/main/lzss.cpp) and an
encoder that reproduces the original tool's output byte for byte.

Stream (one block of at most 1000 bytes): the first byte literal; then groups of a control byte
(bit 7 first) and 8 items: a clear bit is a literal byte, a set bit a back reference
`b0 b1 [b2]`: distance ((b0 & 0xF0) << 4) + b1 (1..4095), length 0x12 - (b0 & 0xF) (3..17), or
0x12 + b2 (18..273) when the nibble is 0. `00 00` ends the stream.

The original encoder, recovered from the archive (every LZSS block in it is reproduced):
- Greedy: at each position it takes the match its search finds (a match of 3 or more always
  wins over a literal); lengths 18-20 are cut to 17 (their 3-byte form saves nothing), and the
  next position starts where the emitted item ends.
- The search is a red-black tree (std::map-like, insertion fix-up as in CLRS) of every earlier
  position of the block, ordered by the 273 bytes from that position. Every position is
  inserted when it is reached, inside matches too. The lookup walks from the root and keeps the
  first node whose common prefix with the key is strictly longer than the best so far, then
  goes left or right by the comparison; a node whose 273 bytes equal the key's is replaced by
  the new position (it keeps the node's place and colour). The length is clipped to the block's
  end afterwards.
- The comparison reads past the block's end into the tool's 1000-byte block buffer, which was
  never cleared: the bytes there are left over from earlier, longer blocks (images were packed
  in archive order), then zeros. `encode(data, tail)` takes those bytes; `BlockBuffer` replays
  them.
- The end marker's control bit is the next free one; a control byte opened just for it is 0xFF.
- A block whose LZSS form is not shorter than the block is stored raw (`bmp_blocks`).
"""
from __future__ import annotations

MAX_LEN = 273
MIN_LEN = 3
BLOCK = 1000  # bytes of pixel rows per block (GolBmpFile::readToSurface's buffer is 0x5DC)


class LzssError(Exception):
    pass


def decompress(src: bytes, pos: int = 0, size: int | None = None) -> bytes:
    """`lzss_decompress`: one stream from src[pos:]; checks the length when `size` is given."""
    out = bytearray(src[pos:pos + 1])
    pos += 1
    while True:
        flags = src[pos]
        pos += 1
        for _ in range(8):
            if flags & 0x80:
                b0 = src[pos]
                if b0 == 0 and src[pos + 1] == 0:
                    if size is not None and len(out) != size:
                        raise LzssError(f"LZSS block gives {len(out)} bytes, header says {size}")
                    return bytes(out)
                dist = ((b0 & 0xF0) << 4) + src[pos + 1]
                pos += 2
                n = b0 & 0xF
                if n:
                    n = 0x12 - n
                else:
                    n = 0x12 + src[pos]
                    pos += 1
                if dist == 0 or dist > len(out):
                    raise LzssError(f"LZSS distance {dist} out of range")
                for _ in range(n):
                    out.append(out[-dist])
            else:
                out.append(src[pos])
                pos += 1
            flags = (flags << 1) & 0xFF


def _common(buf: bytes, a: int, b: int, lim: int) -> int:
    """Length of the common prefix of buf[a:] and buf[b:], at most lim."""
    n = 0
    while n < lim and n < 8:
        if buf[a + n] != buf[b + n]:
            return n
        n += 1
    if n == lim or buf[a:a + lim] == buf[b:b + lim]:
        return lim
    lo, hi = n, lim  # buf[a:a+lo] == buf[b:b+lo]; the first hi bytes differ
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if buf[a + lo:a + mid] == buf[b + lo:b + mid]:
            lo = mid
        else:
            hi = mid
    return lo


class _Tree:
    """Red-black tree of positions (CLRS insertion); nodes are indices, -1 is nil."""

    def __init__(self, n: int):
        self.root = -1
        self.left = [-1] * n
        self.right = [-1] * n
        self.parent = [-1] * n
        self.red = [False] * n

    def _rotate_left(self, x: int) -> None:
        L, R, P = self.left, self.right, self.parent
        y = R[x]
        R[x] = L[y]
        if L[y] != -1:
            P[L[y]] = x
        P[y] = P[x]
        if P[x] == -1:
            self.root = y
        elif x == L[P[x]]:
            L[P[x]] = y
        else:
            R[P[x]] = y
        L[y] = x
        P[x] = y

    def _rotate_right(self, x: int) -> None:
        L, R, P = self.left, self.right, self.parent
        y = L[x]
        L[x] = R[y]
        if R[y] != -1:
            P[R[y]] = x
        P[y] = P[x]
        if P[x] == -1:
            self.root = y
        elif x == R[P[x]]:
            R[P[x]] = y
        else:
            L[P[x]] = y
        R[y] = x
        P[x] = y

    def attach(self, z: int, parent: int, as_left: bool) -> None:
        L, R, P, red = self.left, self.right, self.parent, self.red
        P[z] = parent
        red[z] = True
        if parent == -1:
            self.root = z
        elif as_left:
            L[parent] = z
        else:
            R[parent] = z
        while P[z] != -1 and red[P[z]]:
            p = P[z]
            g = P[p]
            if p == L[g]:
                u = R[g]
                if u != -1 and red[u]:
                    red[p] = red[u] = False
                    red[g] = True
                    z = g
                    continue
                if z == R[p]:
                    z = p
                    self._rotate_left(z)
                    p = P[z]
                    g = P[p]
                red[p] = False
                red[g] = True
                self._rotate_right(g)
            else:
                u = L[g]
                if u != -1 and red[u]:
                    red[p] = red[u] = False
                    red[g] = True
                    z = g
                    continue
                if z == L[p]:
                    z = p
                    self._rotate_right(z)
                    p = P[z]
                    g = P[p]
                red[p] = False
                red[g] = True
                self._rotate_left(g)
        red[self.root] = False

    def replace(self, old: int, new: int) -> None:
        L, R, P = self.left, self.right, self.parent
        L[new], R[new], P[new], self.red[new] = L[old], R[old], P[old], self.red[old]
        p = P[new]
        if p == -1:
            self.root = new
        elif L[p] == old:
            L[p] = new
        else:
            R[p] = new
        for c in (L[new], R[new]):
            if c != -1:
                P[c] = new


def tokens(data: bytes, tail: bytes = b"") -> list:
    """The original encoder's items for one block: ('L', byte) or ('M', distance, length).
    `tail`: the bytes the search reads past the block's end (zeros beyond them)."""
    n = len(data)
    buf = bytes(data) + bytes(tail[:MAX_LEN]) + bytes(MAX_LEN + 1 - min(len(tail), MAX_LEN))
    t = _Tree(n)
    L, R = t.left, t.right

    def search_insert(r: int) -> tuple:
        best = pos = 0
        x = t.root
        parent = -1
        as_left = False
        while x != -1:
            i = _common(buf, r, x, MAX_LEN)
            if i > best:
                best, pos = i, x
            if i == MAX_LEN:
                t.replace(x, r)
                return best, pos
            parent = x
            if buf[r + i] < buf[x + i]:
                as_left = True
                x = L[x]
            else:
                as_left = False
                x = R[x]
        t.attach(r, parent, as_left)
        return best, pos

    if not n:
        return []
    out = [("L", data[0])]
    search_insert(0)
    r = 1
    found = search_insert(1) if n > 1 else (0, 0)
    while r < n:
        length, src = found
        length = min(length, n - r)
        if length < MIN_LEN:
            out.append(("L", data[r]))
            length = 1
        else:
            if 18 <= length <= 20:
                length = 17
            out.append(("M", r - src, length))
        for _ in range(length):
            r += 1
            if r < n:
                found = search_insert(r)
    return out


def pack(items: list) -> bytes:
    """The stream bytes of encoder items, with the end marker."""
    out = bytearray()
    if not items:
        raise LzssError("empty block")
    out.append(items[0][1])
    flag_at = -1
    bit = 8
    for it in items[1:] + [("E",)]:
        if bit == 8:
            flag_at = len(out)
            out.append(0xFF if it[0] == "E" else 0)
            bit = 0
        if it[0] == "L":
            out.append(it[1])
        else:
            out[flag_at] |= 0x80 >> bit
            if it[0] == "E":
                out += b"\0\0"
                break
            _, dist, n = it
            if not (1 <= dist <= 0xFFF and MIN_LEN <= n <= MAX_LEN):
                raise LzssError(f"bad match {dist}, {n}")
            if n < 0x12:
                out += bytes((((dist >> 4) & 0xF0) | (0x12 - n), dist & 0xFF))
            else:
                out += bytes(((dist >> 4) & 0xF0, dist & 0xFF, n - 0x12))
        bit += 1
    return bytes(out)


def compress(data: bytes, tail: bytes = b"") -> bytes:
    return pack(tokens(data, tail))


class BlockBuffer:
    """The original tool's block buffer: each block read overwrites its start, so the bytes past
    a short block are those of earlier, longer ones (zeros at first)."""

    def __init__(self):
        self.buf = bytearray(BLOCK)

    def tail(self, n: int) -> bytes:
        return bytes(self.buf[n:])

    def load(self, data: bytes) -> None:
        self.buf[:len(data)] = data
