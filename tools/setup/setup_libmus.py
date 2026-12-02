#!/usr/bin/env python3
"""Install the source of libmus and n_audio into lib/libmus/src/ and lib/n_audio/src/ (gitignored).

    tools/setup/setup_libmus.py          download it from n64sdkmod
    tools/setup/setup_libmus.py DIR      take it from DIR instead: an n64sdkmod checkout, or the
                                         `lib` folder of libmus 3.14

libmus (Software Creations) and n_audio (Silicon Graphics) are proprietary, so this repository does
not include them.
https://github.com/ModernN64SDKArchives/n64sdkmod has the source with a few changes, which are
undone here: every file must then have the sha256 of libmus 3.14's (line endings ignored). Last
come the changes of Paperboy's older revision (lib/libmus/README.md).
"""
from __future__ import annotations

import hashlib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COMMIT = "d27d200a34b5b4f6dcde092153fdc67157b8a8ae"
URL = f"https://raw.githubusercontent.com/ModernN64SDKArchives/n64sdkmod/{COMMIT}/"

LIBS = {  # sdkmod, sdk: its folder in n64sdkmod and in 3.14; files: first 16 digits of the 3.14 sha256
    "libmus": dict(sdkmod="packages/libmus/usr/src/PR/libsrc/libmus", sdk="lib-src",
                   include=("libmus.h", "libmus_data.h"), files={
        "aud_dma.c":          "847a4e7fc728a349",
        "aud_dma.h":          "87c309489a18392f",
        "aud_samples.c":      "67dceb08e30b8bec",
        "aud_samples.h":      "3cad06829ee17a92",
        "aud_sched.c":        "a8e735a8da378c47",
        "aud_sched.h":        "295ec7951b949b4b",
        "aud_thread.c":       "580e87a078345f50",
        "aud_thread.h":       "87cac2e68c8a9720",
        "lib_memory.c":       "f7765e011d3c2416",
        "lib_memory.h":       "68d4511cc6a5fc2e",
        "libmus.h":           "2f33d2f7bb2a24f8",
        "libmus_config.h":    "5c028293bec62c37",
        "libmus_data.h":      "3be46f7bfb00800e",
        "n_abi.h":            "13fa573f735812f4",
        "n_libaudio_sc.h":    "fb52827eea1e056c",
        "n_libaudio_sn_sc.h": "507afabcb13b508d",
        "n_synthInternals.h": "a936916220ecbfa7",
        "player.c":           "62ae0870211716a9",
        "player.h":           "c8c510621626a863",
        "player_api.c":       "ff6cc150374b1b0d",
        "player_commands.c":  "d9d694d288749ecc",
        "player_fifo.c":      "ce2fed05be39a40d",
        "player_fifo.h":      "fd4208f184e374b6",
        "player_fx.c":        "293d42fc3e565702",
        "player_fx.h":        "64e37bd1bc451e3f",
        "synthInternals.h":   "231aa55af4108633",
    }),
    "n_audio": dict(sdkmod="packages/libnaudio/usr/src/PR/libsrc/n_audio_sc", sdk="n_gaudio_sc/src",
                    include=("n_libaudio_sc.h", "n_libaudio_sn_sc.h"), files={
        "n_abi.h":                "13fa573f735812f4",
        "n_auxbus.c":             "9512450a5cb9ba8c",
        "n_drvrNew.c":            "29518c98e2bc0d27",
        "n_env.c":                "6bb1cf80247c5f96",
        "n_env_add01.c":          "bd53927d28c99fcf",
        "n_libaudio_sc.h":        "fb52827eea1e056c",
        "n_libaudio_sn_sc.h":     "507afabcb13b508d",
        "n_load.c":               "6efd7b0012de73cc",
        "n_load_add01.c":         "f0788cc0f6a78e5c",
        "n_load_add02.c":         "a600e268916da647",
        "n_mainbus.c":            "9f3e374d0a8ba927",
        "n_resample.c":           "9b19869f5c510235",
        "n_resample_add01.c":     "251e468606e006e8",
        "n_reverb.c":             "f7526d63c16e26c1",
        "n_reverb_add01.c":       "10a6e09bad81bbc1",
        "n_reverb_add02.c":       "d2373df90c65cc5f",
        "n_reverb_add03.c":       "2761ea88dd5164f5",
        "n_reverb_add04.c":       "8c3cba85ca32afb9",
        "n_save.c":               "f31613aae880fccc",
        "n_save_add01.c":         "fd14276229e77026",
        "n_sl.c":                 "51f95951cdc5981b",
        "n_synaddplayer.c":       "1adc291ebb1cb2c5",
        "n_synallocfx.c":         "ba28aa0d71d32cf5",
        "n_synallocvoice.c":      "dfec17bc96d99660",
        "n_syndelete.c":          "9f64673ae5c0e36c",
        "n_synfreefx.c":          "a9cd13af7b5a2dce",
        "n_synfreevoice.c":       "48d214be5830bfdb",
        "n_syngetfxref.c":        "354817deb91af98a",
        "n_syngetpriority.c":     "16105a22894a4567",
        "n_synremoveplayer.c":    "df6250788e78d771",
        "n_synsetfxmix.c":        "c3751b25ba14e5da",
        "n_synsetfxparam.c":      "0425a9aa98aebb45",
        "n_synsetfxtype.c":       "99b3a143cec09779",
        "n_synsetpan.c":          "e364194e2663e29f",
        "n_synsetpitch.c":        "3013f26aac3afada",
        "n_synsetpriority.c":     "5bfca7ac79bc5080",
        "n_synsetvol.c":          "b53f45d665512219",
        "n_synstartvoice.c":      "06a4a3947aa11285",
        "n_synstartvoiceparam.c": "0dc7b2347c45304f",
        "n_synstopvoice.c":       "16db2645c7acf279",
        "n_synthInternals.h":     "a936916220ecbfa7",
        "n_synthesizer.c":        "f27f70faefb643cb",
        "synthInternals.h":       "231aa55af4108633",
    }),
}
# the #includes n64sdkmod dropped: file -> (line, text)
DROPPED = {
    "n_drvrNew.c": (22, b"#include <stdio.h>\n"),
    "n_env.c": (21, b"#include <stdio.h>\n#include <math.h>\n"),
    "n_resample.c": (22, b"#include <stdio.h>\n"),
    "n_reverb.c": (24, b"#include <stdio.h>\n"),
}


