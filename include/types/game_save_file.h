#ifndef GAME_SAVE_FILE_H
#define GAME_SAVE_FILE_H

#include "common.h"
#include "types/pak_save_file.h"

// The Controller Pak save file pak_save_menu opens: an PakSaveFile that adds nothing. Its
// constructor, destructor (func_800E69BC) and vtable (D_800B7090) are local copies in pak_save_menu.
class GameSaveFile : public PakSaveFile {};

#endif
