# Audio formats (assets pass 1, worker A)

Files: WBK (22), PTR (22), BIN (57), BFX (21), SBK (8), MBK (8), SMB (14), SRB (253), SPB (1).
The first six are Software Creations' libmus data (big-endian, raw N64 structures); SMB, SPB and
SRB are token files (`GolBinParser`); SBK and MBK are CR LF text lists. The game links
libmus 3.14 (with three dated changes reverted, built `SUPPORT_NAUDIO`; `lib/libmus/README.md`).

Converters (`tools/assets/`): `audio` (samples), `songs` (BIN -> MIDI, SoundFont), `sfx` (BFX,
SMB, SPB, SRB); helpers `_vadpcm.py` (banks, decoder, AIFC/WAV), `_libmus.py` (headers, channel
interpreter, MIDI, SoundFont, the name lists). Keyword tables: `keywords/SMB.tsv`, `SPB.tsv`,
`SRB.tsv`.

## The layers

| Layer | Code (src/main unless noted) | Files |
|---|---|---|
| libmus driver | `MusAudioDriver::init`: `genmidi.ptr` into RAM, `genmidi.wbk` left in ROM (`RomFile_GetRomAddress`), `MusInitialize` (output 0x7080 = 28800 Hz, up to 20 channels) | `AUDIO/GENMIDI.PTR/.WBK` |
| music | `GameMusic::open` loads the list `GAMEMSC` (`MusMusicBank::load`, `readSongNames`); `GameMusic::playSong(n)` -> `MusMusicBank::createSong(n)` -> `MusSong::load("<name n>.bin")`, `MusStartSong`; `MusicPlayer::play(n, loop)` is the game's entry | `AUDIO/AUDION64/GAMEMSC.MBK`, `*.BIN` |
| effect banks | `MusSoundBank::load(name)`: `<name>.ptr` (RAM), `<name>.bfx` (RAM; `MusFxBankInitialize`, `MusFxBankSetPtrBank`), `<name>.wbk` (ROM) | `AUDIO/AUDION64/<set>.*`, `MOVIES/<m>/<bank>.*` |
| sound sets | `SfxSet::load(name, slot)`: the bank from `GAMEDATA\AUDIO\AUDION64`, the effect names from `GAMEDATA\AUDIO\<name>.SMB` (`SfxSet_ReadSmb`); `SfxSetTable` holds three; `SoundFrontEnd::start` loads "General", then `gLevelSoundSetsA/B[level]` or "ui" | `AUDIO/*.SMB` |
| named sounds | `SfxRegistry_ReadSpb("game")` (`SoundFrontEnd::start` -> `SfxPlayer::loadSounds`): `SfxSound` entries in `gSfxRegistry` | `AUDIO/GAME.SPB` |
| object sound banks | `SfxBank_ReadSrb(name)` via `SfxBankList::get` (`SfxHandle::open`, `GameObject::openSounds`: the object description's sound name at +0x10, else its own name) | `AUDIO/*.SRB` |
| cinema | `CinemaScene::loadSoundBanks`: a `MusSoundBank` per name in the `.CEB` list (`boss1`, `intro`, `hvsintro`, `title`, `end`, ...), played by `CinemaSound` (effect index) | `MOVIES/<m>/<bank>.PTR/.BFX/.WBK` |

A game sound id (0xA1..0x106) is what scripts (`ScriptedObject`: OBB keywords 0xA1..0x106) and
code (`GameObject::playSound(id)`) play: the object's SRB maps `id - 0xA1` to an SPB sound name,
the SPB sound picks one of its variants in turn (`SfxBank::find`, `gSfxVariantCounter`), the
variant names an effect of a loaded set (`set << 16 | index`), and `SfxPlayer::play` starts that
effect of that set's bank on a `MusSoundSource`.

## WBK: wave bank ("N64 WaveTables")

- Loaded by `MusAudioDriver::init` (GENMIDI) and `MusSoundBank::load` (`<name>.wbk`); the game
  passes its ROM address to `MusPtrBankInitialize(ptr, wbk)`, so sample offsets are from the
  file start.
- Layout: 16 bytes `N64 WaveTables ` + NUL, then the samples' VADPCM data (9-byte frames, 16
  samples each), each starting on a 16-byte boundary (zero padding), in sample order, ending
  with the last sample (no tail). No other header: the PTR describes everything.
