"""libmus songs (`AUDIO/AUDION64/*.BIN`) as Standard MIDI Files, and a SoundFont of the song bank.

The game's music player (`GameMusic`, src/main/game_music.cpp) loads the song list
`GAMEMSC.MBK` (`MusMusicBank::load` / `readSongNames`, src/main/mus_music_bank.cpp: a count
line, then one name per line, 8 characters kept); `GameMusic::playSong(n)` makes song n
(`MusMusicBank::createSong`), which loads `<name n>.bin` from `GAMEDATA\\AUDIO\\AUDION64`
(`MusSong::load`, src/main/mus_song.cpp) and starts it with `MusStartSong` (`MusSong::play`).
Songs play with the default sample bank, `GENMIDI.PTR`/`GENMIDI.WBK` (`MusAudioDriver::init`).

Writes a format-1 `<NAME>.mid` per song file: one pass of the song (the channel commands
interpreted as libmus' `player.c`/`player_commands.c` do, _libmus.run), with loopStart/loopEnd
markers where every channel loops with one period; programs are GENMIDI sample numbers (bank
n >> 7, program n & 0x7F), so `GENMIDI.sf2` (every sample of the bank, at its root key) plays
them. `index.tsv`: per song its number in GAMEMSC.MBK, where the game starts it (literal song
numbers passed to `MusicPlayer::play` or stored as the current song, `GameSubContext::currentSong`,
in src/; the computed ones are listed in COMPUTED), header facts and what the MIDI leaves out;
`waves.tsv`: each song's wave table (song wave -> GENMIDI sample).
Format: research/assets/audio.md.
"""
from __future__ import annotations

import csv
import functools
import re
import struct
from pathlib import Path

import _libmus as L
import jamfs
from extract import Result

KIND = "songs"
ORDER = 31
DOC = "songs/<NAME>.mid (libmus songs), GENMIDI.sf2 (the song bank); index.tsv, waves.tsv"

# Song numbers the code computes (src/seg2): where they come from.
COMPUTED = [
    (range(0x26, 0x31), "game_session_frame:GameSession::startLevel (0x26 + random % 11)"),
    (range(0, 9), "game_session_frame:GameSession::update (command 0x29: next of songs 0..8)"),
]


@functools.cache
def song_callers() -> dict[int, list[str]]:
    """Song number -> `file:function` of every literal song number in src/: `->play(n, loop)` on
    the music player and `currentSong = n` (the current song, GameSubContext; not its constructor's 0).
    The level songs come from the level's data (`UiManager::updateIntro`: LevelInfo::pickRandomEntry)."""
    out: dict[int, list[str]] = {}
    pat = re.compile(r"(?:\b(?:gMusicPlayer|music)->play\(\s*|\bcurrentSong\s*=\s*)(0x[0-9A-Fa-f]+|\d+)\b")
    for path in sorted((jamfs.ROOT / "src").rglob("*.cpp")):
        func = None
        for line in path.read_text(errors="replace").splitlines():
            if m := re.match(r"(?:[\w<>]+[\s\*&]+)*?(\w+(?:::~?\w+)*)\s*\([^;]*\)\s*(?:const\s*)?\{\s*(?://.*)?$", line):
                func = m.group(1)
            for n in pat.findall(line):
                if func and "::" in func and func.split("::")[0] == func.split("::")[1]:
                    continue  # a constructor's initial value, not a song started
                site = f"{path.stem}:{func}"
                if site not in out.setdefault(int(n, 0), []):
                    out[int(n, 0)].append(site)
    return out


def midi(d: bytes, title: str) -> tuple[bytes, dict]:
    song = L.song_header(d)
    bk = L.bank(L.SONG_BANK)
    ctx = L.Context(song.waves, True, song.drum_table, bk.by_index)
    master = L.run(d, ctx, song.master, 0, 0, 0)
    chans = [k for k in range(song.channels) if song.data[k]]
    if len(chans) > len(L.MIDI_CHANNEL):
        raise L.SongError(f"{len(chans)} channels with data, MIDI has 16")

    def runall(until: int | None) -> list[L.Track]:
        return [L.run(d, ctx, song.data[k], song.volume[k], song.pbend[k], L.MIDI_CHANNEL[i], until)
                for i, k in enumerate(chans)]

    tracks = runall(None)
    # The master track counts only if it changes something after its start (tempo, markers);
    # one of rests alone does not mark where the music loops.
    timed = any(t > 0 for t, _ in master.tempos) or any(e[0] > 0 for e in master.events
                                                          if e[2][:2] == b"\xFF\x06")
    first = ([master] if timed else []) + tracks
    # Every channel loops on its own (an intro, then an endless loop). With one loop length P
    # for all, the song repeats [L, L + P) from the latest loop start L (after every channel that
    # stops has stopped): play every channel up to L + P and mark that span as the loop.
    periods = {tr.end - tr.loop_start for tr in first if tr.loop_start is not None}
    loop, loop_note = None, ""
    if len(periods) == 1:
        (period,) = periods
        loop = max(tr.loop_start for tr in first if tr.loop_start is not None)
        stops = [tr.end for tr in first if tr.loop_start is None]
        while stops and loop < max(stops):
            loop += period
        if any(tr.end != loop + period for tr in [master] + tracks):
            master = L.run(d, ctx, song.master, 0, 0, 0, loop + period)
            tracks = runall(loop + period)
    elif periods:
        loop_note = "channel loop lengths " + " ".join(map(str, sorted(periods)))
    end = max([master.end] + [tr.end for tr in tracks])
    tempos = sorted(set(master.tempos + [x for tr in tracks for x in tr.tempos]))
    conductor = [(0, 0, L.meta(0x03, title.encode()))]
    if not tempos or tempos[0][0] > 0:
        tempos.insert(0, (0, 120))
    conductor += [L.tempo_event(t, b) for t, b in tempos]
    if loop is not None:
        conductor.append((loop, 2, L.meta(0x06, b"loopStart")))
        conductor.append((end, 2, L.meta(0x06, b"loopEnd")))
    conductor += [e for e in master.events if e[2][:2] == b"\xFF\x06"]
    out = [L.chunk(conductor, end)]
    for k, tr in zip(chans, tracks):
        out.append(L.chunk([(0, -9, L.meta(0x03, f"channel {k}".encode()))] + tr.events, end))
    data = b"MThd" + struct.pack(">IHHH", 6, 1, len(out), L.PPQ) + b"".join(out)
    info = dict(version=song.version, channels=song.channels, used=len(chans), waves=song.waves, ticks=end,
                loop_start=loop, seconds=L.seconds(tempos, end), loop_note=loop_note,
                tempo=list(dict.fromkeys(b for _, b in tempos)),
                notes=sum(tr.notes for tr in first), silent=sum(tr.silent for tr in first),
                clamped=sum(tr.clamped for tr in first), drums=any(tr.drums for tr in tracks),
                unsupported=sorted(set().union(*(tr.unsupported for tr in tracks))),
                samples={k: sorted(tr.samples) for k, tr in zip(chans, tracks)})
    return data, info


