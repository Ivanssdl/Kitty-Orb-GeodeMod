#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/EnhancedGameObject.hpp>

// The vendored Game Objects Factory header uses Geode prelude types
// (including gd:: aliases), so make them visible before including it.
using namespace geode::prelude;
#include "vendor/game-objects-factory/main.hpp"

namespace {
    constexpr int KITTY_ORB_ID = UNIQ_ID("ivanssdl-kitty-orb-v3");
}

#include "vendor/game-objects-factory/impl.hpp"

// The editor preview is created through the factory, but the live level object
// can receive its vanilla ring frame again during GJBaseGameLayer::spawnObject.
// Reapply Kitty Orb's registered frame only after the game has finished spawning it.
#include <Geode/modify/GJBaseGameLayer.hpp>
class $modify(KittyOrbGameplayTextureHook, GJBaseGameLayer) {
    void spawnObject(GameObject* object, double delay, std::vector<int> const& remapKeys) {
        GJBaseGameLayer::spawnObject(object, delay, remapKeys);
        if (!object) return;

        auto config = typeinfo_cast<GameObjectsFactory::GameObjectConfig*>(
            object->getUserObject("config"_spr)
        );
        bool isKittyOrb = object->m_objectID == KITTY_ORB_ID ||
            (config && config->m_objectID == KITTY_ORB_ID);
        if (isKittyOrb) {
            applyFactorySprite(object, KITTY_ORB_ID);
            log::info("Kitty Orb: reapplied custom texture after gameplay spawn.");
        }
    }
};

#include <unordered_map>
#include <cmath>


namespace {
    struct KittyWaveState {
        float timer = 0.f;
        float centerY = 0.f;
    };

    // One Kitty Wave state per player. The mode ends as soon as Jump is released.
    std::unordered_map<PlayerObject*, KittyWaveState> g_kittyWavePlayers;
}

class $modify(KittyWavePlayerObject, PlayerObject) {
    void resetObject() {
        // PlayerObject is reset on death/retry as well as level setup.
        // Remove any state tied to the old run before vanilla resets physics.
        g_kittyWavePlayers.erase(this);
        PlayerObject::resetObject();
    }

    bool releaseButton(PlayerButton button) {
        // Stop Kitty Wave at the exact input-release event, not one update later.
        bool result = PlayerObject::releaseButton(button);
        if (button == PlayerButton::Jump) {
            g_kittyWavePlayers.erase(this);
        }
        return result;
    }

    void releaseAllButtons() {
        g_kittyWavePlayers.erase(this);
        PlayerObject::releaseAllButtons();
    }

    void update(float dt) {
        // Stop the wave before normal physics if Jump was released.
        // Erase first so the game's update cannot apply one extra wave frame.
        auto beforeUpdate = g_kittyWavePlayers.find(this);
        if (beforeUpdate != g_kittyWavePlayers.end() &&
            !this->buttonDown(PlayerButton::Jump)) {
            // Do not overwrite normal jump/physics velocity when the wave ends.
            g_kittyWavePlayers.erase(beforeUpdate);
            PlayerObject::update(dt);
            return;
        }

        PlayerObject::update(dt);

        // The game may update its button state inside PlayerObject::update.
        // Check again here so releasing Jump during this frame stops the wave
        // before we apply another vertical wave velocity.
        auto it = g_kittyWavePlayers.find(this);
        if (it == g_kittyWavePlayers.end()) return;
        if (!this->buttonDown(PlayerButton::Jump)) {
            g_kittyWavePlayers.erase(it);
            return;
        }

        auto& state = it->second;
        state.timer += dt;

        // Geometry Dash keeps the current mode's horizontal movement.
        // Vertically, follow a symmetric triangular path around the activation
        // height. Position feedback compensates gravity, preventing net drift.
        constexpr float HALF_WAVE_TIME = 0.12f;
        constexpr float WAVE_AMPLITUDE = 36.f;
        constexpr float VERTICAL_CORRECTION = 12.f;
        constexpr float FULL_WAVE_TIME = HALF_WAVE_TIME * 2.f;

        float phase = std::fmod(state.timer, FULL_WAVE_TIME) / FULL_WAVE_TIME;
        float offset = phase < 0.5f
            ? (-WAVE_AMPLITUDE + 4.f * WAVE_AMPLITUDE * phase)
            : (3.f * WAVE_AMPLITUDE - 4.f * WAVE_AMPLITUDE * phase);
        float targetY = state.centerY + offset;
        float verticalError = targetY - this->getPositionY();

        this->setYVelocity(verticalError * VERTICAL_CORRECTION, 0);
    }
};

// Intercept Kitty Orb directly instead of relying on the factory's callback.
// This also works when another Game Objects Factory implementation is loaded.
class $modify(KittyOrbActivationHook, EnhancedGameObject) {
    void activatedByPlayer(PlayerObject* player) {
        // Factory-backed objects can temporarily have their ID swapped to the
        // vanilla reference ID. Identify Kitty Orb through its attached config,
        // which remains attached during activation.
        auto config = typeinfo_cast<GameObjectsFactory::GameObjectConfig*>(
            this->getUserObject("config"_spr)
        );
        // Depending on which Game Objects Factory implementation creates the
        // object, the config user-object may be absent. The custom ID is the
        // primary identifier; the attached config is a fallback.
        bool isKittyOrb =
            this->m_objectID == KITTY_ORB_ID ||
            (config && config->m_objectID == KITTY_ORB_ID);

        log::info(
            "Kitty Orb activation check: objectID={}, configID={}, configPresent={}",
            this->m_objectID,
            config ? config->m_objectID : -1,
            config != nullptr
        );

        if (isKittyOrb) {
            if (player) {
                g_kittyWavePlayers[player] = KittyWaveState{
                    0.f,
                    player->getPositionY()
                };
                log::info("Kitty Orb: activation intercepted; Kitty Wave started.");
            }
            return; // Never run the inherited vanilla orb launch.
        }
        EnhancedGameObject::activatedByPlayer(player);
    }
};

// Clear all Kitty Wave state when a level is restarted. PlayerObject instances
// can be reused by the game, so stale state must not survive a restart.
class $modify(KittyWavePlayLayer, PlayLayer) {
    void resetLevel() {
        g_kittyWavePlayers.clear();
        PlayLayer::resetLevel();
    }
};

$execute {
    // Register the PNG through Geode's sprite resource system. The _spr
    // literal resolves to the exact frame name registered for this mod.
    auto config = GameObjectsFactory::createRingConfig(
        KITTY_ORB_ID,
        "kitty-orb.png"_spr,
        nullptr,
        nullptr,
        "",
        1594
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered using Geode sprite resource: {}", "kitty-orb.png"_spr);
    } else {
        log::error("Kitty Orb registration failed: ring config is null.");
    }
}