def digest(text: bytes) -> str:
    return hashlib.sha256(text).hexdigest()[:16]


def sdkmod_path(lib: dict, name: str) -> str:
    """Where n64sdkmod keeps the file: the .c files others #include are .inc.c in a subfolder."""
    if name in lib["include"]:
        return f"{lib['sdkmod']}/include/{name}"
    if re.fullmatch(r"player_(api|commands|fifo)\.c", name):
        return f"{lib['sdkmod']}/src/playerinc/{name[:-2]}.inc.c"
    if re.fullmatch(r"n_\w+_add\d+\.c", name):
        return f"{lib['sdkmod']}/src/inc/{name[:-2]}.inc.c"
    return f"{lib['sdkmod']}/src/{name}"


def undo_sdkmod(name: str, text: bytes) -> bytes:
    """n64sdkmod's text -> 3.14's."""
    text = re.sub(rb'#include "(?:playerinc|inc)/(\w+)\.inc\.c"', rb'#include "\1.c"', text)
    if name == "player.c":  # "3.141": a release-mode option, a comment and an envelope fix
        text = text.replace(b"Version 3.141", b"Version 3.14")
        text = re.sub(rb"#ifdef _FX_FULL_RELEASE_MODE\n.*?#endif\n", b"", text, flags=re.S)
        text = text.replace(b"cp->env_count--; */", b"cp->env_count--; *.")
        text = text.replace(b">>8)*cp->env_speed_calc)>>10) - cp->env_attack_speed;",
                            b">>8) - cp->env_attack_speed)*cp->env_speed_calc)>>10;")
    elif name == "aud_samples.c":
        text = re.sub(rb"#ifdef SUPPORT_NAUDIO\n(static u32 frame_samples_max;\n)#endif\n", rb"\1", text)
    elif name == "aud_thread.c":
        text = re.sub(rb"(#define EXTRA_SAMPLES_N +)20", rb"\g<1>15", text)
    elif name in DROPPED:
        line, dropped = DROPPED[name]
        lines = text.splitlines(keepends=True)
        text = b"".join([*lines[:line], dropped, *lines[line:]])
    return text


