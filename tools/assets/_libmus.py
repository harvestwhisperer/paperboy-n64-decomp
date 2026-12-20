"""libmus data for the audio kinds: sample banks, song and effect-bank headers, a channel
interpreter that turns a channel's commands into MIDI events, and MIDI / SoundFont writers.

Paperboy links libmus 3.14 (with three dated changes reverted, built `SUPPORT_NAUDIO`;
lib/libmus/README.md). The interpreter replays
`player.c` (`__MusIntGetNewNote`, `__MusIntSetPitch`, `__MusIntProcessContinuousVolume` /
`PitchBend`) and `player_commands.c` (the 0x80..0xAC commands).

Who loads what (src/main):
- `MusAudioDriver::init` (mus_audio_driver.cpp): `GENMIDI.PTR` into RAM and `GENMIDI.WBK` left in
  ROM, `MusInitialize` with them as the default sample bank (`config.ptr`/`config.wbk`) and
  `syn_output_rate` 0x7080 (28800 Hz). Songs play with this bank.
- `MusMusicBank::load` (mus_music_bank.cpp): `<name>.mbk`, a text list of song names
  (`GAMEMSC`, from `GAMEDATA\\AUDIO\\AUDION64`; GameMusic::open). `MusSong::load` (mus_song.cpp):
  `<name>.bin`, a song (`MusStartSong`).
- `MusSoundBank::load` (mus_sound_bank.cpp): `<name>.ptr` (RAM), `<name>.bfx` (RAM, an effect
  bank: `MusFxBankInitialize`, `MusFxBankSetPtrBank`) and `<name>.wbk` (ROM).

Song (`song_t`, offsets from the song start; all big-endian):
    +00 u32 version (0x215)       +04 s32 num_channels    +08 s32 num_waves
    +0C u32 data_list, +10 volume_list, +14 pbend_list (u32[num_channels] each, 0 = none)
    +18 u32 env_table (7 bytes per envelope)   +1C drum_table (drum_t, 6 bytes)
    +20 u32 wave_table (u16[num_waves]: sample of the pointer bank, 0xFFFF = none)
    +24 u32 master_track          +28 u32 flags, reserved[3]
Effect bank (`fx_header_t`): +00 s32 number_of_components, +04 number_of_effects, +08 num_waves,
    +0C flags, +10 ptr_addr, +14 wave_table (offset of u16[num_waves]), +18 fx_t effects[] =
    {u32 fxdata offset, s32 priority}; each fxdata is one channel of the same command stream.
Channel data: bytes >= 0x80 are commands (`jumptable[c & 0x7F]`), anything else a note: note
(96 = rest), velocity (while velocity is on; >= 0x80 sets the default and turns it off), length
in ticks (unless a fixed length is set; >= 0x80: 15 bits in two bytes). Volume and pitch-bend
streams: one value per tick, run-length coded (value | 0x80, count - 2).
"""
from __future__ import annotations

import functools
import re
import struct
from dataclasses import dataclass, field
from pathlib import Path

import _vadpcm as vadpcm
import jamfs

REST = 96          # "c8 = rest"
BASEOFFSET = 48    # player.c: c4 = sample base note default
NOTE_SHIFT = 12    # libmus note n -> MIDI note n + 12 (libmus c4 = 48, MIDI middle C = 60)
MAX_TICKS = 1 << 20
PPQ = 48           # 120 bpm = 96 ticks per second (Ftempo: tempo * 256 * 96 / 120 per second / 256)
# MIDI channel per libmus channel: 9 (General MIDI percussion) last.
MIDI_CHANNEL = [0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 9]

# Command argument bytes (player_commands.c): 'v' = 1 byte, or 2 if the first has bit 7 set;
# 'm' (Fmarker) = 1 byte then a 'v'.
ARGS = {0x80: 0, 0x81: "v", 0x82: 1, 0x83: 0, 0x84: 7, 0x85: 1, 0x86: 2, 0x87: 1, 0x88: 3, 0x89: 3,
        0x8A: 0, 0x8B: "v", 0x8C: 0, 0x8D: 1, 0x8E: 0, 0x8F: 1, 0x90: "v", 0x91: 0, 0x92: 0, 0x93: 0,
        0x94: 0, 0x95: 1, 0x96: 0, 0x97: 3, 0x98: 0, 0x99: 0, 0x9A: 0, 0x9B: 1, 0x9C: 1, 0x9D: 2,
        0x9E: "v", 0x9F: 0, 0xA0: 1, 0xA1: 6, 0xA2: 1, 0xA3: 2, 0xA4: 2, 0xA5: 2, 0xA6: 1, 0xA7: "v",
        0xA8: 1, 0xA9: 1, 0xAA: 1, 0xAB: "m", 0xAC: 0}