@functools.cache
def analyse() -> dict[str, tuple[dict | None, str]]:
    """Song file -> (MIDI info with its bytes under "mid", or None; error), every AUDION64 .BIN."""
    out = {}
    for path in jamfs.by_ext("BIN"):
        if not path.startswith(L.SONG_DIR + "/"):
            continue
        try:
            mid, info = midi(jamfs.read(path), path.rsplit("/", 1)[1][:-4])
            info["mid"] = mid
            out[path] = (info, "")
        except (L.SongError, struct.error, IndexError) as ex:
            out[path] = (None, str(ex))
    return out


def sample_users() -> dict[int, list[str]]:
    """GENMIDI sample -> the songs that play it."""
    out: dict[int, list[str]] = {}
    for path, (info, _) in analyse().items():
        if info:
            for smp in sorted(set().union(*info["samples"].values())):
                out.setdefault(smp, []).append(path.rsplit("/", 1)[1][:-4])
    return out


def extract(out: Path) -> Result:
    r = Result()
    out.mkdir(parents=True, exist_ok=True)
    names = L.song_names()
    callers = song_callers()
    numbers: dict[str, list[int]] = {}
    for n, name in enumerate(names):
        path = jamfs.find(f"{name}.BIN", L.SONG_DIR)
        if path is None:
            r.problems.append(f"GAMEMSC.MBK song {n} {name}: no {name}.BIN in {L.SONG_DIR}")
            continue
        numbers.setdefault(path, []).append(n)
    rows, wrows, nmid = [], [], 0
    for path, (info, err) in analyse().items():
        stem = path.rsplit("/", 1)[1][:-4]
        nums = numbers.get(path, [])
        played = []
        for n in nums:
            played += [f"{n:#x} {site}" for site in callers.get(n, [])]
            played += [f"{n:#x} {why}" for rng, why in COMPUTED if n in rng]
        if not nums:
            played.append("not in GAMEMSC.MBK")
        note = err
        if info:
            (out / f"{stem}.mid").write_bytes(info["mid"])
            nmid += 1
            notes = []
            if info["version"] != 0x215:
                notes.append(f"version {info['version']:#x}")
            if info["loop_note"]:
                notes.append(info["loop_note"])
            if info["unsupported"]:
                notes.append("not converted: " + ", ".join(info["unsupported"]))
            if info["silent"]:
                notes.append(f"{info['silent']} notes above the pitch limit (silent in the game) left out")
            if info["clamped"]:
                notes.append(f"{info['clamped']} repeats of those play at the pitch limit")
            if info["drums"]:
                notes.append("drum map")
            note = "; ".join(notes)
            for w, smp in enumerate(info["waves"]):
                chans = [str(c) for c, used in info["samples"].items() if smp in used]
                wrows.append([stem, w, smp if smp != 0xFFFF else "", " ".join(chans)])
        else:
            r.problems.append(f"{path}: {err}")
        rows.append([" ".join(str(n) for n in nums), " ".join(names[n] for n in nums), path,
                     "; ".join(played) or "no literal caller", f"{len(jamfs.read(path)):X}",
                     info["channels"] if info else "", info["used"] if info else "",
                     len(info["waves"]) if info else "", " ".join(map(str, info["tempo"])) if info else "",
                     info["ticks"] if info else "",
                     info["loop_start"] if info and info["loop_start"] is not None else "",
                     f"{info['seconds']:.1f}" if info else "", info["notes"] if info else "", note,
                     f"{stem}.mid" if info else ""])
    rows.sort(key=lambda row: (int(row[0].split()[0]) if row[0] else 999, row[2]))
    try:
        sf2, probs = L.soundfont(L.bank(L.SONG_BANK), "Paperboy GENMIDI")
        (out / "GENMIDI.sf2").write_bytes(sf2)
        r.problems += probs
    except Exception as ex:  # noqa: BLE001 - reported
        r.problems.append(f"GENMIDI.sf2: {ex}")
    with (out / "index.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["number", "mbk_name", "file", "played", "size", "channels", "channels_used", "waves",
                    "bpm", "ticks", "loop_tick", "seconds", "notes", "note", "midi"])
        w.writerows(rows)
    with (out / "waves.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["song", "song_wave", "genmidi_sample", "channels"])
        w.writerows(wrows)
    r.summary = f"{len(rows)} songs, {nmid} MIDI, GENMIDI.sf2 ({len(L.bank(L.SONG_BANK).samples)} samples)"
    return r
