"""libmus songs taken apart and put together: the exact form of a `.BIN` (and its text), and a
song built from a Standard MIDI File.

`read_song(bytes)` -> {"waves": [GENMIDI sample], "envelopes": [[7 bytes]], "master": [items],
"channels": [{"volume": [value per tick] or None, "bend": the same, "items": [items]}]};
`write_song` gives the bytes back (all 57 songs). The layout is the original converter's: header,
the three channel lists, the wave table (even), envelopes, volume streams, bend streams, master,
channels. An item is ("note", note, velocity or None, default, length or None) or (command,
argument ...); a note of 96 is a rest; `default`: the velocity stays for the notes after it
(bit 7); a velocity or length is None where the stream has none (velocity off, Flength).

`from_midi(bytes, song)` builds the same structure from a MIDI file, taking the envelopes and the
wave table from `song`, the one it replaces. What the MIDI holds, in songs.py's files and in
anyone's (the controllers: _libmus.CC):
- one libmus channel per track and MIDI channel with notes, and more where its notes overlap;
- note on/off, velocity, program and bank (GENMIDI sample), volume (CC 7, times CC 11), pan (10),
  reverb (91), pitch bend (with its range, RPN 0), fine tuning (RPN 1: Fdistort), portamento (5)
  and the game's envelope, vibrato and pan sweep (20..26);
- tempo: whole beats per minute, as Ftempo takes them;
- the markers loopStart and loopEnd: every channel loops over that span. Without them the song
  plays once.
Times are rounded to the player's ticks (48 per beat).
"""
from __future__ import annotations

import re
import struct

import _libmus as L

HEADER = 0x38
VERSION = 0x215
NO_STREAM = None
MAX_CHANNELS = 16       # with the master track; the player has 20 (MusAudioDriver::init), effects use others
TAIL = 48               # ticks a song that does not loop rings on after its last note
SHORT_REST = 1          # the Fendit every original song uses: release a tick before the note's end


# ---------------------------------------------------------------- the file
def _v(n: int) -> bytes:
    """A number of one byte, or two with bit 7 of the first set."""
    if not 0 <= n <= 0x7FFF:
        raise L.SongError(f"number {n}: 0..32767")
    return bytes([n]) if n < 0x80 else bytes([0x80 | n >> 8, n & 0xFF])


def _read_stream(d: bytes, start: int, end: int) -> list:
    """A volume or bend stream's values, one per tick."""
    out, p = [], start
    while p < end:
        v = d[p]
        p += 1
        n = 1
        if v >= 0x80:
            n = d[p]
            p += 1
            if n >= 0x80:
                n = (n & 0x7F) << 8 | d[p]
                p += 1
            n += 2
        out += [v & 0x7F] * n
    return out


def _write_stream(values: list) -> bytes:
    out = bytearray()
    i = 0
    while i < len(values):
        n = 1
        while i + n < len(values) and values[i + n] == values[i] and n < 0x7FFF + 2:
            n += 1
        if n < 3:
            out += bytes([values[i]]) * n
        else:
            out.append(0x80 | values[i])
            out += _v(n - 2)
        i += n
    return bytes(out)


def _read_items(d: bytes, start: int, end: int) -> list:
    out, p = [], start
    vel_on, fixed, ignore = True, 0, False
    while p < end:
        c = d[p]
        p += 1
        if c >= 0x80:
            if c not in L.ARGS:
                raise L.SongError(f"command 0x{c:02X} at 0x{p - 1:X}")
            n = L.ARGS[c]
            args = []
            if n in ("v", "m"):
                if n == "m":
                    args.append(d[p])
                    p += 1
                v = d[p]
                p += 1
                if v >= 0x80:
                    v = (v & 0x7F) << 8 | d[p]
                    p += 1
                args.append(v)
            else:
                args = list(d[p:p + n])
                p += n
            name = L.COMMANDS[c]
            out.append((name, *args))
            vel_on = {"Fvelon": True, "Fveloff": False, "Fvelocity": False}.get(name, vel_on)
            fixed = args[0] if name == "Flength" else 0 if name == "Flength0" else fixed
            ignore = ignore or name == "Fignore"
            continue
        vel, default, length = None, False, None
        if vel_on:
            vel = d[p]
            p += 1
            if vel >= 0x80:
                vel, default, vel_on = vel & 0x7F, True, False
        if not fixed or ignore:
            ignore = False
            length = d[p]
            p += 1
            if length >= 0x80:
                length = (length & 0x7F) << 8 | d[p]
                p += 1
        out.append(("note", c, vel, default, length))
    if p != end:
        raise L.SongError(f"channel at 0x{start:X} runs into the next")
    return out


