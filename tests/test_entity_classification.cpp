/*
 * Unit tests for MemoryManager::GetEntityType (SourcePath/MemoryManager.cpp).
 *
 * GetEntityType maps a game prefab class-name string to an EntityType enum.
 * This is a pure function (string-in, enum-out) and fully testable without
 * any Windows dependencies.
 */
#include "test_framework.h"
#include <string>

// ---- Extracted from SourcePath/Common.h ----
enum class EntityType {
    Player, NPC,
    StoneNode, MetalNode, SulfurNode,
    EliteCrate, MilitaryCrate, NormalCrate, Airdrop, LockedCrate,
    Stash, Toolbox, Corpse,
    AutoTurret, FlameTurret, BearTrap, LandMine, SAMSite,
    ToolCupboard,
    Helicopter, BradleyAPC, Minicopter, ScrapHeli,
    DroppedItem, Unknown
};

// ---- Extracted from SourcePath/MemoryManager.cpp ----
EntityType GetEntityType(const std::string& className) {
    if (className.find("player.prefab") != std::string::npos) return EntityType::Player;
    if (className.find("scientist") != std::string::npos) return EntityType::NPC;
    if (className.find("stone-ore") != std::string::npos) return EntityType::StoneNode;
    if (className.find("metal-ore") != std::string::npos) return EntityType::MetalNode;
    if (className.find("sulfur-ore") != std::string::npos) return EntityType::SulfurNode;
    if (className.find("crate_elite") != std::string::npos) return EntityType::EliteCrate;
    if (className.find("crate_military") != std::string::npos) return EntityType::MilitaryCrate;
    if (className.find("crate_normal") != std::string::npos) return EntityType::NormalCrate;
    if (className.find("supply_drop") != std::string::npos) return EntityType::Airdrop;
    if (className.find("codelockedhackablecrate") != std::string::npos) return EntityType::LockedCrate;
    if (className.find("stash-small") != std::string::npos) return EntityType::Stash;
    if (className.find("tool_box") != std::string::npos) return EntityType::Toolbox;
    if (className.find("player_corpse") != std::string::npos) return EntityType::Corpse;
    if (className.find("autoturret_deployed") != std::string::npos) return EntityType::AutoTurret;
    if (className.find("flameturret.deployed") != std::string::npos) return EntityType::FlameTurret;
    if (className.find("beartrap") != std::string::npos) return EntityType::BearTrap;
    if (className.find("landmine") != std::string::npos) return EntityType::LandMine;
    if (className.find("samsite_deployed") != std::string::npos) return EntityType::SAMSite;
    if (className.find("building_privilege") != std::string::npos) return EntityType::ToolCupboard;
    if (className.find("patrolhelicopter") != std::string::npos) return EntityType::Helicopter;
    if (className.find("bradleyapc") != std::string::npos) return EntityType::BradleyAPC;
    if (className.find("minicopter.entity") != std::string::npos) return EntityType::Minicopter;
    if (className.find("scraptransporthelicopter") != std::string::npos) return EntityType::ScrapHeli;
    if (className.find("worlditem.prefab") != std::string::npos) return EntityType::DroppedItem;
    return EntityType::Unknown;
}

// ==================================================================
// Entity classification tests — exact matches
// ==================================================================

TEST(EntityType, player_prefab) {
    ASSERT_EQ(GetEntityType("assets/prefabs/player/player.prefab"), EntityType::Player);
}

TEST(EntityType, scientist) {
    ASSERT_EQ(GetEntityType("assets/prefabs/npc/scientist.prefab"), EntityType::NPC);
}

TEST(EntityType, stone_ore) {
    ASSERT_EQ(GetEntityType("stone-ore.prefab"), EntityType::StoneNode);
}

TEST(EntityType, metal_ore) {
    ASSERT_EQ(GetEntityType("metal-ore.prefab"), EntityType::MetalNode);
}

TEST(EntityType, sulfur_ore) {
    ASSERT_EQ(GetEntityType("sulfur-ore.prefab"), EntityType::SulfurNode);
}

