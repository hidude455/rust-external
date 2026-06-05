#include "MemoryManager.h"
#include <tlhelp32.h>
#include <psapi.h>
#include <algorithm>

// Pull in the shared base class implementation
#include "../Shared/MemoryManagerBase.cpp"

namespace MIT {
    std::vector<Entity> MemoryManager::GetEntities() {
        std::vector<Entity> entities;
        return entities;
    }

    WeaponData MemoryManager::GetCurrentWeapon() {
        WeaponData weapon{};
        return weapon;
    }

    Vector3 MemoryManager::GetLocalPlayerPosition() {
        Vector3 position{};
        return position;
    }
}
