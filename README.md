# Kitty-Orb-GeodeMod

A Geometry Dash Geode mod project for a custom Kitty Orb.

## Target setup

- Geometry Dash: **2.2081 (Windows)**
- Geode: **5.11.2**
- Language: **C++**

> This repository is a work in progress. The custom orb and its hold-to-zigzag gameplay behavior are not implemented yet.

## Developer downloads

These are development tools and references, not extra in-game mods. Install only the tools you need.

| Tool | What it is for | Download |
| --- | --- | --- |
| Geode SDK / loader | SDK headers, bindings, and the modding framework | https://github.com/geode-sdk/geode/releases |
| Geode CLI | Create, configure, and build Geode projects | https://github.com/geode-sdk/cli/releases |
| Official starter templates | A starting point for a new C++ Geode mod | https://github.com/geode-sdk/template-mods |
| Geode documentation | Beginner guide, C++ hooks, resources, and mod configuration | https://docs.geode-sdk.org/ |
| VS Code | Recommended editor for C++ project files | https://code.visualstudio.com/ |
| Geode VS Code extension | Helpful `mod.json` checking and editor support | https://marketplace.visualstudio.com/items?itemName=GeodeSDK.geode-vscode |

## Build environment

For Windows development, use the Geode setup instructions for the matching stable SDK version. Keep the project target aligned with **Geode 5.11.2** and **Geometry Dash 2.2081**. Do not install a Geode 6.x SDK for this project unless the project is deliberately ported to a newer Geometry Dash version.

Official getting-started guide: https://docs.geode-sdk.org/

## Planned Kitty Orb behavior

- Black orb with a purple neon glow.
- Cat-face design inspired by the user's cube 98.
- Touching the orb activates a special movement mode.
- While jump is held, the player moves diagonally upward; when released, it switches diagonally downward, creating a fast mini-wave-like zigzag.
- Releasing jump exits the special mode, as specified for this project.

## Important

The planned behavior needs custom gameplay code and compatibility testing in Geometry Dash 2.2081. A texture or editor object alone does not implement the movement mechanic. No compiled `.geode` release is available yet.

## Platform build targets

The GitHub Actions workflow builds:
- Windows (Win64)
- macOS
- iOS
- Android 32-bit (ARMv7)
- Android 64-bit (ARM64)

The official Geode build action currently documents these targets. It does not list a desktop Linux target, so Linux desktop support is not claimed. Ubuntu runners are used to compile the Android builds.