# jumptable order (player_commands.c)
COMMANDS = {0x80: "Fstop", 0x81: "Fwave", 0x82: "Fport", 0x83: "Fportoff", 0x84: "Fdefa", 0x85: "Ftempo",
            0x86: "Fcutoff", 0x87: "Fendit", 0x88: "Fvibup", 0x89: "Fvibdown", 0x8A: "Fviboff",
            0x8B: "Flength", 0x8C: "Fignore", 0x8D: "Ftrans", 0x8E: "Fignore_trans", 0x8F: "Fdistort",
            0x90: "Fenvelope", 0x91: "Fenvoff", 0x92: "Fenvon", 0x93: "Ftroff", 0x94: "Ftron",
            0x95: "Ffor", 0x96: "Fnext", 0x97: "Fwobble", 0x98: "Fwobbleoff", 0x99: "Fvelon",
            0x9A: "Fveloff", 0x9B: "Fvelocity", 0x9C: "Fpan", 0x9D: "Fstereo", 0x9E: "Fdrums",
            0x9F: "Fdrumsoff", 0xA0: "Fprint", 0xA1: "Fgoto", 0xA2: "Freverb", 0xA3: "FrandNote",
            0xA4: "FrandVolume", 0xA5: "FrandPan", 0xA6: "Fvolume", 0xA7: "Fstartfx", 0xA8: "Fbendrange",
            0xA9: "Fsweep", 0xAA: "Fchangefx", 0xAB: "Fmarker", 0xAC: "Flength0"}
# What MIDI has no message for goes in controllers: portamento in its own, the rest in undefined
# ones, which players ignore. Fdistort is RPN 1 (fine tuning, hundredths of a semitone).
CC = {"portamento": 5, "envelope": 20, "vibrato delay": 21, "vibrato speed": 22, "vibrato depth": 23,
      "vibrato down": 24, "sweep": 25, "sweep low": 26}
# Commands the MIDI cannot carry (listed per song as "not converted"; no song uses one).
UNSUPPORTED = {0x91: "Fenvoff", 0x93: "Ftroff", 0x97: "Fwobble", 0xA3: "FrandNote", 0xA4: "FrandVolume",
               0xA5: "FrandPan", 0xAA: "Fchangefx"}


class SongError(Exception):
    pass


def s8(v: int) -> int:
    return v - 256 if v & 0x80 else v


@functools.cache
def output_rate() -> int:
    """The synthesizer's output rate, `config.syn_output_rate` in MusAudioDriver::init
    (src/main/mus_audio_driver.cpp). libmus has no per-sample rate: a sample plays at this rate
    when its pitch ratio is 1."""
    text = (jamfs.ROOT / "src" / "main" / "mus_audio_driver.cpp").read_text()
    m = re.search(r"syn_output_rate\s*=\s*(0x[0-9A-Fa-f]+|\d+)", text)
    if not m:
        raise SongError("src/main/mus_audio_driver.cpp: no syn_output_rate in MusAudioDriver::init")
    return int(m.group(1), 0)


# --- sample banks ------------------------------------------------------------------------------

@dataclass
class Bank:
    """A pointer bank and its wave bank: `<stem>.PTR` + `<stem>.WBK` in one archive directory."""
    ptr_path: str
    wbk_path: str
    ptr: bytes
    wbk: bytes
    samples: list[vadpcm.Sample]

    @property
    def by_index(self) -> dict[int, vadpcm.Sample]:
        return {s.index: s for s in self.samples}


@functools.cache
def bank(ptr_path: str) -> Bank:
    wbk_path = ptr_path[:-4] + ".WBK"
    ptr, wbk = jamfs.read(ptr_path), jamfs.read(wbk_path)
    return Bank(ptr_path, wbk_path, ptr, wbk, vadpcm.parse_bank(ptr, wbk))


def shift(s: vadpcm.Sample) -> float:
    """Semitones __MusIntRemapPtrBank adds to every note of the sample: (s8)(basenote - 48) +
    detune / 100 (the detune byte read as U8_TO_FLOAT, i.e. signed)."""
    return s8((s.basenote - BASEOFFSET) & 0xFF) + s8(s.detune) / 100


def note_rate(s: vadpcm.Sample, note: float) -> float:
    """Samples per second the sample plays at as libmus note `note`: the output rate *
    2^((note + shift) / 12) (__MusIntSetPitch's frequency ratio, without pitch bend)."""
    return output_rate() * 2 ** ((shift(s) + note) / 12)


def root_key(s: vadpcm.Sample) -> tuple[int, int]:
    """MIDI key (and cents) at which the sample plays at the output rate: libmus note n plays at
    2^((n + shift) / 12), MIDI key = n + NOTE_SHIFT."""
    return NOTE_SHIFT - s8((s.basenote - BASEOFFSET) & 0xFF), s8(s.detune)


# --- songs and effect banks --------------------------------------------------------------------

@dataclass
class Song:
    version: int
    channels: int
    waves: list[int]
    data: list[int]
    volume: list[int]
    pbend: list[int]
    env_table: int
    drum_table: int
    wave_table: int
    master: int