_CODES = {n: c for c, n in L.COMMANDS.items()}


def _write_items(items: list) -> bytes:
    out = bytearray()
    for it in items:
        if it[0] == "note":
            _, note, vel, default, length = it
            if not 0 <= note <= L.REST:
                raise L.SongError(f"note {note}: 0..95, 96 a rest")
            out.append(note)
            if vel is not None:
                if not 0 <= vel <= 127:
                    raise L.SongError(f"velocity {vel}: 0..127")
                out.append(vel | (0x80 if default else 0))
            if length is not None:
                out += _v(length)
            continue
        code = _CODES[it[0]]
        n = L.ARGS[code]
        args = it[1:]
        if len(args) != {"v": 1, "m": 2}.get(n, n):
            raise L.SongError(f"{it[0]} with {len(args)} arguments")
        out.append(code)
        if n == "v":
            out += _v(args[0])
        elif n == "m":
            out += bytes([args[0]]) + _v(args[1])
        else:
            out += bytes(args)
    return bytes(out)


def read_song(d: bytes) -> dict:
    s = L.song_header(d)
    if s.version != VERSION or any(d[0x28:HEADER]):
        raise L.SongError(f"version {s.version:#x}, or flags set")
    starts = [("volume", k, o) for k, o in enumerate(s.volume) if o]
    starts += [("bend", k, o) for k, o in enumerate(s.pbend) if o]
    starts += [("master", 0, s.master)] + [("items", k, o) for k, o in enumerate(s.data)]
    offsets = [o for _, _, o in starts] + [len(d)]
    if offsets != sorted(set(offsets)):
        raise L.SongError("the streams are not in the converter's order")
    env = d[s.env_table:offsets[0]]
    if len(env) % 7:
        raise L.SongError(f"envelope table of {len(env)} bytes")
    out = {"waves": s.waves, "envelopes": [list(env[i:i + 7]) for i in range(0, len(env), 7)], "master": [],
           "channels": [{"volume": None, "bend": None, "items": []} for _ in range(s.channels)]}
    for (kind, k, at), end in zip(starts, offsets[1:]):
        if kind == "master":
            out["master"] = _read_items(d, at, end)
        else:
            out["channels"][k][kind] = (_read_items if kind == "items" else _read_stream)(d, at, end)
    return out


def write_song(song: dict) -> bytes:
    chans, waves = song["channels"], song["waves"]
    n = len(chans)
    if not 0 < n <= 32:
        raise L.SongError(f"{n} channels")
    at = HEADER + 12 * n
    table = struct.pack(f">{len(waves)}H", *waves)
    table += b"\0" * (-len(table) % 4)
    env_at = at + len(table)
    body = bytearray(table)
    for e in song["envelopes"]:
        body += bytes(e)
    lists = {"volume": [0] * n, "bend": [0] * n, "items": [0] * n}
    for kind in ("volume", "bend"):
        for k, c in enumerate(chans):
            if c[kind] is not None:
                lists[kind][k] = at + len(body)
                body += _write_stream(c[kind])
    master = at + len(body)
    body += _write_items(song["master"])
    for k, c in enumerate(chans):
        lists["items"][k] = at + len(body)
        body += _write_items(c["items"])
    head = struct.pack(">10I", VERSION, n, len(waves), HEADER, HEADER + 4 * n, HEADER + 8 * n, env_at, env_at,
                       at, master) + bytes(16)
    return head + b"".join(struct.pack(f">{n}I", *lists[k]) for k in ("items", "volume", "bend")) + bytes(body)


