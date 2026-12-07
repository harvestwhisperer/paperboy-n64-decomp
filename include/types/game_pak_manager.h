#ifndef GAME_PAK_MANAGER_H
#define GAME_PAK_MANAGER_H

#include "common.h"
#include "types/pak_manager.h"

// The Controller Pak manager pak_save_menu makes: an PakManager that adds nothing. Its
// constructor, destructor (func_800E69D8) and vtable (D_800B7128) are local copies in pak_save_menu.
class GamePakManager : public PakManager {};

#endif
