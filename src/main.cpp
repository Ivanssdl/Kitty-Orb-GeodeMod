#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Register Kitty Orb with the user's custom transparent texture.
$execute {
    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb"),
        "kitty-orb.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            // Movement behavior is not implemented yet.
            log::info("Kitty Orb touched. object={}, player={}", object, player);
        }
    );

    if (config) {
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb ring registered.");
    }
}