def song_header(d: bytes) -> Song:
    ver, nch, nw, dl, vl, pl, et, dt, wt, mt = struct.unpack_from(">3I7I", d, 0)
    if not 0 < nch <= 32 or wt + 2 * nw > len(d):
        raise SongError(f"bad header: {nch} channels, {nw} waves")
    lst = [list(struct.unpack_from(f">{nch}I", d, o)) for o in (dl, vl, pl)]
    return Song(ver, nch, list(struct.unpack_from(f">{nw}H", d, wt)), *lst, et, dt, wt, mt)


@dataclass
class FxBank:
    components: int
    effects: int
    waves: list[int]
    fxdata: list[int]
    priority: list[int]
    wave_table: int


def fx_header(d: bytes) -> FxBank:
    comps, n, nw, _flags, _ptr, wt = struct.unpack_from(">6I", d, 0)
    if not 0 < comps <= 4096 or 0x18 + 8 * comps > len(d) or wt + 2 * nw > len(d):
        raise SongError(f"bad effect bank header: {comps} components, {nw} waves")
    ents = [struct.unpack_from(">Ii", d, 0x18 + 8 * k) for k in range(comps)]
    return FxBank(comps, n, list(struct.unpack_from(f">{nw}H", d, wt)), [e[0] for e in ents],
                  [e[1] for e in ents], wt)


class Stream:
    """Continuous volume or pitch-bend data (__MusIntProcessContinuousVolume / PitchBend): one
    value per tick."""

    def __init__(self, d: bytes, pos: int | None, value: int):
        self.d, self.pos, self.count, self.value, self.tick = d, pos, 1, value, 0

    def step(self) -> None:
        self.count -= 1
        if self.count == 0:
            v = self.d[self.pos]
            self.pos += 1
            if v > 127:
                self.value = v & 0x7F
                c = self.d[self.pos]
                self.pos += 1
                if c > 127:
                    c = ((c & 0x7F) << 8) + self.d[self.pos]
                    self.pos += 1
                self.count = c + 2
            else:
                self.value = v
                self.count = 1


@dataclass
class Track:
    events: list = field(default_factory=list)   # (tick, order, bytes)
    end: int = 0
    loop_start: int | None = None
    notes: int = 0
    silent: int = 0          # notes above the synthesizer's pitch limit (silent in the game)
    silent_keys: set = field(default_factory=set)  # (sample, libmus note) of those
    clamped: int = 0         # repeats of a too-high note: they play, at the pitch limit
    unsupported: set = field(default_factory=set)
    samples: set = field(default_factory=set)    # pointer-bank samples played
    keys: dict = field(default_factory=dict)     # sample -> set of libmus notes played
    tempos: list = field(default_factory=list)   # (tick, bpm)
    startfx: list = field(default_factory=list)  # (tick, effect) of each Fstartfx
    drums: bool = False
    # what is heard: (tick, sample, note, velocity, release tick, settings) of each note, and the
    # volume and bend streams' values per tick
    played: list = field(default_factory=list)
    volumes: list = field(default_factory=list)
    bends: list = field(default_factory=list)


@dataclass
class Context:
    """What a channel reads besides its own data: the song's or the effect bank's wave table,
    the song's drum table (songs only) and the pointer bank's samples (for the pitch limit)."""
    waves: list[int]
    is_song: bool
    drum_table: int | None
    samples: dict[int, vadpcm.Sample]


