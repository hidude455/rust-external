#pragma once
#include "Common.h"
#include "../Shared/MemoryManagerBase.h"

namespace MIT {
    class MemoryManager : public MemoryManagerBase {
    public:
        MemoryManager() : MemoryManagerBase() {}
        ~MemoryManager() override = default;

        std::vector<Entity> GetEntities();
        WeaponData GetCurrentWeapon();
        Vector3 GetLocalPlayerPosition();
    };
}
