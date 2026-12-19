#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Keep the editor object registered even if the custom PNG cannot be loaded.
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
            CCSpriteFrameCache::get()->addSpriteFrame(frame, "kitty-orb.png");
            customTextureReady = true;
            log::info("Kitty Orb custom texture loaded: {}", texturePath);
        }
    }

    if (!customTextureReady) {
        log::warn("Kitty Orb PNG could not be loaded; using fallback texture. Path: {}", texturePath);
    }

    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb"),
        customTextureReady ? "kitty-orb.png" : "d_ball_06_001.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            // Custom movement behavior will be added after the orb is visible and verified.
            log::info("Kitty Orb touched. object={}, player={}", object, player);
        }
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered. Custom texture: {}", customTextureReady);
    } else {
        log::error("Kitty Orb registration failed: ring config is null.");
    }
}