def run(d: bytes, ctx: Context, start: int, vol: int, pb: int, ch: int, until: int | None = None) -> Track:
    """Interprets one channel and returns its MIDI events on MIDI channel `ch`: up to the end of
    its first pass (Fstop, or the jump back of a loop that never ends; `end` and `loop_start`
    give the loop), or with `until`, looping on up to that tick (a note may end after it)."""
    tr = Track()
    p = start
    t = 0
    # __MusIntStartSong turns velocity on for songs; effects start with it off
    vel_on, default_vel, fixed, ignore = ctx.is_song, 127, 0, False
    wave, transpose, ignore_trans, cutoff, endit = 0, 0, False, 0, 0
    drums: int | None = None
    brange = 2           # Fbendrange: bend range in semitones (bendrange * 64)
    old_freq = 99.9      # cp->old_frequency
    program = None
    fors: list[list] = []
    visited: dict[int, int] = {}
    volume = Stream(d, vol or None, 127)
    bend = Stream(d, pb or None, 64)

    def ev(tick: int, data: bytes, order: int = 1) -> None:
        tr.events.append((tick, order, data))

    def cc(tick: int, num: int, val: int) -> None:
        ev(tick, bytes([0xB0 | ch, num, max(0, min(127, val))]), 0)

    last = {"vol": None, "bend": None, "pan": None}
    settings = {"envelope": None, "pan": 64, "reverb": 0, "port": 0, "vibrato": None, "sweep": 0, "distort": 0}
    sent: dict = {}

    def game_cc(tick: int, name: str, val: int) -> None:
        if sent.get(name, 0 if name != "envelope" else None) != val:
            if val > 127:
                tr.unsupported.add(f"{name} {val}")
            cc(tick, CC[name], val)
            sent[name] = val

    def set_pan(tick: int, value: int) -> None:
        if value != last["pan"]:
            cc(tick, 10, value)
            last["pan"] = value

    def streams_to(tick: int) -> None:
        while volume.pos is not None and volume.tick < tick:
            volume.step()
            tr.volumes.append(volume.value)
            if volume.value != last["vol"]:
                cc(volume.tick, 7, volume.value)
                last["vol"] = volume.value
            volume.tick += 1
        while bend.pos is not None and bend.tick < tick:
            bend.step()
            tr.bends.append(bend.value)
            if bend.value != last["bend"]:
                v = max(0, min(16383, 8192 + (bend.value - 64) * 128))
                ev(bend.tick, bytes([0xE0 | ch, v & 0x7F, v >> 7]), 0)
                last["bend"] = bend.value
            bend.tick += 1

    def bend_range(tick: int, semis: int) -> None:
        # RPN 0 (pitch-bend sensitivity): libmus bends (value - 64) * range / 64 semitones
        for num, val in ((101, 0), (100, 0), (6, semis), (38, 0), (101, 127), (100, 127)):
            cc(tick, num, val)

    # the pan starts in the middle (General MIDI's default too) but is not written: after a loop
    # back it stays as the loop left it
    cc(0, 7, 127)
    cc(0, 91, 0)
    last["vol"] = 127
    if pb:
        bend_range(0, 2)

    def loop_back(loop_tick: int) -> bool:
        """At the jump back of an endless loop: records the first pass; True to stop."""
        if tr.loop_start is None:
            tr.loop_start, tr.end = loop_tick, t
        return until is None or t >= until

    while True:
        if until is not None and t >= until:
            break
        if t > MAX_TICKS or p >= len(d):
            raise SongError(f"channel at 0x{start:X} runs past {'the data' if p >= len(d) else MAX_TICKS} ticks")
        visited.setdefault(p, t)
        c = d[p]
        if c >= 0x80:
            if c not in ARGS:
                raise SongError(f"command 0x{c:02X} at 0x{p:X}")
            streams_to(t)
            p += 1
            a = d[p:p + 8]
            n = ARGS[c]
            ln = (2 if a[0] & 0x80 else 1) if n == "v" else (1 + (2 if a[1] & 0x80 else 1)) if n == "m" else n
            vval = ((a[0] & 0x7F) << 8 | a[1]) if n == "v" and a[0] & 0x80 else a[0] if ln else 0
            p += ln
            if c == 0x80:
                break
            if c == 0x81:
                wave = vval
            elif c == 0x85:
                tr.tempos.append((t, a[0]))
            elif c == 0x86:
                cutoff, endit = a[0] << 8 | a[1], 0
            elif c == 0x87:
                endit, cutoff = a[0], 0
            elif c == 0x8B:
                fixed = vval
            elif c == 0xAC:
                fixed = 0
            elif c == 0x8C:
                ignore = True
            elif c == 0x8D:
                transpose = s8(a[0])
            elif c == 0x8E:
                ignore_trans = True
            elif c == 0x99:
                vel_on = True
            elif c == 0x9A:
                vel_on = False
            elif c == 0x9B:
                default_vel, vel_on = a[0], False
            elif c == 0x9C:
                settings["pan"] = a[0] // 2
                set_pan(t, a[0] // 2)
            elif c in (0x82, 0x83):
                settings["port"] = vval if c == 0x82 else 0
                game_cc(t, "portamento", settings["port"])
            elif c in (0x88, 0x89):
                settings["vibrato"] = (c == 0x89, *a[:3]) if a[1] else None
                game_cc(t, "vibrato delay", a[0])
                game_cc(t, "vibrato depth", a[2])
                game_cc(t, "vibrato down", int(c == 0x89))
                game_cc(t, "vibrato speed", a[1])
            elif c == 0x8A:
                settings["vibrato"] = None
                game_cc(t, "vibrato speed", 0)
            elif c == 0x8F:
                if s8(a[0]) != settings["distort"]:
                    v = 8192 + round(s8(a[0]) * 8192 / 100)
                    for num, val in ((101, 0), (100, 1), (6, min(v >> 7, 127)), (38, v & 0x7F), (101, 127), (100, 127)):
                        cc(t, num, val)
                settings["distort"] = s8(a[0])
            elif c == 0x90 and ctx.is_song:
                settings["envelope"] = vval
                game_cc(t, "envelope", vval)
            elif c == 0xA9:
                settings["sweep"] = a[0]
                game_cc(t, "sweep", a[0] >> 1)
                game_cc(t, "sweep low", a[0] & 1)
            elif c == 0x9E:
                if not ctx.is_song or ctx.drum_table is None:
                    raise SongError(f"Fdrums outside a song at 0x{p - ln - 1:X}")
                drums = ctx.drum_table + 6 * vval
                tr.drums = True
            elif c == 0x9F:
                drums = None
            elif c == 0xA2:
                settings["reverb"] = a[0]
                cc(t, 91, a[0])
            elif c == 0xA6:
                volume.value = a[0]
                if a[0] != last["vol"]:
                    cc(t, 7, a[0])
                    last["vol"] = a[0]
            elif c == 0xA7:
                tr.startfx.append((t, vval))
            elif c == 0xA8:
                brange = a[0]
                bend_range(t, a[0])
            elif c == 0x95:
                fors.append([a[0], p, volume.pos, volume.count, volume.value, bend.pos, bend.count,
                             bend.value, t])
            elif c == 0x96:
                if not fors:
                    raise SongError(f"Fnext without Ffor at 0x{p - 1:X}")
                f = fors[-1]
                if f[0] == 0xFF and loop_back(f[8]):  # loops forever
                    break
                if f[0] != 0xFF:
                    f[0] -= 1
                if f[0] == 0:
                    fors.pop()
                else:
                    p = f[1]
                    volume.pos, volume.count, volume.value = f[2], f[3], f[4]
                    bend.pos, bend.count, bend.value = f[5], f[6], f[7]
                    if volume.value != last["vol"]:
                        cc(t, 7, volume.value)
                        last["vol"] = volume.value
            elif c == 0xA1:
                off1, offv, offp = struct.unpack_from(">3H", a)
                dest = start + off1
                volume.pos, volume.count = (vol + offv) if vol else None, 1
                bend.pos, bend.count = (pb + offp) if pb else None, 1
                if dest in visited and loop_back(visited[dest]):  # jumps back: loops forever
                    break
                p = dest
            elif c == 0xAB:
                ev(t, b"\xFF\x06" + bytes([len(m := f"marker {a[0]}".encode())]) + m, 0)
            elif c in UNSUPPORTED:
                tr.unsupported.add(UNSUPPORTED[c])
            continue
        # note (__MusIntGetNewNote)
        note = d[p]
        p += 1
        if vel_on:
            v = d[p]
            p += 1
            if v >= 0x80:
                v &= 0x7F
                vel_on, default_vel = False, v
            velocity = v
        else:
            velocity = default_vel
        if fixed and not ignore:
            length = fixed
        else:
            ignore = False if fixed else ignore
            length = d[p]
            p += 1
            if length >= 0x80:
                length = ((length & 0x7F) << 8) + d[p]
                p += 1
        end = t + length
        w = wave
        if ctx.is_song and drums is None and ctx.waves[w] == 0xFFFF:
            note = REST
        if note != REST:
            if drums is not None:
                w, _adsr, dpan, note = struct.unpack_from(">HHBB", d, drums + 6 * note)
                set_pan(t, dpan // 2)
            if w >= len(ctx.waves):
                raise SongError(f"wave {w} past the wave table ({len(ctx.waves)})")
            sample = ctx.waves[w]
            smp = ctx.samples.get(sample)
            if smp is None:
                raise SongError(f"wave {w} -> sample {sample}: not in the pointer bank")
            pitch = note + (0 if ignore_trans else transpose)
            tr.samples.add(sample)
            tr.keys.setdefault(sample, set()).add(pitch)
            streams_to(t)
            # __MusIntSetPitch: a frequency above 2.0 is set as 2.0 and the velocity as 0, but only
            # when the frequency differs from the last one set: the same too-high note again plays,
            # at the clamped 2.0.
            freq = pitch + shift(smp) + (bend.value - 64) * brange / 64
            if freq > 12:
                if freq != old_freq:
                    velocity = 0
                    tr.silent += 1
                    tr.silent_keys.add((sample, pitch))
                else:
                    tr.clamped += 1
                    pitch = 12 - s8((smp.basenote - BASEOFFSET) & 0xFF)
            old_freq = freq
            if velocity > 0 and length > 0:  # a 0-tick note is replaced in the same frame
                if sample != program:
                    if program is None or sample >> 7 != program >> 7:
                        cc(t, 0, sample >> 7)
                    ev(t, bytes([0xC0 | ch, sample & 0x7F]), 0)
                    program = sample
                off = min(end, t + cutoff if cutoff else end - endit)  # __MusIntInitEnvelope release
                key = max(0, min(127, pitch + NOTE_SHIFT))
                ev(t, bytes([0x90 | ch, key, velocity]), 2)
                ev(max(t + 1, off), bytes([0x80 | ch, key, 0]), -1)
                tr.notes += 1
                tr.played.append((t, sample, pitch, velocity, max(t + 1, off), tuple(settings.values())))
        t = end
    if until is not None:
        t = min(t, until)
    streams_to(t)
    tr.end = t
    return tr


# --- MIDI ----------------------------------------------------------------------------------------

def varlen(n: int) -> bytes:
    out = [n & 0x7F]
    n >>= 7
    while n:
        out.append(0x80 | (n & 0x7F))
        n >>= 7
    return bytes(reversed(out))


def meta(kind: int, data: bytes) -> bytes:
    return bytes([0xFF, kind]) + varlen(len(data)) + data


def chunk(events: list, end: int) -> bytes:
    body, now = bytearray(), 0
    for tick, _, data in sorted(events, key=lambda e: (e[0], e[1])):
        body += varlen(tick - now) + data
        now = tick
    body += varlen(max(0, end - now)) + meta(0x2F, b"")
    return b"MTrk" + struct.pack(">I", len(body)) + bytes(body)


def tempo_event(tick: int, bpm: int) -> tuple:
    return (tick, 1, meta(0x51, struct.pack(">I", round(60_000_000 / max(1, bpm)))[1:]))


def seconds(tempos: list[tuple[int, int]], end: int) -> float:
    """Ticks to seconds: PPQ ticks per beat at each Ftempo bpm (120 until the first)."""
    tempos = sorted(tempos) or [(0, 120)]
    if tempos[0][0] > 0:
        tempos.insert(0, (0, 120))
    secs, (t0, bpm0) = 0.0, tempos[0]
    for tick, bpm in tempos[1:] + [(end, 0)]:
        secs += (tick - t0) * 60 / (max(1, bpm0) * PPQ)
        t0, bpm0 = tick, bpm
    return secs


# --- SoundFont -----------------------------------------------------------------------------------

def _riff(tag: bytes, body: bytes) -> bytes:
    return tag + struct.pack("<I", len(body)) + body + (b"\0" if len(body) % 2 else b"")


def _list(kind: bytes, chunks: list[bytes]) -> bytes:
    return _riff(b"LIST", kind + b"".join(chunks))


def _name(s: str) -> bytes:
    return s.encode("ascii", "replace")[:19].ljust(20, b"\0")


def soundfont(bk: Bank, title: str, names: dict[int, str] | None = None) -> tuple[bytes, list[str]]:
    """SoundFont 2 of a pointer bank: preset (bank n >> 7, program n & 0x7F) = sample n, one zone
    over all keys, the PCM at the output rate with its root key (root_key), looped as the bank
    says. The songs' ADSR envelopes are not carried over."""
    rate = output_rate()
    names = names or {}
    pcm, shdr, problems = bytearray(), bytearray(), []
    phdr, pbag, pgen, inst, ibag, igen = (bytearray() for _ in range(6))
    for k, smp in enumerate(bk.samples):
        try:
            data = vadpcm.decode(smp.adpcm, smp.book)
        except vadpcm.BankError as ex:
            problems.append(f"sample {smp.index}: {ex}")
            data = []
        start = len(pcm) // 2
        pcm += struct.pack(f"<{len(data)}h", *data) + bytes(2 * 46)
        lp = smp.loop
        looped = lp is not None and lp.end > lp.start and lp.end <= len(data)
        ls, le = (start + lp.start, start + lp.end) if looped else (start, start + len(data))
        root, cents = root_key(smp)
        label = names.get(smp.index, f"sample {smp.index}")
        shdr += struct.pack("<20s5IBbHH", _name(label), start, start + len(data), ls, le, rate,
                            max(0, min(127, root)), cents, 0, 1)
        inst += struct.pack("<20sH", _name(label), len(ibag) // 4)
        ibag += struct.pack("<HH", len(igen) // 4, 0)
        igen += struct.pack("<HH", 43, 127 << 8)           # keyRange 0-127
        igen += struct.pack("<Hh", 38, -3986)              # releaseVolEnv 0.1 s
        igen += struct.pack("<HH", 54, 1 if looped else 0)  # sampleModes
        igen += struct.pack("<HH", 53, k)                  # sampleID
        phdr += struct.pack("<20sHHH3I", _name(label), smp.index & 0x7F, smp.index >> 7,
                            len(pbag) // 4, 0, 0, 0)
        pbag += struct.pack("<HH", len(pgen) // 4, 0)
        pgen += struct.pack("<HH", 41, k)                  # instrument
    n = len(bk.samples)
    phdr += struct.pack("<20sHHH3I", _name("EOP"), 0, 0, n, 0, 0, 0)
    pbag += struct.pack("<HH", len(pgen) // 4, 0)
    pgen += bytes(4)
    inst += struct.pack("<20sH", _name("EOI"), n)
    ibag += struct.pack("<HH", len(igen) // 4, 0)
    igen += bytes(4)
    shdr += struct.pack("<20s5IBbHH", _name("EOS"), 0, 0, 0, 0, 0, 0, 0, 0, 0)
    info = _list(b"INFO", [_riff(b"ifil", struct.pack("<HH", 2, 1)), _riff(b"isng", b"EMU8000\0"),
                           _riff(b"INAM", title.encode() + b"\0" * (2 - len(title) % 2))])
    sdta = _list(b"sdta", [_riff(b"smpl", bytes(pcm))])
    pdta = _list(b"pdta", [_riff(b"phdr", bytes(phdr)), _riff(b"pbag", bytes(pbag)), _riff(b"pmod", bytes(10)),
                           _riff(b"pgen", bytes(pgen)), _riff(b"inst", bytes(inst)), _riff(b"ibag", bytes(ibag)),
                           _riff(b"imod", bytes(10)), _riff(b"igen", bytes(igen)), _riff(b"shdr", bytes(shdr))])
    return _riff(b"RIFF", b"sfbk" + info + sdta + pdta), problems


# --- the text lists (.MBK, .SBK) -----------------------------------------------------------------

def text_list(data: bytes) -> tuple[int, list[str]]:
    """A CR LF text list: a count line, then names (blank lines skipped). Returns (count, names)."""
    lines = [ln.strip() for ln in data.decode("latin-1").splitlines()]
    lines = [ln for ln in lines if ln]
    if not lines or not lines[0].isdigit():
        raise SongError("no count line")
    return int(lines[0]), lines[1:]


def write(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


# --- what the game loads -------------------------------------------------------------------------

SONG_BANK = "GAMEDATA/AUDIO/GENMIDI.PTR"            # MusAudioDriver::init: genmidi.ptr / .wbk
SONG_DIR = "GAMEDATA/AUDIO/AUDION64"                # GameMusic::open / playSong: current directory
SONG_LIST = SONG_DIR + "/GAMEMSC.MBK"               # GameMusic::open: load("GAMEMSC") -> .mbk


def bank_of(bfx_path: str) -> Bank:
    """The pointer/wave bank an effect bank plays with: MusSoundBank::load loads `<name>.ptr`,
    `<name>.bfx` and `<name>.wbk` from one directory and sets the ptr bank on the fx bank."""
    return bank(bfx_path[:-4] + ".PTR")


@dataclass
class Effect:
    index: int
    offset: int
    size: int
    priority: int
    error: str = ""
    track: Track | None = None


@functools.cache
def effects(bfx_path: str) -> tuple[FxBank, list[Effect]]:
    """Every effect of a `.BFX` bank, its first pass interpreted (run)."""
    d = jamfs.read(bfx_path)
    fx = fx_header(d)
    bk = bank_of(bfx_path)
    ctx = Context(fx.waves, False, None, bk.by_index)
    starts = sorted(set(fx.fxdata) | {fx.wave_table, len(d)})
    out = []
    for k in range(fx.components):
        off = fx.fxdata[k]
        nxt = [s for s in starts if s > off]
        e = Effect(k, off, (nxt[0] if nxt else len(d)) - off, fx.priority[k])
        try:
            e.track = run(d, ctx, off, 0, 0, 0)
        except (SongError, struct.error, IndexError) as ex:
            e.error = str(ex)
        out.append(e)
    return fx, out


def effect_midi(bfx_path: str, k: int, title: str) -> bytes:
    """Effect k and the effects it starts (Fstartfx, at the tick it runs; depth-first, up to 16
    channels) as a format-1 MIDI file; programs are the bank's sample numbers."""
    d = jamfs.read(bfx_path)
    fx, _ = effects(bfx_path)
    ctx = Context(fx.waves, False, None, bank_of(bfx_path).by_index)
    parts: list[tuple[int, int, Track]] = []

    def add(n: int, at: int) -> None:
        if len(parts) >= len(MIDI_CHANNEL) or n >= fx.components:
            return
        tr = run(d, ctx, fx.fxdata[n], 0, 0, MIDI_CHANNEL[len(parts)])
        parts.append((n, at, tr))
        for tick, sub in tr.startfx:
            add(sub, at + tick)

    add(k, 0)
    end = max(at + tr.end for _, at, tr in parts)
    loop = parts[0][2].loop_start
    tempos = sorted(set((at + t, b) for _, at, tr in parts for t, b in tr.tempos)) or [(0, 120)]
    if tempos[0][0] > 0:
        tempos.insert(0, (0, 120))
    conductor = [(0, 0, meta(0x03, title.encode("ascii", "replace")))]
    conductor += [tempo_event(t, b) for t, b in tempos]
    if loop is not None:  # the effect loops until stopped
        conductor += [(loop, 2, meta(0x06, b"loopStart")), (end, 2, meta(0x06, b"loopEnd"))]
    chunks = [chunk(conductor, end)]
    for n, at, tr in parts:
        chunks.append(chunk([(0, -9, meta(0x03, f"effect {n}".encode()))] +
                            [(at + t, o, e) for t, o, e in tr.events], end))
    return b"MThd" + struct.pack(">IHHH", 6, 1, len(chunks), PPQ) + b"".join(chunks)


@functools.cache
def song_names() -> list[str]:
    """GAMEMSC.MBK's song names, as MusMusicBank::readSongNames keeps them (8 characters);
    song n (GameMusic::playSong(n)) loads `<name n>.bin` (MusSong::load)."""
    count, names = text_list(jamfs.read(SONG_LIST))
    if count != len(names):
        raise SongError(f"{SONG_LIST}: count {count}, {len(names)} names")
    return [n[:8] for n in names]


def sbk_names(data: bytes) -> list[str]:
    """A `.SBK` list's names without their `.pcm` extension."""
    _, names = text_list(data)
    return [n.rsplit(".", 1)[0] if n.lower().endswith(".pcm") else n for n in names]


@functools.cache
def smb_names(path: str) -> list[tuple[str, int]]:
    """A `.SMB` effect-name list as SfxSet_ReadSmb reads it: (name cut at '.' to 8, flag)."""
    import gol_bin
    r = gol_bin.Reader(jamfs.read(path))
    toks = list(r)
    i = 1  # nextToken (the leading keyword)
    if toks[i] != ("[", None) or toks[i + 1][0] != "int" or toks[i + 2] != ("]", None) or toks[i + 3] != ("{", None):
        raise SongError(f"{path}: not `key [ n ] {{`")
    count = toks[i + 1][1]
    i += 4
    out = []
    for _ in range(count):
        i += 1  # nextToken (the keyword before the name)
        kind, name = toks[i]
        if kind != "str":
            raise SongError(f"{path}: entry {len(out)}: no name")
        i += 1
        kind, flag = toks[i]
        i += 1
        out.append((name.split(".")[0][:8], 0 if flag == 0x29 else int(flag == 0x2A)))
    if toks[i] != ("}", None):
        raise SongError(f"{path}: no closing brace after {count} names")
    return out


def effect_names(bfx_path: str) -> tuple[list[str], str]:
    """Names of a bank's effects and where they come from: the sound set's `.SMB`
    (GAMEDATA/AUDIO/<name>.SMB, SfxSet::load) for the AUDION64 banks; the movie directory's
    `.MBK` list (not read by the game) for the movies'."""
    stem = bfx_path.rsplit("/", 1)[1][:-4]
    if bfx_path.startswith(SONG_DIR + "/"):
        smb = jamfs.find(f"GAMEDATA/AUDIO/{stem}.SMB")
        if smb:
            return [n for n, _ in smb_names(smb)], smb
        return [], ""
    mbk = jamfs.find(bfx_path[:-4] + ".MBK")
    if mbk:
        return text_list(jamfs.read(mbk))[1], mbk
    return [], ""


def disasm(d: bytes, start: int, is_song: bool = False, limit: int = 4096) -> list[str]:
    """A channel's commands and notes as text, in stream order up to Fstop (or `limit` items):
    `Fname args` for commands, `note N [vel V] len L` for notes (the velocity and length rules of
    __MusIntGetNewNote; Flength/Fignore/Fvelon/Fveloff tracked)."""
    out = []
    p = start
    vel_on, fixed, ignore = is_song, 0, False
    while p < len(d) and len(out) < limit:
        c = d[p]
        if c >= 0x80:
            if c not in ARGS:
                out.append(f"?{c:02X}")
                break
            n = ARGS[c]
            a = d[p + 1:p + 9]
            ln = (2 if a[0] & 0x80 else 1) if n == "v" else (1 + (2 if a[1] & 0x80 else 1)) if n == "m" else n
            if n == "v":
                args = [((a[0] & 0x7F) << 8 | a[1]) if a[0] & 0x80 else a[0]]
            elif n == "m":
                args = [a[0], ((a[1] & 0x7F) << 8 | a[2]) if a[1] & 0x80 else a[1]]
            elif c == 0xA1:
                args = list(struct.unpack_from(">3H", a))
            elif c == 0x86:
                args = [a[0] << 8 | a[1]]
            else:
                args = list(a[:ln])
            out.append(" ".join([COMMANDS[c]] + [str(x) for x in args]))
            p += 1 + ln
            if c == 0x8B:
                fixed = args[0]
            elif c == 0xAC:
                fixed = 0
            elif c == 0x8C:
                ignore = True
            elif c == 0x99:
                vel_on = True
            elif c in (0x9A, 0x9B):
                vel_on = False
            if c == 0x80:
                break
            continue
        note = c
        p += 1
        text = f"note {note}" if note != REST else "rest"
        if vel_on:
            v = d[p]
            p += 1
            if v >= 0x80:
                vel_on = False
            text += f" vel {v & 0x7F}"
        if fixed and not ignore:
            length = fixed
        else:
            ignore = False if fixed else ignore
            length = d[p]
            p += 1
            if length >= 0x80:
                length = ((length & 0x7F) << 8) + d[p]
                p += 1
        out.append(f"{text} len {length}")
    return out
