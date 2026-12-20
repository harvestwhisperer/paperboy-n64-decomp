"""libmus sample banks: the pointer bank (`.PTR`, "N64 PtrTablesV2") and the wave bank (`.WBK`,
"N64 WaveTables"), VADPCM decoding and encoding, and AIFC/WAV readers and writers.

Ported from the wavetable tools of github.com/harvestwhisperer/hm64-decomp. The layout is the one libmus reads: `MusPtrBankInitialize(ptr, wbk)` ->
`__MusIntRemapPtrBank` (lib/libmus/src/player.c, player_api.c). Paperboy loads a pointer bank into RAM and leaves the wave bank in ROM:
`MusAudioDriver::init` (`GENMIDI.PTR`/`GENMIDI.WBK`, src/main/mus_audio_driver.cpp) and
`MusSoundBank::load` (`<name>.ptr`/`.bfx`/`.wbk`, src/main/mus_sound_bank.cpp) pass the
wave bank's ROM address (`RomFile_GetRomAddress`), so a sample's `base` is an offset from the
start of the `.WBK` file.

Pointer bank (`ptr_bank_t`, big-endian, offsets from the bank start):
    +00 char header_name[16]  "N64 PtrTablesV2"
    +10 u32  flags            0 in the file (PTRFLAG_REMAPPED once remapped)
    +14 char wbk_name[12]     empty ("currently unused")
    +20 s32  count
    +24 u32  basenote offset  u8[count]
    +28 u32  detune offset    4 bytes per sample; byte 0 = detune in cents (signed); libmus
                              rewrites it as the float detune / 100 + (s8)(basenote - 48)
    +2C u32  wave_list offset u32[count], each the offset of an ALWaveTable:
             +00 base (offset in the wave bank) +04 len +08 type (0 = AL_ADPCM_WAVE) and flags
             +0C ALADPCMloop offset (0 = none) +10 ALADPCMBook offset
    ALADPCMBook: s32 order; s32 npredictors; s16 book[npredictors][order][8]
    ALADPCMloop: u32 start; u32 end; u32 count; s16 state[16]
Wave bank: "N64 WaveTables " header (16 bytes), then the VADPCM samples (9-byte frames).
"""
from __future__ import annotations

import io
import math
import struct
import wave
from dataclasses import dataclass
from operator import mul
from pathlib import Path

import numpy as np

PTR_MAGIC = b"N64 PtrTablesV2\x00"
WAVE_MAGIC = b"N64 WaveTables \x00"
AL_ADPCM_WAVE = 0


@dataclass
class Codebook:
    order: int
    npredictors: int
    coefs: list[int]  # order * npredictors * 8, [predictor][order][8]


@dataclass
class Loop:
    start: int
    end: int
    count: int  # 0xFFFFFFFF = forever
    state: list[int]


@dataclass
class Sample:
    index: int
    base: int  # offset in the wave bank
    length: int  # bytes of VADPCM
    type: int
    flags: int
    book: Codebook
    loop: Loop | None
    basenote: int
    detune: int
    adpcm: bytes


class BankError(Exception):
    pass


def _u32(b: bytes, o: int) -> int:
    return struct.unpack_from(">I", b, o)[0]


def parse_bank(ptr: bytes, wave_bank: bytes) -> list[Sample]:
    """All samples of a PtrTablesV2 bank whose wave data is `wave_bank` (starting at its magic)."""
    if ptr[:16] != PTR_MAGIC:
        raise BankError(f"bad pointer bank magic {ptr[:16]!r}")
    if wave_bank[:16] != WAVE_MAGIC:
        raise BankError(f"bad wave bank magic {wave_bank[:16]!r}")
    count, bn_off, dt_off, wl_off = struct.unpack_from(">4I", ptr, 0x20)
    out = []
    for i in range(count):
        rec = _u32(ptr, wl_off + 4 * i)
        if rec == 0:
            continue
        base, length = struct.unpack_from(">2I", ptr, rec)
        typ, flags = ptr[rec + 8], ptr[rec + 9]
        loop_off, book_off = struct.unpack_from(">2I", ptr, rec + 12)
        if typ != AL_ADPCM_WAVE:
            raise BankError(f"sample {i}: wave type {typ}, not ADPCM")
        if base + length > len(wave_bank):
            raise BankError(f"sample {i}: 0x{base:X}+0x{length:X} past the wave bank (0x{len(wave_bank):X})")
        order, npred = struct.unpack_from(">ii", ptr, book_off)
        if not (0 < order <= 8 and 0 < npred <= 16):
            raise BankError(f"sample {i}: bad codebook order={order} npredictors={npred}")
        coefs = list(struct.unpack_from(f">{order * npred * 8}h", ptr, book_off + 8))
        loop = None
        if loop_off:
            ls, le, lc = struct.unpack_from(">3I", ptr, loop_off)
            loop = Loop(ls, le, lc, list(struct.unpack_from(">16h", ptr, loop_off + 12)))
        out.append(Sample(i, base, length, typ, flags, Codebook(order, npred, coefs), loop,
                          ptr[bn_off + i], ptr[dt_off + 4 * i], wave_bank[base:base + length]))
    return out