# ---------------------------------------------------------------- the text
def to_text(song: dict, title: str) -> str:
    """The song as text, one item a line (docs/assets.md, "Songs")."""
    out = [f"Song {title}", "Waves  # song wave: GENMIDI sample"]
    out += [f"  {k}: {w if w != 0xFFFF else '-'}" for k, w in enumerate(song["waves"])]
    out.append("Envelopes  # speed, start, attack, peak, decay, sustain, release")
    out += [f"  {k}: {' '.join(map(str, e))}" for k, e in enumerate(song["envelopes"])]

    def items(its):
        t, fixed, depth = 0, 0, 0
        for it in its:
            if it[0] == "note":
                _, note, vel, default, length = it
                text = "rest" if note == L.REST else f"note {note}"
                if vel is not None:
                    text += f" vel {vel}{'!' if default else ''}"
                if length is not None:
                    text += f" len {length}"
                out.append(f"  {'  ' * depth}{text}" + (f"  # {t}" if note != L.REST else ""))
                t += fixed if length is None else length
                continue
            depth -= it[0] == "Fnext"
            out.append("  " + "  " * max(0, depth) + " ".join(map(str, it)))
            depth += it[0] == "Ffor"
            fixed = it[1] if it[0] == "Flength" else 0 if it[0] == "Flength0" else fixed

    out.append("Master")
    items(song["master"])
    for k, c in enumerate(song["channels"]):
        out.append(f"Channel {k}")
        for kind in ("volume", "bend"):
            if c[kind] is not None:
                words, v, i = [], c[kind], 0
                while i < len(v):
                    n = 1
                    while i + n < len(v) and v[i + n] == v[i]:
                        n += 1
                    words.append(f"{v[i]}x{n}" if n > 1 else str(v[i]))
                    i += n
                for i in range(0, len(words), 16):
                    out.append(f"  {kind} " + " ".join(words[i:i + 16]))
        items(c["items"])
    return "\n".join(out) + "\n"


def from_text(text: str) -> dict:
    song: dict = {"waves": [], "envelopes": [], "master": [], "channels": []}
    where = None
    for no, line in enumerate(text.splitlines(), 1):
        w = line.split("#")[0].split()
        if not w:
            continue
        try:
            if not line[0].isspace():
                where = w[0]
                if where == "Channel":
                    if int(w[1]) != len(song["channels"]):
                        raise ValueError(f"channel {w[1]} out of order")
                    song["channels"].append({"volume": None, "bend": None, "items": []})
                elif where not in ("Song", "Waves", "Envelopes", "Master"):
                    raise ValueError(f"section {where!r}")
                continue
            if where in ("Waves", "Envelopes"):
                rows = song[where.lower()]
                if w[0] != f"{len(rows)}:":
                    raise ValueError(f"entry {w[0]} out of order")
                if where == "Waves":
                    rows.append(0xFFFF if w[1] == "-" else int(w[1]))
                else:
                    e = [int(x) for x in w[1:]]
                    if len(e) != 7 or not all(0 <= x <= 255 for x in e):
                        raise ValueError("an envelope has 7 numbers, 0..255")
                    rows.append(e)
                continue
            if where not in ("Master", "Channel"):
                raise ValueError("a line outside a section")
            ch = song["channels"][-1] if where == "Channel" else None
            if ch is not None and w[0] in ("volume", "bend"):
                values = ch[w[0]] = ch[w[0]] or []
                for x in w[1:]:
                    v, _, n = x.partition("x")
                    if not 0 <= int(v) <= 127:
                        raise ValueError(f"{w[0]} {v}: 0..127")
                    values += [int(v)] * int(n or 1)
                continue
            (song["master"] if ch is None else ch["items"]).append(_item(w))
        except (ValueError, IndexError, KeyError) as ex:
            raise L.SongError(f"line {no}: {ex}") from None
    return song


