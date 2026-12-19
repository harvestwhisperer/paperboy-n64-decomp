#ifndef PAK_MANAGER_H
#define PAK_MANAGER_H

#include "types/n64_controller_system.h"
#include "types/pak_file_system.h"

/* A Controller Pak file system of PakManager's (paperboy-n64's Sugarglider): an
 * PakFileSystem that adds nothing; its vtable and destructor are local copies in pak_manager. */
class PakSlot : public PakFileSystem {};

/* The interface PakManager implements (only places the vptr at 0). */
class PakManager_Base {
  public:
    virtual void detachAll() = 0;
    virtual s32 getPortCount() = 0;
    virtual PakSlot* getPak(s32 port) = 0;
};

/* The Controller Pak manager (paperboy-n64's Boobook): one file system per controller port,
 * the plugged-in bitmask, the company and game codes; each pak file system points back to it. */
class PakManager : public PakManager_Base {
  public:
    /* 0x000 */ /* vptr */
    /* 0x004 */ N64ControllerSystem* system;
    /* 0x008 */ u32 companyCode;
    /* 0x00C */ s32 gameCode;
    /* 0x010 */ PakSlot paks[4];
    /* 0x200 */ u8 plugged;

    virtual PakSlot* getPak(s32 port);
    virtual s32 getPortCount();
    virtual void detachAll();
    s32 isPlugged(s32 port);
    void refreshPlugged();
    void attach(N64ControllerSystem* system, u32 companyCode, s32 gameCode);
    virtual ~PakManager();
    PakManager();
    s32 getGameCode();
    u32 getCompanyCode();
    N64ControllerSystem* getSystem();
    s32 hasSystem();
};
SIZE_ASSERT(PakManager, 0x204);

inline s32 PakManager::hasSystem() {
    return this->system != NULL;
}

inline N64ControllerSystem* PakManager::getSystem() {
    return this->system;
}

inline u32 PakManager::getCompanyCode() {
    return this->companyCode;
}

inline s32 PakManager::getGameCode() {
    return this->gameCode;
}

#endif