def _matrices(book: Codebook) -> list[list[list[int]]]:
    """Per predictor, 8 rows over [last `order` samples..., 8 scaled residuals]; output i =
    clip(row_i . inputs >> 11). Row i: book[p][k][i] for the state, 2048 for residual i and
    book[p][order-1][i-1-j] for each earlier residual j (the SDK decoder's arithmetic)."""
    o = book.order
    mats = []
    for p in range(book.npredictors):
        rows_k = [book.coefs[(p * o + k) * 8:(p * o + k) * 8 + 8] for k in range(o)]
        last = rows_k[o - 1]
        mat = []
        for i in range(8):
            row = [rows_k[k][i] for k in range(o)]
            row += [2048 if j == i else (last[i - 1 - j] if j < i else 0) for j in range(8)]
            mat.append(row)
        mats.append(mat)
    return mats


_NIB = [n - 16 if n >= 8 else n for n in range(16)]


def decode(adpcm: bytes, book: Codebook) -> list[int]:
    """VADPCM -> signed 16-bit PCM, 16 samples per 9-byte frame (a partial last frame is ignored)."""
    mats = _matrices(book)
    o = book.order
    state = [0] * 8
    out: list[int] = []
    nib = _NIB
    for f in range(0, len(adpcm) - 8, 9):
        hdr = adpcm[f]
        scale = 1 << (hdr >> 4)
        p = hdr & 0xF
        if p >= book.npredictors:
            raise BankError(f"frame {f // 9}: predictor {p} >= {book.npredictors}")
        mat = mats[p]
        for v in (f + 1, f + 5):
            res = []
            for b in adpcm[v:v + 4]:
                res.append(nib[b >> 4] * scale)
                res.append(nib[b & 0xF] * scale)
            vec = state[8 - o:] + res
            samples = []
            for row in mat:
                s = sum(map(mul, row, vec)) >> 11
                samples.append(32767 if s > 32767 else -32768 if s < -32768 else s)
            out.extend(samples)
            state = samples
    return out


def write_wav(path: Path, *args) -> None:
    path.write_bytes(wav_bytes(*args))


