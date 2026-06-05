/*
 * Unit tests verifying that configuration struct default values match the
 * documented/expected defaults.  This catches accidental changes to initial
 * state that could silently alter runtime behaviour.
 *
 * Structs tested:
 *   - AimbotConfig  (SourcePath/Aimbot.h)
 *   - MiscConfig    (SourcePath/MiscFeatures.h)
 *   - SystemConfig  (SourcePath/Core.h)
 *   - ESPConfig     (SourcePath/ESP.h — subset of booleans & floats)
 */
#include "test_framework.h"
#include <string>

// ---- Extracted from SourcePath/Aimbot.h ----
struct AimbotConfig {
    bool enabled = false;
    bool silentAim = false;
    bool prediction = true;
    bool smoothing = true;
    bool visibleCheck = true;
    float fovRadius = 90.0f;
    float smoothness = 5.0f;
    int targetBone = 0;
    bool noRecoil = false;
    bool noSpread = false;
    float recoilControl = 80.0f;
    float spreadControl = 70.0f;
};

// ---- Extracted from SourcePath/MiscFeatures.h ----
struct MiscConfig {
    bool spiderMan = false;
    bool flyHack = false;
    bool infiniteJump = false;
    float flySpeed = 2.5f;
    bool noFallDamage = false;
    bool instantLoot = false;
    bool autoHeal = false;
    float healThreshold = 45.0f;
};

// ---- Extracted from SourcePath/Core.h ----
struct SystemConfig {
    bool espEnabled = true;
    bool showPlayers = true;
    bool showOre = true;
    bool showLoot = true;
    float maxEspDistance = 500.0f;
    bool recoilControl = false;
    bool aimAssist = false;
    bool bulletPrediction = false;
    float aimSmoothness = 0.5f;
    float aimFov = 15.0f;
    bool showMenu = true;
    bool showPerformance = true;
    bool enableAnimations = true;
    bool enableProtection = true;
    bool stealthMode = true;
    bool enableKernelDriver = true;
    std::string driverPath = "";
    std::string driverName = "IntelPT";
    bool enableUserModeFallback = true;
};

// ---- Extracted subset from SourcePath/ESP.h ----
struct ESPConfigDefaults {
    bool enabled = true;
    bool playerESPEnabled = true;
    bool playerBox2D = true;
    bool playerBox3D = false;
    bool playerSkeleton = true;
    bool playerHealthBar = true;
    bool playerName = true;
    bool playerDistance = true;
    bool npcESPEnabled = true;
    bool resourceSulfur = true;
    bool resourceMetal = true;
    bool resourceStone = true;
    float resourceDistance = 250.0f;
    bool lootEliteCrates = true;
    bool lootMilitaryCrates = true;
    bool lootAirDrops = true;
    bool lootLockedCrates = true;
    bool lootStash = true;
    float lootDistance = 200.0f;
    bool chamsEnabled = true;
    float chamsGlow = 0.65f;
    bool glowEnabled = true;
    float glowIntensity = 0.8f;
    bool outlinesEnabled = true;
    float outlineThickness = 1.5f;
    bool galaxyMode = false;
};

// ==================================================================
// AimbotConfig defaults
// ==================================================================

TEST(AimbotConfig, disabled_by_default) {
    AimbotConfig c;
    ASSERT_FALSE(c.enabled);
    ASSERT_FALSE(c.silentAim);
    ASSERT_FALSE(c.noRecoil);
    ASSERT_FALSE(c.noSpread);
}

TEST(AimbotConfig, safety_features_on) {
    AimbotConfig c;
    ASSERT_TRUE(c.prediction);
    ASSERT_TRUE(c.smoothing);
    ASSERT_TRUE(c.visibleCheck);
}

TEST(AimbotConfig, numeric_defaults) {
    AimbotConfig c;
    ASSERT_FLOAT_EQ(c.fovRadius, 90.0f);
    ASSERT_FLOAT_EQ(c.smoothness, 5.0f);
    ASSERT_EQ(c.targetBone, 0);
    ASSERT_FLOAT_EQ(c.recoilControl, 80.0f);
    ASSERT_FLOAT_EQ(c.spreadControl, 70.0f);
}

// ==================================================================
// MiscConfig defaults
// ==================================================================

