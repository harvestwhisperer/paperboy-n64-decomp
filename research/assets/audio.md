# Audio formats (assets pass 1, worker A)

The format sections are in `docs/resources.md` ("Audio"); this file keeps the
proposals and open questions of assets pass 1.

## Proposals (not made)

Code (src/include/atlas):
- Sound id constants: an `include/ids/sounds.h` with `S_HIT1 = 0xA1` .. `S_LGJUMP = 0xE7` (the
  `gObbKeywords` names) and the UI ids 0xE8..0x106, so `playSound(0xDE)` reads
  `playSound(S_THROW)`; and `include/ids/songs.h` with the 57 GAMEMSC numbers (`SONG_MAINUI =
  0x1C`, `SONG_WINBOSS9 = 0x37`, ...), for `MusicPlayer::play`.
- `GameSubContext::currentSong` -> `currentSong` (song number; `MusicPlayer::play` argument),
  `unkE4` -> `levelIndex` (indexes `gLevelSoundSetsA/B`; the level worker may have a better name).
- `MusMusicBank`: `unk0` -> `songCount`, `unk10` -> `songNames` (8 chars each), `unk14` -> `songs`.
  `GameMusic`: `unk78` -> `isOpen`, `unk7C` -> `musicBank`, `unk80` -> `song`.
- `SfxSound::flag` -> `atPlayer`; `SfxSet::flags` -> `loops`.
- `UiCmd_PlayMainUiMusic/1D/1E` -> `UiCmd_PlayMainUiMusic`/`UiCmd_PlayTallyMusic`/
  `UiCmd_PlayCreditsMusic` (tentative, from the GAMEMSC names).
- Comments: smb_reader's 0x29/0x2A are one-shot/loop; `SfxBank_ReadSrb` fills the bank from the
  last index; `Name8_ToBaseName` only tests the first character for '.' (it never advances
  `dst`), so it truncates nothing in practice.

Shared files:
- `tools/assets/files.py`: SBK's reader is none (unread); MBK's is `MusMusicBank (.mbk)` for
  GAMEMSC only (movie MBKs unread); PTR/WBK are also read by `MusAudioDriver::init` (GENMIDI).
- `docs/resources.md`: the sections above (WBK, PTR, BIN, BFX, SMB, SPB, SRB, MBK, SBK, the
  layers and the id chain). `docs/assets.md`: rows for the `audio`, `songs`, `sfx` kinds.
- `tokens.py`: nothing; SMB/SPB/SRB round-trip with the new names (268/268).

## Open questions

- SPB `Ignored` (0x2B with 0x2C/0x2D/0x2E): unread by this game; a field of the authoring tool.
- The per-level songs: which LDB/level field `LevelInfo::pickRandomEntry` reads (level worker).
- Which object descriptions name which SRB (the description's +0x10 sound name; OCB/ODB work).