def move(text: bytes, start: bytes, before: bytes) -> bytes:
    """Move the function that starts with `start` to just before `before`."""
    a = text.index(start)
    b = text.index(b"\n}\n", a) + 3
    func, rest = text[a:b], text[:a] + text[b + 1:]  # and the blank line after it
    at = rest.index(before)
    return rest[:at] + func + b"\n" + rest[at:]


def game_edits(name: str, text: bytes) -> bytes:
    """3.14's text -> the revision the game has."""
    if name == "player.c":
        # 98.12.15 undone: velocities go straight into the channel, a rest's too
        a = text.index(b"/* modified 98.12.15")
        a, b = text.index(b"u8 vel", a), text.index(b"if(note != REST)", a)
        block = re.sub(rb"\bvel\b", b"cp->velocity", text[a:b].replace(b"u8 vel", b"vel", 1)).rstrip()
        text = text[:a] + block + text[text.index(b";", b) + 1:]
        # 99.01.29 undone: the env_count countdown is back
        text = re.sub(rb"/\* (cp->env_count--;) \*\.\n( *)/\* (if\(!cp->env_count\)) \*/", rb"\1\n\2\3", text)
    elif name == "aud_dma.c":  # 99.01.12 (v3.13) undone: a buffer hit leaves keep_count alone
        text = re.sub(rb"\n[^\n]*modification 99\.01\.12[^\n]*\n[^\n]*keep_count[^\n]*", b"", text)
    elif name == "n_env.c":  # n_alEnvmixerParam follows _pullSubFrame
        text = move(text, b"s32\n  n_alEnvmixerParam(", b"#ifndef N_MICRO\n#define EXP_MASK")
    elif name == "n_synsetfxtype.c":
        text = text.replace(b"\nALFxRef n_alReverbSetType(", b"\n__inline__ ALFxRef n_alReverbSetType(", 1)
    elif name == "n_synthesizer.c":  # _n_freePVoice comes before _n_collectPVoices
        text = move(text, b"void _n_freePVoice(", b"void _n_collectPVoices(")
        text = text.replace(b"\ns32 _n_timeToSamplesNoRound(", b"\n__inline__ s32 _n_timeToSamplesNoRound(", 1)
    return text


def download(dst: Path) -> None:
    config = "".join(f'url = "{URL}{path}"\noutput = "{dst}/{path}"\n'
                     for lib in LIBS.values() for path in (sdkmod_path(lib, n) for n in lib["files"]))
    r = subprocess.run(["curl", "-fsSL", "--create-dirs", "--retry", "3", "--max-time", "60",
                        "--parallel", "-K", "-"], input=config, text=True)
    if r.returncode:
        sys.exit(f"error: the download from {URL} failed; see --help for using a local copy")


def install(src: Path) -> None:
    out = {}
    for key, lib in LIBS.items():
        sdk = (src / lib["sdk"]).is_dir()
        for name, want in lib["files"].items():
            path = src / (f"{lib['sdk']}/{name}" if sdk else sdkmod_path(lib, name))
            if not path.is_file():
                sys.exit(f"error: {path} is missing")
            text = path.read_bytes().replace(b"\r\n", b"\n")
            if digest(text) != want:
                text = undo_sdkmod(name, text)
            if digest(text) != want:
                sys.exit(f"error: {path} is not the file of libmus 3.14 or n64sdkmod")
            out[ROOT / f"lib/{key}/src" / name] = game_edits(name, text)
    for path, text in out.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(text)
    print(f"installed {len(out)} files in {', '.join(f'lib/{k}/src' for k in LIBS)}")


def main() -> int:
    if len(sys.argv) > 2 or sys.argv[1:2] in (["-h"], ["--help"]):
        sys.exit(__doc__)
    if len(sys.argv) == 2:
        install(Path(sys.argv[1]))
        return 0
    with tempfile.TemporaryDirectory() as tmp:
        download(Path(tmp))
        install(Path(tmp))
    return 0


if __name__ == "__main__":
    sys.exit(main())