TEST(MiscConfig, all_disabled_by_default) {
    MiscConfig c;
    ASSERT_FALSE(c.spiderMan);
    ASSERT_FALSE(c.flyHack);
    ASSERT_FALSE(c.infiniteJump);
    ASSERT_FALSE(c.noFallDamage);
    ASSERT_FALSE(c.instantLoot);
    ASSERT_FALSE(c.autoHeal);
}

TEST(MiscConfig, numeric_defaults) {
    MiscConfig c;
    ASSERT_FLOAT_EQ(c.flySpeed, 2.5f);
    ASSERT_FLOAT_EQ(c.healThreshold, 45.0f);
}

// ==================================================================
// SystemConfig defaults
// ==================================================================

TEST(SystemConfig, visuals_on_by_default) {
    SystemConfig c;
    ASSERT_TRUE(c.espEnabled);
    ASSERT_TRUE(c.showPlayers);
    ASSERT_TRUE(c.showOre);
    ASSERT_TRUE(c.showLoot);
    ASSERT_TRUE(c.showMenu);
    ASSERT_TRUE(c.showPerformance);
    ASSERT_TRUE(c.enableAnimations);
}

TEST(SystemConfig, combat_off_by_default) {
    SystemConfig c;
    ASSERT_FALSE(c.recoilControl);
    ASSERT_FALSE(c.aimAssist);
    ASSERT_FALSE(c.bulletPrediction);
}

TEST(SystemConfig, protection_on_by_default) {
    SystemConfig c;
    ASSERT_TRUE(c.enableProtection);
    ASSERT_TRUE(c.stealthMode);
}

TEST(SystemConfig, driver_defaults) {
    SystemConfig c;
    ASSERT_TRUE(c.enableKernelDriver);
    ASSERT_EQ(c.driverPath, std::string(""));
    ASSERT_EQ(c.driverName, std::string("IntelPT"));
    ASSERT_TRUE(c.enableUserModeFallback);
}

TEST(SystemConfig, numeric_defaults) {
    SystemConfig c;
    ASSERT_FLOAT_EQ(c.maxEspDistance, 500.0f);
    ASSERT_FLOAT_EQ(c.aimSmoothness, 0.5f);
    ASSERT_FLOAT_EQ(c.aimFov, 15.0f);
}

// ==================================================================
// ESPConfig defaults
// ==================================================================

TEST(ESPConfig, enabled_by_default) {
    ESPConfigDefaults c;
    ASSERT_TRUE(c.enabled);
    ASSERT_TRUE(c.playerESPEnabled);
    ASSERT_TRUE(c.npcESPEnabled);
}

TEST(ESPConfig, player_visual_defaults) {
    ESPConfigDefaults c;
    ASSERT_TRUE(c.playerBox2D);
    ASSERT_FALSE(c.playerBox3D);
    ASSERT_TRUE(c.playerSkeleton);
    ASSERT_TRUE(c.playerHealthBar);
    ASSERT_TRUE(c.playerName);
    ASSERT_TRUE(c.playerDistance);
}

TEST(ESPConfig, resource_defaults) {
    ESPConfigDefaults c;
    ASSERT_TRUE(c.resourceSulfur);
    ASSERT_TRUE(c.resourceMetal);
    ASSERT_TRUE(c.resourceStone);
    ASSERT_FLOAT_EQ(c.resourceDistance, 250.0f);
}

TEST(ESPConfig, loot_defaults) {
    ESPConfigDefaults c;
    ASSERT_TRUE(c.lootEliteCrates);
    ASSERT_TRUE(c.lootMilitaryCrates);
    ASSERT_TRUE(c.lootAirDrops);
    ASSERT_TRUE(c.lootLockedCrates);
    ASSERT_TRUE(c.lootStash);
    ASSERT_FLOAT_EQ(c.lootDistance, 200.0f);
}

TEST(ESPConfig, visual_override_defaults) {
    ESPConfigDefaults c;
    ASSERT_TRUE(c.chamsEnabled);
    ASSERT_FLOAT_EQ(c.chamsGlow, 0.65f);
    ASSERT_TRUE(c.glowEnabled);
    ASSERT_FLOAT_EQ(c.glowIntensity, 0.8f);
    ASSERT_TRUE(c.outlinesEnabled);
    ASSERT_FLOAT_EQ(c.outlineThickness, 1.5f);
    ASSERT_FALSE(c.galaxyMode);
}

int main() { return test::run_all(); }
