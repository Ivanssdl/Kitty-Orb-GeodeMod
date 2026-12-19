#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Load the custom PNG as a sprite frame before registering the editor object.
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
            CCSpriteFrameCache::get()->addSpriteFrame(frame, "kitty-orb-custom-frame.png");
            customTextureReady = true;
            log::info("Kitty Orb texture loaded: {} ({}x{})", texturePath, size.width, size.height);
        }
    }

    if (!customTextureReady) {
        log::error("Kitty Orb texture failed to load: {}", texturePath);
    }

    // IMPORTANT: refObjectID 36 is the regular yellow jump orb.
    // The factory's default refObjectID (1594) is the Toggle Orb,
    // which is not the correct base object for a jump orb.
    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb-v2"),
        customTextureReady ? "kitty-orb-custom-frame.png" : "d_ball_06_001.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            // Custom Kitty Orb movement will be implemented separately.
            log::info("Kitty Orb touched. object={}, player={}", object, player);
        },
        nullptr,
        "",
        1594
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered with orb base ID 1594. Custom texture: {}", customTextureReady);
    } else {
        log::error("Kitty Orb registration failed: ring config is null.");
    }
}