def _item(w: list) -> tuple:
    if w[0] not in ("note", "rest"):
        if w[0] not in _CODES:
            raise ValueError(f"unknown command {w[0]!r}")
        return (w[0], *map(int, w[1:]))
    note = L.REST
    if w[0] == "note":
        note, w = int(w[1]), w[1:]
    rest = dict(zip(w[1::2], w[2::2], strict=True))
    vel, length = rest.pop("vel", None), rest.pop("len", None)
    if rest:
        raise ValueError(f"unknown {', '.join(rest)}")
    return ("note", note, None if vel is None else int(vel.rstrip("!")), bool(vel) and vel.endswith("!"),
            None if length is None else int(length))


# ---------------------------------------------------------------- MIDI in
def parse_midi(d: bytes) -> tuple:
    """(tracks: [[(tick, status, data bytes)]] with ticks in the player's 48 a beat, the tick of
    the last end of track). Meta events have the status 0xFF and their type first."""
    if d[:4] != b"MThd":
        raise L.SongError("not a MIDI file")
    size, _, _, ppq = struct.unpack_from(">IHHH", d, 4)
    if ppq & 0x8000 or not ppq:
        raise L.SongError("SMPTE times: export the file with ticks per beat")
    p = 8 + size
    tracks, end = [], 0
    while p + 8 <= len(d):
        kind, n = d[p:p + 4], struct.unpack_from(">I", d, p + 4)[0]
        t = d[p + 8:p + 8 + n]
        p += 8 + n
        if kind != b"MTrk":
            continue
        events, q, now, status = [], 0, 0, 0

        def number():
            nonlocal q
            v = 0
            while True:
                v = v << 7 | t[q] & 0x7F
                q += 1
                if not t[q - 1] & 0x80:
                    return v

        while q < len(t):
            now += number()
            if t[q] >= 0x80:
                status = t[q]
                q += 1
            at = (2 * now * L.PPQ + ppq) // (2 * ppq)
            if status == 0xFF:
                kind = t[q]
                q += 1
                n = number()
                if kind == 0x2F:
                    end = max(end, at)
                    break
                events.append((at, status, bytes([kind]) + t[q:q + n]))
                q += n
            elif status in (0xF0, 0xF7):
                q += number()
            elif status >= 0x80:
                n = 1 if status & 0xE0 == 0xC0 else 2
                events.append((at, status, t[q:q + n]))
                q += n
            else:
                raise L.SongError("data without a status byte")
        tracks.append(events)
    return tracks, end


class _Controls:
    """A MIDI channel's controllers: `apply` each event in order; `settings()` for a note."""

    def __init__(self):
        self.cc = {7: 127, 11: 127}
        self.program = self.rpn = None
        self.values = {0: [2, 0], 1: [64, 0]}
        self.bend = 8192

    def apply(self, status: int, data: bytes) -> None:
        kind = status & 0xF0
        if kind == 0xC0:
            self.program = self.cc.get(0, 0) << 7 | data[0]
        elif kind == 0xE0:
            self.bend = data[0] | data[1] << 7
        elif kind == 0xB0:
            c, v = data
            self.cc[c] = v
            if c in (100, 101):
                r = self.cc.get(101, 127) << 7 | self.cc.get(100, 127)
                self.rpn = r if r in self.values else None
            elif c in (98, 99):
                self.rpn = None
            elif c in (6, 38) and self.rpn is not None:
                self.values[self.rpn][c == 38] = v

    def volume(self) -> int:
        return (2 * self.cc[7] * self.cc[11] + 127) // 254

    def settings(self) -> dict:
        cc, C = self.cc, L.CC
        speed = cc.get(C["vibrato speed"], 0)
        tune = (self.values[1][0] << 7 | self.values[1][1]) - 8192
        return {"sample": self.program, "envelope": cc.get(C["envelope"]), "pan": cc.get(10),
                "reverb": cc.get(91, 0), "port": cc.get(C["portamento"], 0),
                "vibrato": (cc.get(C["vibrato down"], 0) > 0, cc.get(C["vibrato delay"], 0), speed,
                            cc.get(C["vibrato depth"], 0)) if speed else None,
                "sweep": cc.get(C["sweep"], 0) << 1 | cc.get(C["sweep low"], 0) & 1,
                "tune": max(-128, min(127, round(tune * 100 / 8192))), "range": min(self.values[0][0], 255)}