- 22 files: GENMIDI (952,188 bytes, 159 samples), 14 sound sets in AUDION64, 7 movie banks.
- Converter `audio`: per sample `<NNN>[_<name>].aifc` (the VADPCM bytes unchanged, SDK AIFC with
  `VADPCMCODES`/`VADPCMLOOPS`) and `.wav` (decoded; `smpl` chunk with root key and loop);
  `index.tsv`, `banks.tsv`. All 697 samples decode; every looped sample's stored loop state
  equals the decoded frame holding the loop start (167 loops): the decoder is exact.

## PTR: pointer bank ("N64 PtrTablesV2")

- Loaded into RAM with its WBK (above); `__MusIntRemapPtrBank` (lib/libmus/src/player.c) turns
  the offsets into pointers.
- Layout (`ptr_bank_t`, big-endian, offsets from the file start):

| Offset | Field |
|---|---|
| 0x00 | `N64 PtrTablesV2` + NUL |
| 0x10 | flags (0; bit 31 set once remapped) |
| 0x14 | wbk_name[12] (empty, "currently unused") |
| 0x20 | count |
| 0x24 | offset of `basenote` u8[count] (0, except 4 GENMIDI samples: 250, 4, 1, 255) |
| 0x28 | offset of `detune` (4 bytes per sample; byte 0 = signed cents, the rest 0; libmus rewrites it as the float detune/100 + (s8)(basenote - 48)) |
| 0x2C | offset of `wave_list` u32[count]: offset of each sample's `ALWaveTable` |
| 0x30.. | per sample: `ALWaveTable` (base in the WBK, len, type 0 = ADPCM, flags 0, loop offset or 0, book offset), its `ALADPCMBook` (order, npredictors, s16 book[npred][order][8]: order 2 and 4 predictors in all 697) and `ALADPCMloop` (start, end, count 0xFFFFFFFF = forever, s16 state[16]) |
| end | wave_list, basenote, detune arrays |

