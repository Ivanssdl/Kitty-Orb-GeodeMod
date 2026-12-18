#include <Geode/Geode.hpp>
#include "vendor/game-objects-factory/main.hpp"
#include "vendor/game-objects-factory/impl.hpp"

using namespace geode::prelude;

// Register Kitty Orb as a real ring based on vanilla orb object 1594.
// createRingConfig already assigns the correct orb/portal editor tab.
$execute {
    auto config = GameObjectsFactory::createRingConfig(
        UNIQ_ID("ivanssdl-kitty-orb"),
        "d_ball_06_001.png",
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