def _loop(markers: list, end: int) -> tuple | None:
    at = {}
    for t, text in markers:
        at.setdefault(re.sub(r"[^a-z]", "", text.lower()), t)
    if "loopstart" not in at:
        return None
    stop = at.get("loopend", end)
    if stop <= at["loopstart"]:
        raise L.SongError("loopEnd is not after loopStart")
    return at["loopstart"], stop


def _lanes(notes: list) -> list:
    """Notes on channels of their own: the first that is free."""
    lanes: list = []
    for n in notes:
        lane = next((x for x in lanes if x[-1][1] <= n[0]), None)
        if lane is None:
            lanes.append([n])
        else:
            lane.append(n)
    return lanes


def from_midi(d: bytes, old: dict, notes_out: list | None = None) -> dict:
    """The song a MIDI file holds (module docstring), to replace `old`."""
    say = notes_out if notes_out is not None else []
    tracks, end = parse_midi(d)
    markers, tempos, stream = [], [], {}
    for k, events in enumerate(tracks):
        for at, status, data in events:
            if status == 0xFF:
                if data[0] in (6, 7, 1) and data[1:]:
                    markers.append((at, data[1:].decode("latin-1")))
                elif data[0] == 0x51:
                    us = int.from_bytes(data[1:4], "big")
                    bpm = max(1, min(255, round(60_000_000 / us)))
                    if abs(60_000_000 / us / bpm - 1) > 0.002:
                        say.append(f"tempo {60_000_000 / us:.2f} rounded to {bpm} beats per minute")
                    tempos.append((at, bpm))
            else:
                stream.setdefault(status & 15, []).append((at, k, status, data))
    parts = []       # (track, MIDI channel, [(start, end, key, velocity, settings)])
    curves = {}      # MIDI channel -> its volume and bend changes
    ignored = set()
    for ch, events in stream.items():
        # at one tick: note offs, then controllers, then note ons
        def rank(e):
            on = e[2] & 0xF0 == 0x90 and e[3][1]
            return e[0], 2 if on else 0 if e[2] & 0xE0 == 0x80 else 1
        events.sort(key=rank)
        c = _Controls()
        sounding: dict = {}
        by_track: dict = {}
        curves[ch] = ([(0, 127)], [(0, 64)])
        for at, k, status, data in events:
            kind = status & 0xF0
            if kind in (0x80, 0x90):
                if kind == 0x90 and data[1]:
                    s = c.settings()
                    if s["sample"] is None:
                        raise L.SongError(f"track {k}: a note before any program change (the GENMIDI sample)")
                    n = [at, None, data[0], data[1], s]
                    by_track.setdefault(k, []).append(n)
                    sounding.setdefault((k, data[0]), []).append(n)
                elif sounding.get((k, data[0])):
                    sounding[k, data[0]].pop(0)[1] = at
                continue
            c.apply(status, data)
            curves[ch][0].append((at, c.volume()))
            curves[ch][1].append((at, max(0, min(127, 64 + round((c.bend - 8192) / 128)))))
            if kind in (0xA0, 0xD0):
                ignored.add("aftertouch")
            elif kind == 0xB0 and data[0] == 64 and data[1] >= 64:
                ignored.add("the sustain pedal")
        for k, ns in by_track.items():
            for n in ns:
                n[1] = max(n[0] + 1, end if n[1] is None else n[1])
            parts.append((k, ch, ns))
    if not parts:
        raise L.SongError("no notes")
    say += [f"{x} is ignored" for x in sorted(ignored)]
    loop = _loop(markers, end)
    last = max(n[1] for _, _, ns in parts for n in ns)
    stop = loop[1] if loop else max(end, last + TAIL if end < last + SHORT_REST else end)
    if loop and (late := sum(n[0] >= stop for _, _, ns in parts for n in ns)):
        say.append(f"{late} notes after loopEnd left out")

    b = _Builder(old, say)
    high = sum(n[2] - L.NOTE_SHIFT + L.shift(b.samples[n[4]["sample"]]) > 12 for _, _, ns in parts for n in ns
               if n[4]["sample"] in b.samples)
    if high:
        say.append(f"{high} notes above their samples' highest pitch (an octave over the root key): silent in the game")
    channels = []
    for k, ch, ns in sorted(parts, key=lambda p: (p[0], p[1])):
        ns = [n for n in ns if n[0] < stop]
        for lane in _lanes(sorted(ns, key=lambda n: (n[0], -n[2]))) if ns else []:
            channels.append(b.channel(lane, curves[ch], loop, stop))
    if len(channels) >= MAX_CHANNELS:
        raise L.SongError(f"{len(channels)} notes at once: the player has {MAX_CHANNELS - 1} channels for a song")
    return {"waves": b.waves, "envelopes": old["envelopes"], "master": _master(tempos, loop, stop),
            "channels": channels}


