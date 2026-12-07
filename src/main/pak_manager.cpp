#include "common.h"
#include "types/pak_manager.h"

PakSlot* PakManager::getPak(s32 port) {
    return &this->paks[port];
}

s32 PakManager::getPortCount() {
    return 4;
}

// Detaches every port's file system and forgets the controller system.
void PakManager::detachAll() {
    for (u32 i = 0; i < 4; i++) {
        this->paks[i].detach();
    }
    this->system = NULL;
    this->plugged = 0;
    this->companyCode = 0;
    this->gameCode = 0;
}

// Whether a pak is plugged into the port.
s32 PakManager::isPlugged(s32 port) {
    return this->plugged & (1 << port);
}

void PakManager::refreshPlugged() {
    this->system->pfsIsPlug(&this->plugged);
}

// Attaches to a controller system with the game's codes; each port's file system starts with
// its pak's presence.
void PakManager::attach(N64ControllerSystem* system, u32 companyCode, s32 gameCode) {
    this->system = system;
    this->companyCode = companyCode;
    this->gameCode = gameCode;
    this->refreshPlugged();
    for (u32 i = 0; i < 4; i++) {
        this->paks[i].attach(this, i, this->plugged & (1 << i));
    }
}

PakManager::~PakManager() {
    this->detachAll();
}

PakManager::PakManager() {
    this->system = NULL;
    this->plugged = 0;
    this->companyCode = 0;
    this->gameCode = 0;
}

s32 PakManager::getGameCode() {
    return this->gameCode;
}

u32 PakManager::getCompanyCode() {
    return this->companyCode;
}

N64ControllerSystem* PakManager::getSystem() {
    return this->system;
}

s32 PakManager::hasSystem() {
    return this->system != NULL;
}

