# Kitty-Orb-GeodeMod

A Geometry Dash Geode mod project for a custom Kitty Orb.

## Target setup

- Geometry Dash: **2.2081**
- Geode: **5.11.2**
- Language: **C++**

> This repository is a work in progress. The custom orb and its hold-to-zigzag gameplay behavior are not implemented yet.

## Object creation libraries

These are developer libraries/APIs for registering custom objects in Geometry Dash, not editor utility mods.

| Library | Purpose | Project status |
| --- | --- | --- |
| **Game Objects Factory** | Registers custom orbs, triggers, decorations, rotated objects, and pulse objects with callbacks. | Its source is already vendored in `src/vendor/game-objects-factory/`; no separate install is needed for the current implementation. |
| **Sprite Frames Unity** | Makes custom sprite frames available to game objects without modifying the original game sprite atlases. | Added as a suggested Geode dependency in `mod.json`; its integration with Kitty Orb still needs to be completed and tested. |
| **Custom Objects API** | An alternative class-based API intended for custom object types. | Experimental / work in progress; not added to the build because its compatibility and readiness for this project are not established. |

Useful repositories:
- Game Objects Factory: https://github.com/lil2kki/geode-game-objects-factory
- Sprite Frames Unity: https://github.com/user95401/geode-sprite-frames-unity
- Custom Objects API: https://github.com/glow13/CustomObjectsAPI

**Important:** Do not add a second Game Objects Factory implementation or its extended fork alongside the vendored implementation without checking hook conflicts. Two implementations can compete for the same game hooks.

## Developer tools

| Tool | What it is for | Download |
| --- | --- | --- |
| Geode SDK / loader | SDK headers, bindings, and the modding framework | https://github.com/geode-sdk/geode/releases |
| Geode CLI | Create, configure, and build Geode projects | https://github.com/geode-sdk/cli/releases |
| Official starter templates | A starting point for a new C++ Geode mod | https://github.com/geode-sdk/template-mods |
| Geode documentation | Beginner guide, C++ hooks, resources, and mod configuration | https://docs.geode-sdk.org/ |
| VS Code | Recommended editor for C++ project files | https://code.visualstudio.com/ |

## Build environment

Keep the project target aligned with **Geode 5.11.2** and **Geometry Dash 2.2081**. Do not install a Geode 6.x SDK for this project unless it is deliberately ported to a newer Geometry Dash version.

## Planned Kitty Orb behavior

- Black orb with a purple neon glow.
- Cat-face design inspired by the user's cube 98.
- Touching the orb activates a special movement mode.
- While jump is held, the player moves diagonally upward; when released, it switches diagonally downward, creating a fast mini-wave-like zigzag.
- Releasing jump exits the special mode, as specified for this project.

## Important

The planned behavior needs custom gameplay code and compatibility testing in Geometry Dash 2.2081. A texture or editor object alone does not implement the movement mechanic. No compiled `.geode` release is available yet.

## Platform build targets

The intended build targets are:
- Windows 64-bit
- macOS
- Android 32-bit (ARMv7)
- Android 64-bit (ARM64)

iOS is currently excluded from the project targets.
