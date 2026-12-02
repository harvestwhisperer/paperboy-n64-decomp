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

So the game's copy is a slightly different revision of the same source. Not vendored yet (phase 6).
