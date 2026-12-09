"""libmus sample banks (`.PTR` pointer bank + `.WBK` wave bank): every sample as VADPCM `.aifc` and
decoded `.wav`.

The game loads a bank as a pair from one directory: `MusAudioDriver::init` the song bank
`GENMIDI.PTR`/`.WBK` (src/main/mus_audio_driver.cpp), `MusSoundBank::load(name)` an effect bank's
`<name>.ptr`/`.bfx`/`.wbk` (src/main/mus_sound_bank.cpp; the sound sets of `SfxSet::load` in
AUDIO/AUDION64, the cinema's banks in MOVIES/<movie>/). The pointer bank's layout and the
VADPCM decoding: _vadpcm.py.

Writes per bank `audio/<dir>/<BANK>/<NNN>[_<name>].aifc` (the VADPCM bytes unchanged, with the
codebook and loop, SDK style) and `.wav` (16-bit PCM, `smpl` chunk with root key and loop), and
`index.tsv` (one row per sample) and `banks.tsv` (one per bank). libmus has no per-sample rate: a
sample plays at the output rate (28800 Hz, MusAudioDriver::init) * 2^((note + basenote - 48 +
detune / 100) / 12) (__MusIntRemapPtrBank, __MusIntSetPitch). The files carry the rate the game
plays the sample at: an effect bank's sample at the note its effect plays (19 in every bank:
about 5394 Hz, which the effects' lengths confirm), a GENMIDI sample at c4 (libmus note 48, MIDI
60: 28800 Hz). The `smpl` root key is that note in MIDI (+12).

Names: every effect of every bank plays one sample, effect i -> sample i (checked here), so the
effect names name the samples: a sound set's `GAMEDATA/AUDIO/<set>.SMB` (SfxSet_ReadSmb) for the
AUDION64 banks; for the movie banks the `.MBK` list (the effect names; not read by the game), or
the `.SBK` list's spelling (the source `.pcm` file names; not read either) where it names the same
sample (TITLE.SBK names sample 2 JNKYRDBK, but its data is JNKYRDG1's in TRAILER and INTRO).
GENMIDI has no names. `same_data_as` lists the samples of other banks with the same VADPCM bytes.
Every looped sample is checked: its loop state is the decoded frame at the loop start.
Format: research/assets/audio.md.
"""
from __future__ import annotations

import csv
import re
from pathlib import Path

import _libmus as L
import _vadpcm as vadpcm
import jamfs
import songs
from extract import Result

KIND = "audio"
ORDER = 30
DOC = "audio/<dir>/<BANK>/NNN_<name>.aifc + .wav (libmus VADPCM samples); index.tsv, banks.tsv"

C4 = 48


def _safe(name: str) -> str:
    return re.sub(r"[^A-Za-z0-9_-]", "_", name)


def bank_names(ptr_path: str) -> tuple[dict[int, tuple[str, str]], list[str]]:
    """Sample -> (name, the list it comes from), and notes on the lists that do not line up."""
    bfx = jamfs.find(ptr_path[:-4] + ".BFX")
    notes: list[str] = []
    if not bfx:
        return {}, notes
    fx, effs = L.effects(bfx)
    enames, esrc = L.effect_names(bfx)
    esrc = esrc.rsplit("/", 1)[-1]
    one_to_one = {e.index for e in effs if e.track and e.track.samples == {e.index}}
    if len(one_to_one) != len(effs):
        notes.append(f"{len(effs) - len(one_to_one)} effects do not play sample = effect")
    if enames and len(enames) != fx.components:
        notes.append(f"{esrc}: {len(enames)} names for {fx.components} effects")
    names = {i: (n, esrc) for i, n in enumerate(enames) if i in one_to_one}
    sbk = jamfs.find(ptr_path[:-4] + ".SBK")
    if sbk:
        sname = sbk.rsplit("/", 1)[-1]
        count, _ = L.text_list(jamfs.read(sbk))
        snames = L.sbk_names(jamfs.read(sbk))
        nsamples = len(L.bank(ptr_path).samples)
        differ = []
        for i, n in enumerate(snames):
            if i in names and n.upper() == names[i][0].upper():
                names[i] = (n, sname)
            else:
                differ.append(f"{i} {n} ({names[i][0] if i in names else 'no effect name'})")
        if len(snames) != nsamples:
            notes.append(f"{sname}: {len(snames)} names (count {count}) for {nsamples} samples")
        if differ:
            notes.append(f"{sname} differs from {esrc}: " + ", ".join(differ))
    return names, notes


def users(ptr_path: str) -> dict[int, list[str]]:
    """Sample -> the songs or effects that play it, and the libmus notes they play it at."""
    out: dict[int, list[str]] = {}
    if ptr_path == L.SONG_BANK:
        return songs.sample_users()
    bfx = jamfs.find(ptr_path[:-4] + ".BFX")
    if bfx:
        _, effs = L.effects(bfx)
        for e in effs:
            if e.track:
                for smp in sorted(e.track.samples):
                    out.setdefault(smp, []).append(f"effect {e.index}")
    return out