def _master(tempos: list, loop: tuple | None, stop: int) -> list:
    """The master track: the tempos, and a loop of rests as long as the channels'."""
    changes: dict = {0: 120}
    for at, bpm in sorted(tempos):
        if at < stop:
            changes[at] = bpm
    out: list = []

    def span(a, b, now=None):
        marks = [a] + [t for t in sorted(changes) if a < t < b] + [b]
        for t, u in zip(marks, marks[1:]):
            bpm = changes[max(x for x in changes if x <= t)]
            if bpm != now:
                out.append(("Ftempo", bpm))
                now = bpm
            out.extend(_rests(u - t, True, 0)[0])

    if not loop:
        span(0, stop)
        return out + [("Fstop",)]
    if loop[0]:
        span(0, loop[0])
    out.append(("Ffor", 255))
    out.append(("Fvelon",))
    one = set(changes.values()) if loop[0] else set()
    span(loop[0], stop, one.pop() if len(one) == 1 else None)
    return out + [("Fnext",)]


def _rests(n: int, vel_on: bool, vel: int, default: bool = False) -> tuple:
    """(rests of n ticks, is velocity still on)."""
    out = []
    while n > 0:
        k = min(n, 0x7FFE)
        out.append(("note", L.REST, vel if vel_on else None, default and vel_on, k))
        vel_on = vel_on and not default
        n -= k
    return out, vel_on


