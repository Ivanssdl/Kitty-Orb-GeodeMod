#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

$execute {
    constexpr char const* FRAME_NAME = "kitty-orb-texture-v3.png";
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
            CCSpriteFrameCache::get()->removeSpriteFrameByName(FRAME_NAME);
            CCSpriteFrameCache::get()->addSpriteFrame(frame, FRAME_NAME);
            customTextureReady = true;
            log::info("Kitty Orb PNG loaded: {} ({}x{})", texturePath, size.width, size.height);
        }
    }

    if (!customTextureReady) {
        log::error("Kitty Orb PNG could not be loaded: {}", texturePath);
    }

    // Use the same Dash Orb base-object registration pattern as 2point3 Features.
    // Keep Kitty Orb's own callback; do not copy the Dash Orb ability.
    auto config = GameObjectsFactory::createDashRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb-v3"),
        customTextureReady ? FRAME_NAME : "d_ball_06_001.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            log::info("Kitty Orb touched. object={}, player={}", object, player);
        },
        [](GameObject* object) {
            // The inherited orb's color/detail layer can cover the custom PNG
            // and appear as an unwanted square in the centre.
            if (object->m_colorSprite) {
                object->m_colorSprite->setVisible(false);
            }
        },
        "",
        1704
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered with Dash Orb base (1704). Custom texture loaded: {}", customTextureReady);
    } else {
        log::error("Kitty Orb registration failed: ring config is null.");
    }
}
