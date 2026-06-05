#pragma once
#include "Common.h"
#include "../Shared/MemoryManagerBase.h"

namespace MIT {
    class MemoryManager : public MemoryManagerBase {
    public:
        uintptr_t m_gameAssemblyBase;
        uintptr_t m_localPlayer;

    public:
        MemoryManager();
        ~MemoryManager() override = default;

        bool AttachToProcess(const std::string& processName) override;

        EntityType GetEntityType(const std::string& className);
        std::vector<Entity> GetEntities();
        WeaponData GetCurrentWeapon();
        Vector3 GetLocalPlayerPosition();
    };
}
