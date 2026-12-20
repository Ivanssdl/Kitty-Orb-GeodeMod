#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/EnhancedGameObject.hpp>
#include "vendor/game-objects-factory/main.hpp"

namespace {
    // Declared before the factory implementation header, which uses both.
    constexpr int KITTY_ORB_ID = UNIQ_ID("ivanssdl-kitty-orb-v3");
    constexpr char const* KITTY_ORB_FRAME_NAME = "kitty-orb-texture-v3.png";
    void applyKittyOrbTexture(GameObject* object);
}

#include "vendor/game-objects-factory/impl.hpp"

#include <unordered_map>
#include <cmath>

using namespace geode::prelude;

namespace {
    struct KittyWaveState {
        float timer = 0.f;
        float centerY = 0.f;
    };

    // Apply the custom image only after the factory has finished creating the
    // inherited orb sprites. The factory may rebuild the sprite during setup.
    void applyKittyOrbTexture(GameObject* object) {
        if (!object) return;

        auto config = typeinfo_cast<GameObjectsFactory::GameObjectConfig*>(
            object->getUserObject("config"_spr)
        );
        bool isKittyOrb =
            object->m_objectID == KITTY_ORB_ID ||
            (config && config->m_objectID == KITTY_ORB_ID);
        if (!isKittyOrb) return;

        auto frame = CCSpriteFrameCache::get()->spriteFrameByName(
            KITTY_ORB_FRAME_NAME
        );
        if (!frame) {
            log::error("Kitty Orb: registered texture frame is missing.");
            return;
        }

        // Draw the Kitty PNG as a dedicated child sprite. The factory and
        // Geometry Dash may rebuild the root orb sprite after setup; a child
        // overlay stays independent of that process.
        constexpr int KITTY_ORB_SPRITE_TAG = 0x4B495454;
        if (auto oldSprite = object->getChildByTag(KITTY_ORB_SPRITE_TAG)) {
            oldSprite->removeFromParentAndCleanup(true);
        }

        auto kittySprite = CCSprite::createWithSpriteFrame(frame);
        if (!kittySprite) {
            log::error("Kitty Orb: failed to create overlay sprite.");
            return;
        }

        auto objectSize = object->getContentSize();
        auto spriteSize = kittySprite->getContentSize();
        if (objectSize.width <= 0.f || objectSize.height <= 0.f ||
            spriteSize.width <= 0.f || spriteSize.height <= 0.f) {
            log::error("Kitty Orb: invalid sprite dimensions.");
            return;
        }

        kittySprite->setAnchorPoint({ 0.5f, 0.5f });
        kittySprite->setPosition({ objectSize.width / 2.f, objectSize.height / 2.f });
        kittySprite->setScaleX(objectSize.width / spriteSize.width);
        kittySprite->setScaleY(objectSize.height / spriteSize.height);
        object->addChild(kittySprite, 1000, KITTY_ORB_SPRITE_TAG);

        if (object->m_colorSprite) {
            object->m_colorSprite->setVisible(false);
        }
        log::info(
            "Kitty Orb: overlay texture applied (object {}x{}, image {}x{}).",
            objectSize.width, objectSize.height, spriteSize.width, spriteSize.height
        );
    }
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
    bool customTextureReady = false;
    auto texturePath = (Mod::get()->getResourcesDir() / "kitty-orb.png").string();

    auto texture = CCTextureCache::sharedTextureCache()->addImage(texturePath.c_str(), false);
    if (texture) {
        auto size = texture->getContentSize();
        auto frame = CCSpriteFrame::createWithTexture(
            texture,
            CCRectMake(0.f, 0.f, size.width, size.height)
        );

        if (frame) {
            CCSpriteFrameCache::get()->removeSpriteFrameByName(KITTY_ORB_FRAME_NAME);
            CCSpriteFrameCache::get()->addSpriteFrame(frame, KITTY_ORB_FRAME_NAME);
            customTextureReady = true;
            log::info("Kitty Orb PNG loaded: {} ({}x{})", texturePath, size.width, size.height);
        }
    }

    if (!customTextureReady) {
        log::error("Kitty Orb PNG could not be loaded: {}", texturePath);
    }

    // Register Kitty Orb with its own texture frame.
    auto config = GameObjectsFactory::createRingConfig(
        KITTY_ORB_ID,
        customTextureReady ? KITTY_ORB_FRAME_NAME : "d_ball_06_001.png",
        nullptr,
        [](GameObject* object) {
            // Apply Kitty Orb's own frame in the factory setup callback too.
            // This callback is also used by installations where another
            // Game Objects Factory mod owns the object-creation hooks.
            auto frame = CCSpriteFrameCache::get()->spriteFrameByName(
                KITTY_ORB_FRAME_NAME
            );
            if (frame) {
                applyKittyOrbTexture(object);
            } else {
                log::error("Kitty Orb: custom PNG frame unavailable during setup.");
            }
        },
        "",
        1594
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered with custom Kitty Wave movement. Custom texture loaded: {}", customTextureReady);
    } else {
        log::error("Kitty Orb registration failed: ring config is null.");
    }
}