class _Builder:
    """Channels from notes, with the wave table they fill."""

    def __init__(self, old: dict, say: list):
        self.say = say
        self.waves = list(old["waves"])
        self.envelopes = len(old["envelopes"])
        self.samples = L.bank(L.SONG_BANK).by_index
        # how the old song plays each sample: its transpose and envelope most often
        seen: dict = {}
        for c in old["channels"]:
            wave, trans, env = 0, 0, None
            for it in c["items"]:
                if it[0] == "Fwave":
                    wave = it[1]
                elif it[0] == "Ftrans":
                    trans = it[1]
                elif it[0] == "Fenvelope":
                    env = it[1]
                elif it[0] == "note" and it[1] != L.REST:
                    at = seen.setdefault(old["waves"][wave], {})
                    at[trans, env] = at.get((trans, env), 0) + 1
        self.habit = {s: max(v, key=v.get) for s, v in seen.items()}
        self.common = max((e for _, e in self.habit.values() if e is not None),
                          key=[e for _, e in self.habit.values()].count, default=0 if self.envelopes else None)

    def wave(self, sample: int) -> int:
        if sample not in self.samples:
            raise L.SongError(f"program {sample}: GENMIDI has samples 0..{max(self.samples)}")
        if sample not in self.waves:
            self.waves.append(sample)
        return self.waves.index(sample)

    def channel(self, notes: list, curves: tuple, loop: tuple | None, stop: int) -> dict:
        """One channel: `notes` one after the other, [(start, end, key, velocity, settings)]."""
        # an endless loop starts where no note sounds in either pass: after the notes that
        # run over the loop's start or its end
        shift = 0
        if loop:
            first, length = loop[0], stop - loop[0]
            again = [[n[0] + length, n[1] + length, *n[2:]] for n in notes if n[0] >= first]
            row = notes + again
            moved = True
            while moved and shift < length:
                moved = False
                for n in row:
                    for at in (first + shift, stop + shift):
                        if n[0] < at < n[1]:
                            shift += n[1] - at
                            moved = True
            if shift >= length or not again:
                shift = 0
            notes = [n for n in row if n[0] < stop + shift]
            if not again and all(n[1] <= first for n in notes):
                loop = None  # silent from the loop on: stop there
        # what every note leaves as a channel starts is never said
        defaults = {("Fport", 0), ("Fendit", 0), ("Ftrans", 0), ("Fviboff",), ("Fpan", 128), ("Freverb", 0), ("Fsweep", 0),
                    ("Fdistort", 0), ("Fbendrange", 2)}
        groups: dict = {}
        for n in notes:
            for c in self._wanted(n, SHORT_REST)[0]:
                groups.setdefault(self._group(c), set()).add(c)
        self.quiet = {g: c for g, cs in groups.items() if cs <= defaults for c in cs}
        streams = []
        for curve in curves:
            values, at, now = [], 0, None
            for t, v in curve + [(stop, None)]:
                t = min(t, stop)
                if t > at:
                    values += [now] * (t - at)
                    at = t
                now = v
            if loop:
                values += values[loop[0]:loop[0] + shift]
            streams.append(values)
        out: list = []
        split = loop[0] + shift if loop else None
        if split:
            split = self._earlier(notes, streams, split, stop - loop[0])
            notes = [n for n in notes if n[0] < split + stop - loop[0]]
            streams = [v[:split + stop - loop[0]] for v in streams]
        ends = split + stop - loop[0] if loop else stop
        if split is None:
            self._items(out, notes, 0, ends)
            out.append(("Fstop",))
        else:
            if split:
                self._items(out, [n for n in notes if n[0] < split], 0, split)
            out += [("Ffor", 255), ("Fvelon",)]
            self._items(out, [n for n in notes if n[0] >= split], split, ends)
            out.append(("Fnext",))
        result = {"items": out}
        for kind, values, rest in zip(("volume", "bend"), streams, (127, 64)):
            result[kind] = values if any(v != rest for v in values) else None
        return result

    @staticmethod
    def _earlier(notes: list, streams: list, split: int, length: int) -> int:
        """The earliest tick from which the channel already plays what it plays `length` later:
        its loop can start there (songs whose channels loop from different places)."""
        i = max((k for k, n in enumerate(notes) if n[0] < split), default=-1)
        j = len(notes) - 1
        while i >= 0 and j > i and [notes[i][0] + length, notes[i][1] + length, *notes[i][2:]] == notes[j]:
            i, j = i - 1, j - 1
        at = max(notes[i][1] if i >= 0 else 0, notes[j][1] - length if j >= 0 else 0, 0)
        for v in streams:
            t = split
            while t > at and v[t - 1] == v[t - 1 + length]:
                t -= 1
            at = max(at, t)
        moved = True
        while moved:
            moved = False
            for n in notes:
                for x in (at, at + length):
                    if n[0] < x < n[1]:
                        at += n[1] - x
                        moved = True
        return min(at, split)

    def _items(self, out: list, notes: list, start: int, stop: int) -> None:
        """Appends the notes from `start` to `stop`. Every setting counts as unknown before."""
        # the plan: (note or None, velocity, length) with the settings before each note
        plan, t = [], start
        for i, n in enumerate(notes):
            nxt = notes[i + 1][0] if i + 1 < len(notes) else stop
            if n[0] > t:
                plan.append((None, None, n[0] - t))
            gate = min(n[1], nxt) - n[0]
            length = min(gate + SHORT_REST, nxt - n[0])
            plan.append((n, length - gate, length))
            t = n[0] + length
        if stop > t:
            plan.append((None, None, stop - t))
        velocity = [n[3] if n else None for n, _, _ in plan]
        for i in range(len(plan) - 2, -1, -1):
            if velocity[i] is None:
                velocity[i] = velocity[i + 1]  # a rest takes the next note's
        state = dict(self.quiet)
        vel_on, vel_now, fixed = True, None, 0
        for i, (n, endit, length) in enumerate(plan):
            if n is not None:
                commands, trans = self._settings(n, endit, state)
                out += commands
            run = 1
            while i + run < len(plan) and plan[i + run][2] == length:
                run += 1
            if fixed and length != fixed:
                out.append(("Flength0",))
                fixed = 0
            if not fixed and run > (2 if length > 127 else 3) and length <= 0x7FFE:
                out.append(("Flength", length))
                fixed = length
            vel = velocity[i] if velocity[i] is not None else vel_now or 0
            if not vel_on and n is not None and vel != vel_now:
                out.append(("Fvelon",))
                vel_on = True
            if vel_on:
                vel_now = vel
            stays = i + 1 == len(plan) or plan[i + 1][0] is None or velocity[i + 1] == vel
            if n is None and not fixed and length > 0x7FFE:
                rests, vel_on = _rests(length, vel_on, vel, stays)
                out += rests
            else:
                if length > 0x7FFE:
                    raise L.SongError(f"a note of {length} ticks: at most {0x7FFE}")
                out.append(("note", L.REST if n is None else n[2] - L.NOTE_SHIFT - trans,
                            vel if vel_on else None, vel_on and stays, None if fixed else length))
                vel_on = vel_on and not stays
        if fixed:
            out.append(("Flength0",))

    @staticmethod
    def _group(c: tuple) -> str:
        return "vibrato" if c[0].startswith("Fvib") else c[0]

    def _settings(self, n: list, endit: int, state: dict) -> tuple:
        """(the commands that make the settings the note's, its transpose)."""
        want, trans = self._wanted(n, endit)
        out = [c for c in want if state.get(self._group(c)) != c]
        state.update((self._group(c), c) for c in want)
        return out, L.s8(trans)

    def _wanted(self, n: list, endit: int) -> tuple:
        """(the command for each setting of a note, its transpose)."""
        _, _, key, _, s = n
        wave = self.wave(s["sample"])
        trans, env = self.habit.get(s["sample"], (0, self.common))
        pitch = key - L.NOTE_SHIFT
        if not 0 <= pitch - L.s8(trans) < L.REST:
            trans = 0 if 0 <= pitch < L.REST else (pitch - 48) & 0xFF
        env = s["envelope"] if s["envelope"] is not None else env
        if env is not None and env >= self.envelopes:
            raise L.SongError(f"envelope {env}: the song has {self.envelopes}")
        vib = s["vibrato"]
        want = [("Fwave", wave), ("Fport", s["port"]), ("Fendit", endit), ("Ftrans", trans)]
        want += [("Fenvelope", env)] if env is not None else []
        want += [("Fviboff",) if vib is None else ("Fvibdown" if vib[0] else "Fvibup", *vib[1:])]
        # a pan the MIDI never set is the middle at first, and after a loop what the loop left
        want += [("Fpan", s["pan"] * 2)] if s["pan"] is not None else []
        want += [("Freverb", s["reverb"]), ("Fsweep", s["sweep"]),
                 ("Fdistort", s["tune"] & 0xFF), ("Fbendrange", s["range"])]
        return want, trans