TEST(EntityType, elite_crate) {
    ASSERT_EQ(GetEntityType("crate_elite"), EntityType::EliteCrate);
}

TEST(EntityType, military_crate) {
    ASSERT_EQ(GetEntityType("crate_military"), EntityType::MilitaryCrate);
}

TEST(EntityType, normal_crate) {
    ASSERT_EQ(GetEntityType("crate_normal"), EntityType::NormalCrate);
}

TEST(EntityType, supply_drop) {
    ASSERT_EQ(GetEntityType("supply_drop"), EntityType::Airdrop);
}

TEST(EntityType, locked_crate) {
    ASSERT_EQ(GetEntityType("codelockedhackablecrate"), EntityType::LockedCrate);
}

TEST(EntityType, stash) {
    ASSERT_EQ(GetEntityType("stash-small.deployed"), EntityType::Stash);
}

TEST(EntityType, toolbox) {
    ASSERT_EQ(GetEntityType("tool_box.deployed"), EntityType::Toolbox);
}

TEST(EntityType, corpse) {
    ASSERT_EQ(GetEntityType("player_corpse"), EntityType::Corpse);
}

TEST(EntityType, auto_turret) {
    ASSERT_EQ(GetEntityType("autoturret_deployed"), EntityType::AutoTurret);
}

TEST(EntityType, flame_turret) {
    ASSERT_EQ(GetEntityType("flameturret.deployed"), EntityType::FlameTurret);
}

TEST(EntityType, bear_trap) {
    ASSERT_EQ(GetEntityType("beartrap.deployed"), EntityType::BearTrap);
}

TEST(EntityType, landmine) {
    ASSERT_EQ(GetEntityType("landmine"), EntityType::LandMine);
}

TEST(EntityType, sam_site) {
    ASSERT_EQ(GetEntityType("samsite_deployed"), EntityType::SAMSite);
}

TEST(EntityType, tool_cupboard) {
    ASSERT_EQ(GetEntityType("building_privilege"), EntityType::ToolCupboard);
}

TEST(EntityType, helicopter) {
    ASSERT_EQ(GetEntityType("patrolhelicopter"), EntityType::Helicopter);
}

TEST(EntityType, bradley_apc) {
    ASSERT_EQ(GetEntityType("bradleyapc"), EntityType::BradleyAPC);
}

TEST(EntityType, minicopter) {
    ASSERT_EQ(GetEntityType("minicopter.entity"), EntityType::Minicopter);
}

TEST(EntityType, scrap_heli) {
    ASSERT_EQ(GetEntityType("scraptransporthelicopter"), EntityType::ScrapHeli);
}

TEST(EntityType, dropped_item) {
    ASSERT_EQ(GetEntityType("worlditem.prefab"), EntityType::DroppedItem);
}

// ==================================================================
// Edge cases
// ==================================================================

TEST(EntityType, unknown_string) {
    ASSERT_EQ(GetEntityType("totally_unknown_entity"), EntityType::Unknown);
}

TEST(EntityType, empty_string) {
    ASSERT_EQ(GetEntityType(""), EntityType::Unknown);
}

TEST(EntityType, substring_match_with_prefix) {
    ASSERT_EQ(GetEntityType("assets/bundled/prefabs/autospawn/resource/ore/stone-ore.prefab"),
              EntityType::StoneNode);
}

TEST(EntityType, partial_match_scientist_variant) {
    ASSERT_EQ(GetEntityType("scientist_roam.prefab"), EntityType::NPC);
}

TEST(EntityType, player_prefab_with_full_path) {
    ASSERT_EQ(GetEntityType("assets/prefabs/player/player.prefab"),
              EntityType::Player);
}

TEST(EntityType, case_sensitive_no_match) {
    // GetEntityType is case-sensitive; uppercase should not match
    ASSERT_EQ(GetEntityType("PLAYER.PREFAB"), EntityType::Unknown);
}

int main() { return test::run_all(); }
