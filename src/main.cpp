#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Load the standalone PNG as a Cocos sprite frame before the factory uses it.
// GameObjectsFactory::createRingConfig expects a registered sprite-frame name,
// not merely a PNG file sitting in the resources directory.
$execute {
    auto texturePath = (Mod::get()->getResourcesDir() / "kitty-orb.png").string();
    auto texture = CCTextureCache::sharedTextureCache()->addImage(texturePath.c_str(), false);

    if (!texture) {
        log::error("Kitty Orb texture could not be loaded from: {}", texturePath);
        return;
    }

    auto size = texture->getContentSize();
    auto frame = CCSpriteFrame::createWithTexture(
        texture,
        CCRectMake(0.f, 0.f, size.width, size.height)
    );

    if (!frame) {
        log::error("Kitty Orb sprite frame could not be created.");
        return;
    }

    CCSpriteFrameCache::get()->addSpriteFrame(frame, "kitty-orb.png");

    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb"),
        "kitty-orb.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            // Movement behavior will be added separately.
            log::info("Kitty Orb touched. object={}, player={}", object, player);
        }
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb registered with its custom texture.");
    }
}