def played_notes(ptr_path: str) -> dict[int, set[int]]:
    """Sample -> the libmus notes its effects play it at (effect banks only)."""
    out: dict[int, set[int]] = {}
    bfx = jamfs.find(ptr_path[:-4] + ".BFX")
    if bfx and ptr_path != L.SONG_BANK:
        for e in L.effects(bfx)[1]:
            if e.track:
                for smp, ks in e.track.keys.items():
                    out.setdefault(smp, set()).update(ks)
    return out


def extract(out: Path) -> Result:
    r = Result()
    rows, brows = [], []
    nwav = 0
    dupes: dict[bytes, list[tuple[str, int]]] = {}
    for ptr_path in jamfs.by_ext("PTR"):
        try:
            for s in L.bank(ptr_path).samples:
                dupes.setdefault(s.adpcm, []).append((ptr_path[len("GAMEDATA/"):-4], s.index))
        except (vadpcm.BankError, FileNotFoundError, ValueError):
            pass
    for ptr_path in jamfs.by_ext("PTR"):
        rel = ptr_path[len("GAMEDATA/"):-4]
        try:
            bk = L.bank(ptr_path)
        except (vadpcm.BankError, FileNotFoundError, ValueError) as ex:
            r.problems.append(f"{ptr_path}: {ex}")
            continue
        names, notes = bank_names(ptr_path)
        used = users(ptr_path)
        notes_by = played_notes(ptr_path)
        bdir = out / rel
        bdir.mkdir(parents=True, exist_ok=True)
        end = 0
        rates = set()
        for s in bk.samples:
            name, src = names.get(s.index, ("", ""))
            stem = f"{s.index:03d}" + (f"_{_safe(name)}" if name else "")
            ks = notes_by.get(s.index, set())
            note = min(ks) if ks else C4
            rate = round(L.note_rate(s, note))
            rates.add(rate)
            vadpcm.write_aifc(bdir / f"{stem}.aifc", s, rate)
            remark = []
            if len(ks) > 1:
                remark.append("played at notes " + " ".join(map(str, sorted(ks))))
            try:
                pcm = vadpcm.decode(s.adpcm, s.book)
                if len(pcm) != len(s.adpcm) // 9 * 16:
                    raise vadpcm.BankError(f"decoded {len(pcm)} samples, expected {len(s.adpcm) // 9 * 16}")
                if s.loop and not s.loop.start < s.loop.end <= len(pcm):
                    raise vadpcm.BankError(f"loop {s.loop.start}..{s.loop.end} outside {len(pcm)} samples")
                # the loop's decoder state is the decoded frame holding the loop start
                if s.loop and pcm[s.loop.start & ~15:(s.loop.start & ~15) + 16] != s.loop.state:
                    raise vadpcm.BankError("decoded frame at the loop start differs from the loop state")
                vadpcm.write_wav(bdir / f"{stem}.wav", pcm, rate, s.loop, note + L.NOTE_SHIFT)
                nwav += 1
            except vadpcm.BankError as ex:
                remark.append(str(ex))
                r.problems.append(f"{ptr_path} sample {s.index}: {ex}")
            if s.length % 9:
                remark.append(f"{s.length % 9} trailing bytes")
            if s.index not in used:
                remark.append("no song or effect plays it")
            end = max(end, s.base + s.length)
            lp = s.loop
            frames = s.length // 9 * 16
            same = [f"{b}:{i}" for b, i in dupes.get(s.adpcm, []) if (b, i) != (rel, s.index)]
            rows.append([rel, s.index, name, src, " ".join(same), f"{s.base:X}", f"{s.length:X}", frames,
                         f"{frames / rate:.3f}", rate, note, s.book.order, s.book.npredictors,
                         lp.start if lp else "", lp.end if lp else "",
                         ("forever" if lp.count == 0xFFFFFFFF else lp.count) if lp else "",
                         s.basenote, L.s8(s.detune), " ".join(used.get(s.index, [])), "; ".join(remark),
                         f"{rel}/{stem}.aifc", f"{rel}/{stem}.wav"])
        tail = len(bk.wbk) - ((end + 15) & ~15)
        bfx = jamfs.find(ptr_path[:-4] + ".BFX")
        srcs = sorted({v[1] for v in names.values()})
        brows.append([rel, ptr_path, bk.wbk_path, len(bk.samples), sum(1 for s in bk.samples if s.loop),
                      f"{len(bk.wbk):X}", f"{max(0, tail):X}", bfx or "", " ".join(srcs),
                      " ".join(map(str, sorted(rates))),
                      "; ".join(notes)])
    with (out / "index.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["bank", "sample", "name", "name_from", "same_data_as", "wave_offset", "bytes", "frames", "seconds", "rate",
                    "note", "order", "predictors", "loop_start", "loop_end", "loop_count", "basenote",
                    "detune_cents", "used_by", "note_text", "aifc", "wav"])
        w.writerows(rows)
    with (out / "banks.tsv").open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["bank", "ptr", "wbk", "samples", "looped", "wbk_bytes", "bytes_after_last_sample",
                    "effect_bank", "names_from", "rates", "note"])
        w.writerows(brows)
    r.summary = f"{len(brows)} banks, {len(rows)} samples, {nwav} WAV"
    return r
