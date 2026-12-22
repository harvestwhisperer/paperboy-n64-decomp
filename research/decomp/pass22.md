# Pass 22: flags and literals

Raw flag words, error codes and recurring numbers became macros. No code changed: both versions match.

## Conventions
- A flag word's bits are `#define`s in hex next to the class that owns the word (`MATERIAL_*` in
  `gol_material.h`, `ENTITY_*` in `gol_model_entity.h`, ...). Compound values are written with `|`.
- A bit with no evidence is `<PREFIX>_<hex>` (`MATERIAL_8000`, `RENDERDEV_800`), like `GAMEOBJ_2000`.
- Names come from the accessor that reads the bit, the file keyword that sets it, or the game's own
  string tables (`IOERR_*` from `gGolStreamErrorMessages`, `PARSEERR_*` from `gParseErrorMessages`).
- Decimal: counts, sizes in pixels or characters, times, percentages, priorities, level numbers.
  Hex: masks, colours, buffer and stack sizes, sentinels (0xFF, 0xFFFF), ids.

## Shared words
- `MATERIAL_*` is also `TiledSurface::flags` and the render state `N64RenderContext::stateFlags`.
- `TEXTURE_*` is also `TiledSurface::texFlags` and `GolFontBase::flags`.
- `ENTITY_2`, `_ENV_MAPPED`, `_SCROLLED` are also the world file's entity description flags.
- `IOERR_NO_PAK` and up are also `SaveFileSystem::state`.

## Code that needs its form
`GameObjectManager::makeAllGroups`, `broadcast`, `retireOutOfMode` and `sumBonus` shift the instanced
flag down (`GAMEOBJ_INSTANCED_SHIFT`); the accessor, the bit field and a mask each compile differently.

## Open
- Names that disagree with the bit they read: `N64ControllerSystem::isJoyport` tests `CONT_ABSOLUTE`
  and `isAbsolute` tests `CONT_JOYPORT` (swapped?); `GolDrawState::isDitherFilter` tests
  `DRAWSTATE_GAMMA_DITHER`, though the dither filter is `DRAWSTATE_DITHER_FILTER`.
- `House::isShownOnDay`/`isShownToday` test `USE_OTHER_20` twice; the default 0x777 has a 0x40 bit
  nothing tests, so the second was probably meant to be 0x40.
- Still numbers: screen ids (`showScreenById`), UI command ids (`UiManager::result`), behaviour
  numbers (`Player::state`), sounds 0xE8..0x106, tutorial steps.
