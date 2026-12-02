# n_audio (`libn_gaudio_sc`): the n_ synthesizer for libmus

Nintendo's "n_audio" synthesizer library, in Software Creations' libmus build (`n_gaudio_sc`,
`N_MICRO`), with its microcode `n_aspMain`. Reference source: libmus's
`lib/n_gaudio_sc/src` (29 objects), compiled with this game's compiler (SN 2.8.1
`cc1n64 -O2 -G0 -DN_MICRO`, `-Iultralib/include/PR -Iultralib/include/compiler/gcc`); its
makefile says `-O3`, but `-O2` is what matches here.

The objects lie inside game code, main `.text` 0xA0B0–0xD254 (`us`), in the order of the source
list (`n_auxbus` ... `n_synthesizer`). 50 of 52 functions are placed; every function compiled from
the reference source matches the ROM exactly except:

- `n_synsetfxtype`: its first function (`n_alSynSetFXtype`, 0x34 bytes at 0xC8E0) differs;
  `n_alReverbSetType` matches.
- `n_synthesizer`: `_n_freePVoice` comes before `_n_collectPVoices`, and `_n_timeToSamples`
  is absent (the object is 0x544 bytes, the reference 0x518).
- `n_env`: all five functions match, but `_pullSubFrame` lies between `n_alEnvmixerPull` and
  `n_alEnvmixerParam`.

So the game's copy is a slightly different revision of the same source. The source is
proprietary, so `src/` is not in this repository: `tools/setup/setup_libmus.py` downloads it and
makes the three changes that reproduce the game's:

- `n_env.c`: `_pullSubFrame` defined before `n_alEnvmixerParam`;
- `n_synsetfxtype.c`: `n_alReverbSetType` is `__inline__`, so `n_alSynSetFXtype` carries its body
  and GCC emits the out-of-line copy after it, at the end of the file;
- `n_synthesizer.c`: `_n_freePVoice` before `_n_collectPVoices`, and `_n_timeToSamplesNoRound`
  `__inline__` (inlined into `_n_timeToSamples`, emitted last; `_n_timeToSamples` was the
  "absent" function).

Built with `-Ilib/n_audio/src -Iultralib/include/PR -Iultralib/include/compiler/gcc -DN_MICRO`,
all 29 objects match the ROM in every section (`tools/lib_syms.py check`). `n_reverb`'s 0xC bytes of
`.data` are `_n_loadOutputBuffer`'s unused statics (`val`, `lastval`, `blob`); nothing addresses
them, so they are placed in link order. `n_synsetfxtype` is followed by 8 junk bytes in `.text`
(`pad/main_8000BD48`).
