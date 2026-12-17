#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// First loading check: this hook confirms that the mod is loaded by Geode.
// The actual custom orb and its gameplay behavior will be implemented next.
class $modify(KittyOrbMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        log::info("Kitty Orb v0.1.0 loaded!");
        return true;
    }
};
