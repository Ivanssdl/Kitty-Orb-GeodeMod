#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Kitty Orb editor registration.
// The factory registers the custom ID in the editor's ring/orb tab and
// keeps the object's custom ID when saving/loading a level.
$execute {
    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb"),
        "d_ball_06_001.png",
        [](EnhancedGameObject* object, PlayerObject* player) {
            // Temporary activation placeholder: the custom movement mechanic
            // will replace this after the editor object is verified in-game.
            log::info("Kitty Orb activated: object={}, player={}", object, player);
        }
    );

    if (config) {
        config->tab(5)->insertIndex(16);
        GameObjectsFactory::registerGameObject(config);
        log::info("Kitty Orb custom editor object registered.");
    }
}