- Rate: libmus has no per-sample rate. Note n of a sample plays at 28800 * 2^((n + basenote - 48
  + detune/100) / 12) Hz (`__MusIntSetPitch`). Every effect plays its sample at note 19
  (GENERAL effect 231 at 20): 5394 Hz (5715 Hz). That is low, but the effects' note lengths
  (ticks at 96 per second) match the samples' durations at that rate (median ratio 0.97 over
  GENERAL), so it is what the game plays. GENMIDI samples have detunes of -40..+52 cents and four
  have other base notes; at c4 (note 48) most play at about 28800 Hz (19980..36307 Hz). The converter writes each file at that rate (effect
  banks: the effect's note; GENMIDI: c4) with the `smpl` root key = that note + 12.
- Names: every effect plays one sample, effect i -> sample i, in all 21 BFX banks (checked by
  the converter), so the effect names name the samples (below). GENMIDI's 159 samples have no
  names; 43 are played by no song.
- Same data: 35 sample payloads occur at 79 places (`same_data_as` column), e.g. UFOHUM1 in ALIEN/MISC/TRAILER/END, DOGBARK3 in GENERAL/INTRO/TITLE.

## BIN: song (`song_t`)

- Loaded by `MusSong::load(name)` (`<name>.bin`, name cut to 8, from `GAMEDATA\AUDIO\AUDION64`,
  `GameMusic::playSong`), started by `MusSong::play` (`MusStartSong`), tempo by
  `MusSong::setTempo` (`MusHandleSetTempo`, from `MusicPlayer::applyTempo`).
- Layout: as libmus 3.14 (`_libmus.py` docstring): version 0x215 (all 57), channel count (4..14),
  wave count, data/volume/pitch-bend lists, envelope, drum and wave tables (wave -> GENMIDI
  sample), master track. Channel data: commands 0x80..0xAC (`player_commands.c` jumptable) and
  notes.
- Song numbers: index in `GAMEMSC.MBK` (57 names, 8 characters kept). All 57 BIN files are in
  the list. Songs 0..27 are per level (`STTutor`, `STBasic`, ... `FTThree`; level songs come
  from the level's data, `UiManager::updateIntro` -> `LevelInfo::pickRandomEntry`); literal
  numbers in code: 0x1C MainUI, 0x1D Tally, 0x1E Credits (`UiCmd_PlayMusic1C..1E`), 0x1F
  APBTheme and 0x35 HvsIntro (`CinemaState::update`), 0x20..0x23 Boss1/Boss2/Boss3/End
  (`CinemaState::playEndingMusic`), 0x24 Map, 0x2A Fill05 (`GameSession::update`), 0x25 News
  (`LevelSign::select`), 0x32 LoseLev, 0x33 WinLev, 0x37 WinBoss9 (`Player::playSound`, events
  S_ENDBAD/S_ENDGOOD), 0x38 News2 (`UiTitleScreen::advance`); computed: 0x26 + random % 11 =
  Fill01..Fill11 (`GameSession::startLevel`), and a debug command (0x29 in
  `GameSession::update`) stepping through songs 0..8. No literal or computed caller: Fill12,
  321, WinBoss (a 9-channel arrangement of WinBoss9's 593-tick tune, which `Player::playSound`
  plays), and the level songs 9..27
  (from level data).
- Converter `songs`: `<NAME>.mid` (format 1, one pass, loopStart/loopEnd where all channels share
  a loop period; programs = GENMIDI sample numbers), `GENMIDI.sf2` (every sample at its root key,
  looped as the bank says; no ADSR), `index.tsv`, `waves.tsv`. 57/57 convert. Left out (listed
  per song): vibrato (`Fvibup`/`Fvibdown`), portamento, `Fdistort`, `Fsweep`; FTTwo has one note
  above libmus' pitch limit (silent in the game).

## BFX: effect bank (`fx_header_t`)

- Loaded by `MusSoundBank::load` (`MusFxBankInitialize`, `MusFxBankSetPtrBank` with the
  same-named PTR, `MusFxBankNumberOfEffects`); `MusSoundVoice::start` plays effect n
  (`MusFxBankSetSingle`, `MusPtrBankSetSingle`, `MusStartEffect2`, then frequency offset from
  `gSemitoneTable[pitch * 1024]`, volume, pan).
- Layout: +00 number_of_components, +04 number_of_effects (equal in all 21), +08 num_waves,
  +0C flags (0), +10 ptr_addr (0), +14 wave_table offset, +18 `fx_t effects[]` = {fxdata offset,
  priority (100 in all 538)}, then the streams and the u16 wave table (identity, except GRAVE:
  30 entries, 0..14 twice).
- Every effect stream has one shape: `Fwave i`, `Fdefa 1 127 1 127 1 127 16` (envelope: speed 1,
  init 127, attack 1, peak 127, decay 1, sustain 127, release 16), `Fpan 127`, `Fvolume 127`,
  one note (19; GENERAL 231: 20) with its length in ticks, `Fstop`. Looping is the game's
  (`SfxVoice::update` restarts a set's loop effect), not libmus'.
- 21 files: 14 sound sets (AUDION64) and 7 movie banks.
- Converter `sfx`: `<dir>/<BANK>.json` per bank: per effect name, loop flag (SMB), priority,
  wave/sample, envelope, pan, volume, note, ticks, seconds, the command stream as text;
  `index.tsv` one row per effect. No per-effect MIDI: each effect is one note of one sample, so
  the sample's WAV (at the effect's rate) is the effect.

## SMB: a sound set's effect names (token file)

- Read by `SfxSet_ReadSmb(name, slot)` (smb_reader.cpp), from `SfxSet::load` with the current
  directory `GAMEDATA\AUDIO`. 14 files, one per set; every set is used (General, ui, and the 12
  level sets of `gLevelSoundSetsA/B`).
- Grammar: `EffectNames [ n ] { (Effect "NAME" (OneShot | Loop)) * n }`. Entry i names effect i
  of the set's BFX (counts equal in all 14); the name is cut at '.' to 8 (`Name8_Copy`); `Loop`
  (0x2A) sets `SfxSet::flags[i]`, which `SfxVoice::assign` copies to `SfxVoice::loop`
  (restarted when it ends); 0x29 is 0 (any other token too).
- Keywords: 4/4 named (`keywords/SMB.tsv`, tentative). 50 loop effects (GENERAL 23: engines,
  ground rumbles, sirens; UI: RDIOKNB4, VOLTEST).

## SPB: the named sounds (token file)

- Read by `SfxRegistry_ReadSpb("game")` (spb_reader.cpp; `SfxRegistry::loadTable`,
  `SfxPlayer::loadSounds`, `SoundFrontEnd::start`), after the sets are loaded. One file.
- Grammar: `SoundTable [ n ] { (Sound "NAME" [ m ] { { variant } * m }) * n }`; a variant is a
  run of `Effect "NAME"` (0x29), `AtPlayer` (0x2A), `Ignored <IgnoredA|IgnoredB|IgnoredC>`
  (0x2B and the token after it, skipped), and `Volume <int>` (0x2F, percent, last). Other tokens
  in a variant are ignored (the reader's switch). An empty sound name continues the previous
  sound. Each variant whose effect is in a loaded set becomes an `SfxSound` (`SfxRegistry::add`:
  a second sound of a name becomes a variant of the first): effect = set << 16 | index, volume
  = (u8)volume / 100, flag = AtPlayer.
- `AtPlayer`: `SfxVoice::update` places the source at `gPlayer`'s position instead of the
  sounding object's (125 variants: UI, the paperboy's own sounds, bosses).
- `Ignored` (0x2B) is read and dropped; its value is 0x2C (116 variants), 0x2D (14: CARHIT,
  PBOYGRND, THROWHI, SCREAM1-4, FLOWRPT2/4, WINDOW2-4, TRCKIDLE, MCHLTNG3) or 0x2E (2: BEAR1,
  BEAR5). Meaning unknown (a priority or a distance class would fit).
- 452 sound blocks, 301 distinct names. 7 variants name effects that are in no set (KITTY1,
  MRSSHIT, FISHLINE, WTCHHIT, CNSTWKR1, MLKBTTL3, MLKBTTL2): the game drops them.
- Keywords: 9/9 named (`keywords/SPB.tsv`, tentative).
- Converter `sfx`: `GAME.SPB.json` (sounds in file order, each variant with the sets holding
  its effect, `set:index`).

## SRB: an object's sound bank (token file)

- Read by `SfxBank_ReadSrb(name, bank)` (srb_reader.cpp) from `GAMEDATA\AUDIO\<name>.SRB` if
  it exists (`SfxBankList::get`/`load`, from `SfxHandle::open`: `GameObject::openSounds` passes
  the object description's sound name, else the description's own name). 253 files (object
  names: `AADOG`, `SCPBOY`, `UI`, ...).
- Grammar: `SoundBank [ n ] { (<id keyword> "sound") * n }`. The keyword is 0x29 + id; the
  entries fill the bank from the last index down. The sound name is looked up in the registry
  (`SfxRegistry::findInSet`, the bank name unused; case-insensitive). The cheats `SCREAM` and
  `THUNK` (`gCheatCodes`) replace the sounds of ids 0 and 1 with "SCREAM" / "METALBIG".
- Ids: `GameObject::playSound(id)` plays bank id `id - 0xA1`; the OBB interpreter plays ids
  0xA1..0x106 (`ScriptedObject`, keyword = id). `gObbKeywords` names 0xA1..0xE7 (`S_Hit1` ..
  `S_LGJUMP`, plus `S_QUIET`/`S_QUIET_LOOPS` 0x9F/0xA0 which stop sounds), so SRB keyword
  0x29 + k is the game's own name of id 0xA1 + k: 71 names `confirmed`. Ids 0xE8..0x106 (SRB
  0x70..0x8E) have no name in the table; they are the UI's and the paperboy's (code plays them
  with literals: 0xEA..0xFF, 0x104 in ui_*, menu_*, route_map, tutorial; `UI.SRB` holds most):
  named `Sound_<id>` placeholders (31, tentative). Most used: S_Hit2 (207 files), S_Hit1 (204),
  S_Occ (44), S_Warn (41).
- 781 entries; 13 name no SPB sound (UI: ctrlrmap, dlvrperc, english, german, highscor,
  scortaly, wmlvlsel; SCPBOY/SCPGIRL: pbdie; ZAMNKY: zaorgno; ...): those ids play nothing.
- Keywords: 103/103 values used named (1 header + 102 ids; 71 confirmed).
- Converter `sfx`: `srb/<NAME>.json` (entries with id, game id, keyword, sound, its variants
  resolved) and `srb.tsv` (one row per entry: effects as `name@set:index`).

## MBK: text list

- `AUDIO/AUDION64/GAMEMSC.MBK` is the song list (`MusMusicBank::readSongNames`: `atoi` of the
  first line, then one line per song, `GolStream::read` line reads, 8 characters kept): 57
  songs.
- The seven `MOVIES/<m>/<bank>.MBK` have the same shape but list the movie bank's effect names
  (upper case, one per effect, count = the BFX's). No code reads them (`MusMusicBank::load` is
  only called with `GAMEMSC`): the converters use them as the movie effects' names.

## SBK: text list (unread)

- A blank line, a count, then `name.pcm` lines: the source sample files of a bank. No code
  reads `.sbk` (no such string; `files.py` lists `MusSoundBank (.sbk)` as the reader, which is
  wrong).
- Movie banks (7): one name per sample, the same as the MBK names (different case) except
  TITLE.SBK sample 2 `jnkyrdbk.PCM` (MBK `JNKYRDG1`; the data is JNKYRDG1's, identical to
  TRAILER 11 and INTRO 8) and END.SBK, which lists 8 of END's 10 (PGRLTAKE, TAKETHAT missing).
  The `audio` kind uses the SBK spelling where it agrees with the MBK.
- `AUDIO/AUDION64/GAME.SBK` lists 23 names (bbfire, bbhit, ..., robot1, ufo1, dish, sos2) that
  match no effect or sample name of any bank and no bank has a GAME.PTR: a leftover, unused.

## Movie banks

| Movie dir | Bank (CEB names) | Effects | Names |
|---|---|---|---|
| TITLES | INTRO, HVSINTRO, TITLE | 14, 7, 4 | MBK; SBK spelling |
| FTONE | BOSS1 | 17 | MBK; SBK |
| FTTWO | BOSS2 | 19 | MBK; SBK |
| FTTHREE | BOSS3 | 11 | MBK; SBK |
| GAMEEND | END | 10 | MBK; SBK for 8 |

The movie banks are distinct from the AUDION64 sets of the same name (MOVIES/FTONE/BOSS1 has 17
samples, AUDION64/BOSS1 13).

## Sound sets per level

`gLevelSoundSetsA/B` (`char[28][8]`, main `.data`, read from the us ROM by `sfx`; `sets.json`):
level k loads General, A[k], B[k] (B[26], B[27] empty). The level index is
`GameSubContext::unkE4`; songs 0..27 of GAMEMSC.MBK line up with it by name (STTutor ..
FTThree), which `sets.json` shows (the song column is a reading, not code evidence).

## Proposals (not made)

Code (src/include/atlas):
- Sound id constants: an `include/ids/sounds.h` with `S_HIT1 = 0xA1` .. `S_LGJUMP = 0xE7` (the
  `gObbKeywords` names) and the UI ids 0xE8..0x106, so `playSound(0xDE)` reads
  `playSound(S_THROW)`; and `include/ids/songs.h` with the 57 GAMEMSC numbers (`SONG_MAINUI =
  0x1C`, `SONG_WINBOSS9 = 0x37`, ...), for `MusicPlayer::play`.
- `GameSubContext::unkF0` -> `currentSong` (song number; `MusicPlayer::play` argument),
  `unkE4` -> `levelIndex` (indexes `gLevelSoundSetsA/B`; the level worker may have a better name).
- `MusMusicBank`: `unk0` -> `songCount`, `unk10` -> `songNames` (8 chars each), `unk14` -> `songs`.
  `GameMusic`: `unk78` -> `isOpen`, `unk7C` -> `musicBank`, `unk80` -> `song`.
- `SfxSound::flag` -> `atPlayer`; `SfxSet::flags` -> `loops`.
- `UiCmd_PlayMusic1C/1D/1E` -> `UiCmd_PlayMainUiMusic`/`UiCmd_PlayTallyMusic`/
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