def wav_bytes(pcm: list[int], rate: int, loop: Loop | None = None, root: int = 60, cents: int = 0) -> bytes:
    """Mono 16-bit WAV with a `smpl` chunk: the root key (MIDI unity note and pitch fraction,
    which is upwards only: a negative fine tune is the key below plus a fraction) and the loop,
    if any (end inclusive, play count 0 = forever)."""
    buf = io.BytesIO()
    with wave.open(buf, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(struct.pack(f"<{len(pcm)}h", *pcm))
    if cents < 0:
        root, cents = root - 1, cents + 100
    looped = loop is not None and loop.end > loop.start
    body = struct.pack("<9I", 0, 0, round(1e9 / rate), max(0, min(127, root)),
                       round(cents / 100 * 2**32) & 0xFFFFFFFF, 0, 0, 1 if looped else 0, 0)
    if looped:
        plays = 0 if loop.count == 0xFFFFFFFF else loop.count
        body += struct.pack("<6I", 0, 0, loop.start, loop.end - 1, 0, plays)
    data = bytearray(buf.getvalue())
    data += b"smpl" + struct.pack("<I", len(body)) + body
    struct.pack_into("<I", data, 4, len(data) - 8)
    return bytes(data)


# --- AIFC (Nintendo VADPCM: COMM "VAPC", APPL "stoc" VADPCMCODES / VADPCMLOOPS, SSND) ---------

def _ext80(value: float) -> bytes:
    if value == 0:
        return bytes(10)
    m, e = math.frexp(value)
    return struct.pack(">HQ", e + 0x3FFE, int(m * (1 << 64)))


def _pstr(s: str) -> bytes:
    out = bytes([len(s)]) + s.encode("ascii")
    return out + b"\0" if len(out) % 2 else out


def _chunk(tag: bytes, payload: bytes) -> bytes:
    return tag + struct.pack(">I", len(payload)) + payload + (b"\0" if len(payload) % 2 else b"")


def write_aifc(path: Path, s: Sample, rate: int) -> None:
    path.write_bytes(aifc_bytes(s, rate))


def aifc_bytes(s: Sample, rate: int) -> bytes:
    """The sample's VADPCM bytes unchanged, with its codebook and loop, as an SDK-style AIFC."""
    frames = len(s.adpcm) // 9
    comm = struct.pack(">hIh", 1, frames * 16, 16) + _ext80(float(rate)) + b"VAPC" + _pstr("VADPCM ~4-1")
    codes = struct.pack(">hhh", 1, s.book.order, s.book.npredictors)
    codes += struct.pack(f">{len(s.book.coefs)}h", *s.book.coefs)
    chunks = [_chunk(b"COMM", comm), _chunk(b"APPL", b"stoc" + _pstr("VADPCMCODES") + codes)]
    if s.loop is not None:
        lp = struct.pack(">hh3I16h", 1, 1, s.loop.start, s.loop.end, s.loop.count, *s.loop.state)
        chunks.append(_chunk(b"APPL", b"stoc" + _pstr("VADPCMLOOPS") + lp))
    chunks.append(_chunk(b"SSND", struct.pack(">II", 0, 0) + s.adpcm))
    return _chunk(b"FORM", b"AIFC" + b"".join(chunks))


# --- reading the converted forms back -----------------------------------------------------------

def read_aifc(data: bytes) -> tuple[Codebook, Loop | None, bytes]:
    """The codebook, loop and VADPCM bytes of an AIFC as write_aifc (or the SDK's vadpcm_enc) makes it."""
    if data[:4] != b"FORM" or data[8:12] != b"AIFC":
        raise BankError("not an AIFC file")
    book = loop = adpcm = None
    pos = 12
    while pos + 8 <= len(data):
        tag, n = data[pos:pos + 4], _u32(data, pos + 4)
        body = data[pos + 8:pos + 8 + n]
        pos += 8 + n + (n & 1)
        if tag == b"COMM":
            if struct.unpack_from(">h", body)[0] != 1 or body[18:22] != b"VAPC":
                raise BankError("not mono VADPCM (compression type VAPC)")
        elif tag == b"SSND":
            adpcm = body[8:]
        elif tag == b"APPL" and body[:4] == b"stoc":
            name = body[5:5 + body[4]]
            rest = body[5 + body[4] + (body[4] + 1) % 2:]
            if name == b"VADPCMCODES":
                _, order, npred = struct.unpack_from(">hhh", rest)
                book = Codebook(order, npred, list(struct.unpack_from(f">{order * npred * 8}h", rest, 6)))
            elif name == b"VADPCMLOOPS":
                _, count, start, end, plays = struct.unpack_from(">hh3I", rest)
                if count:
                    loop = Loop(start, end, plays, list(struct.unpack_from(">16h", rest, 16)))
    if book is None or adpcm is None:
        raise BankError("no codebook or no sound data")
    return book, loop, adpcm


def read_wav(data: bytes) -> tuple[list[int], int, tuple[int, int, int] | None]:
    """(samples, rate, loop (start, end, count) or None) of a mono 16-bit WAV."""
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        raise BankError("not a WAV file")
    pcm = fmt = loop = None
    pos = 12
    while pos + 8 <= len(data):
        tag, n = data[pos:pos + 4], struct.unpack_from("<I", data, pos + 4)[0]
        body = data[pos + 8:pos + 8 + n]
        pos += 8 + n + (n & 1)
        if tag == b"fmt ":
            fmt = struct.unpack_from("<HHIIHH", body)
        elif tag == b"data":
            pcm = body
        elif tag == b"smpl" and len(body) >= 60 and struct.unpack_from("<I", body, 28)[0]:
            _, kind, start, end, _, plays = struct.unpack_from("<6I", body, 36)
            if kind:
                raise BankError("only a forward loop can be played")
            loop = (start, end + 1, plays or 0xFFFFFFFF)
    if fmt is None or pcm is None:
        raise BankError("no format or no data")
    if fmt[0] not in (1, 0xFFFE) or fmt[1] != 1 or fmt[5] != 16:
        raise BankError(f"{fmt[1]} channels, {fmt[5]} bits: a mono 16-bit PCM WAV is needed")
    return list(struct.unpack(f"<{len(pcm) // 2}h", pcm[:len(pcm) // 2 * 2])), fmt[2], loop


# --- encoding ------------------------------------------------------------------------------------

def encode_many(jobs: list[tuple[list[int], Codebook]]) -> list[bytes]:
    """VADPCM of each (samples, codebook); the books must have one order and size. Per frame every
    predictor and scale is tried as the decoder would play it, and the least squared error kept, so
    samples that came out of `decode` with the same book encode without loss (clipping aside). The
    jobs run side by side."""
    if not jobs:
        return []
    order, npred = jobs[0][1].order, jobs[0][1].npredictors
    if any((b.order, b.npredictors) != (order, npred) for _, b in jobs):
        raise BankError("codebooks of different sizes")
    rank = sorted(range(len(jobs)), key=lambda k: -len(jobs[k][0]))  # the active ones stay in front
    frames = [(len(jobs[k][0]) + 15) // 16 for k in rank]
    books = np.array([jobs[k][1].coefs for k in rank], np.int64).reshape(len(jobs), npred, order, 8)
    target = np.zeros((len(jobs), max(frames, default=0) * 16), np.int64)
    for row, k in enumerate(rank):
        target[row, :len(jobs[k][0])] = jobs[k][0]
    scales = (1 << np.arange(13)).astype(np.int64)
    state = np.zeros((len(jobs), order), np.int64)
    out = [bytearray() for _ in jobs]
    for f in range(target.shape[1] // 16):
        n = sum(x > f for x in frames)
        shape = (n, npred, len(scales))
        err = np.zeros(shape)
        nib = np.zeros(shape + (16,), np.int64)
        past = np.broadcast_to(state[:n, None, None, :], shape + (order,))
        for half in (0, 8):
            got = np.zeros(shape + (8,), np.int64)
            # what the state gives to each of the 8 samples, then each residual to the later ones
            acc = np.einsum("npsk,npki->npsi", past, books[:n])
            for i in range(8):
                want = target[:n, f * 16 + half + i, None, None]
                pred = acc[..., i] >> 11
                q = np.clip(np.rint((want - pred) / scales), -8, 7).astype(np.int64)
                res = q * scales
                got[..., i] = np.clip(pred + res, -32768, 32767)
                nib[..., half + i] = q
                err += (got[..., i] - want) ** 2.0
                if i < 7:
                    acc[..., i + 1:] += res[..., None] * books[:n, :, None, order - 1, :7 - i]
            past = got[..., 8 - order:]
        best = err.reshape(n, -1).argmin(1)
        p, e = np.unravel_index(best, shape[1:])
        rows = np.arange(n)
        state[:n] = past[rows, p, e]
        q = nib[rows, p, e] & 0xF
        packed = q[:, 0::2] << 4 | q[:, 1::2]
        for r in range(n):
            out[r].append(int(e[r]) << 4 | int(p[r]))
            out[r] += packed[r].astype(np.uint8).tobytes()
    back = [b""] * len(jobs)
    for row, k in enumerate(rank):
        back[k] = bytes(out[row])
    return back


def design(pcm: list[int], npred: int = 4) -> Codebook:
    """A codebook of `npred` second-order predictors for the samples: Lloyd's algorithm over the
    16-sample frames, each frame with the predictor that leaves the least residual, each
    predictor the least-squares one of its frames (a frame weighs the same loud or quiet)."""
    x = np.array(list(pcm) + [0] * (-len(pcm) % 16), np.float64)
    x1, x2 = np.concatenate([[0], x[:-1]]), np.concatenate([[0, 0], x[:-2]])
    c = np.stack([(a * b).reshape(-1, 16).sum(1) for a, b in
                  ((x, x), (x, x1), (x, x2), (x1, x1), (x1, x2), (x2, x2))])
    c = c[:, c[0] > 16 * 4.0 ** 2]  # silence says nothing
    if not c.shape[1]:
        return Codebook(2, npred, [0] * (16 * npred))
    c = c / c[0]

    def solve(m):
        s = m.sum(1)
        det = s[3] * s[5] - s[4] ** 2
        if det <= 1e-9 * s[3] * s[5] or not det:
            return np.array([s[1] / s[3] if s[3] else 0.0, 0.0])
        return np.array([s[1] * s[5] - s[2] * s[4], s[2] * s[3] - s[1] * s[4]]) / det

    def residual(a):
        return (c[0] - 2 * (a[0] * c[1] + a[1] * c[2]) + a[0] ** 2 * c[3] + 2 * a[0] * a[1] * c[4]
                + a[1] ** 2 * c[5])

    order = np.argsort(c[1])  # start from the frames' brightness
    preds = [solve(c[:, part]) if len(part) else np.zeros(2) for part in np.array_split(order, npred)]
    for _ in range(24):
        which = np.stack([residual(a) for a in preds]).argmin(0)
        preds = [solve(c[:, which == k]) if (which == k).any() else preds[k] for k in range(npred)]
    coefs = []
    for a1, a2 in preds:
        # keep the filter stable (its reflection coefficients inside the unit circle)
        a2 = min(0.98, max(-0.98, a2))
        a1 = min(0.98 * (1 - a2), max(-0.98 * (1 - a2), a1))
        for y2, y1 in ((1.0, 0.0), (0.0, 1.0)):  # the response to each of the two last samples
            for _ in range(8):
                y2, y1 = y1, a1 * y1 + a2 * y2
                coefs.append(max(-32768, min(32767, round(y1 * 2048))))
    return Codebook(2, npred, coefs)


def encode_wav(data: bytes, rate: int, book: Codebook | None) -> tuple[Codebook, Loop | None, bytes, float]:
    """(codebook, loop, VADPCM, signal-to-noise ratio in dB) of a WAV: with the sample's present
    codebook or one designed for it, whichever is closer. The WAV must be at `rate`, the rate
    the game plays the sample at (libmus has no rate of its own)."""
    pcm, got, lp = read_wav(data)
    if got != rate:
        raise BankError(f"{got} Hz: the game plays this sample at {rate} Hz; resample the WAV")
    if not pcm:
        raise BankError("no samples")
    if lp and not lp[0] < lp[1] <= len(pcm):
        raise BankError(f"loop {lp[0]}..{lp[1]} outside {len(pcm)} samples")
    books = [design(pcm)] + ([book] if book and (book.order, book.npredictors) == (2, 4) else [])
    want = np.array(pcm, np.float64)
    best = None
    for b, adpcm in zip(books, encode_many([(pcm, b) for b in books])):
        back = decode(adpcm, b)
        noise = float(((np.array(back[:len(pcm)]) - want) ** 2).sum())
        if best is None or noise <= best[0]:
            best = (noise, b, adpcm, back)
    noise, b, adpcm, back = best
    loop = None
    if lp:
        at = lp[0] & ~15  # the decoder state at the loop: the decoded frame that holds its start
        loop = Loop(*lp, back[at:at + 16])
    power = float((want ** 2).sum())
    return b, loop, adpcm, 10 * math.log10(power / noise) if noise and power else math.inf


# --- writing a bank ------------------------------------------------------------------------------

def build_bank(samples: list[Sample]) -> tuple[bytes, bytes]:
    """(pointer bank, wave bank) as the original tool laid them out. Pointer bank: the header, then
    per sample its wave table, codebook and loop (the table and the next sample on 8 bytes),
    then the list of wave tables, the base notes and the detunes (4 bytes each, the first used).
    Wave bank: the header, each sample on 16 bytes, an even size."""
    def align(b: bytearray, n: int):
        b.extend(bytes(-len(b) % n))

    ptr = bytearray(PTR_MAGIC + bytes(0x20))
    wbk = bytearray(WAVE_MAGIC)
    tables = []
    for s in samples:
        align(wbk, 16)
        align(ptr, 8)
        tables.append(len(ptr))
        size = 8 + 2 * len(s.book.coefs)
        book_off = (len(ptr) + 0x14 + 7) & ~7
        ptr += struct.pack(">2I2B2x2I", len(wbk), len(s.adpcm), s.type, s.flags,
                           book_off + size if s.loop else 0, book_off)
        align(ptr, 8)
        ptr += struct.pack(f">2i{len(s.book.coefs)}h", s.book.order, s.book.npredictors, *s.book.coefs)
        if s.loop:
            ptr += struct.pack(">3I16h", s.loop.start, s.loop.end, s.loop.count, *s.loop.state)
        wbk += s.adpcm
    align(wbk, 2)
    lists = len(ptr)
    ptr += struct.pack(f">{len(tables)}I", *tables)
    notes = len(ptr)
    ptr += bytes(s.basenote for s in samples)
    align(ptr, 4)
    detunes = len(ptr)
    for s in samples:
        ptr += bytes([s.detune & 0xFF, 0, 0, 0])
    struct.pack_into(">4I", ptr, 0x20, len(samples), notes, detunes, lists)
    return bytes(ptr), bytes(wbk)
