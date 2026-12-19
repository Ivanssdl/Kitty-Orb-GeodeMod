# Kitty-Orb-GeodeMod

A Geometry Dash Geode mod project for a custom Kitty Orb.

## Target setup

- Geometry Dash: **2.2081**
- Geode: **5.11.2**
- Language: **C++**

> This repository is a work in progress. The custom orb and its hold-to-zigzag gameplay behavior are not implemented yet.

## Recommended editor mods

These mods can make it easier to create, arrange, and inspect objects while designing and testing Kitty Orb. They are **separate Geode mods**: this repository does not bundle or automatically install them. Search for their names in Geode's in-game mod browser.

| Mod | How it helps |
| --- | --- |
| **Object Workshop** | Browse, download, and share community-made objects for visual prototyping. |
| **Allium Drawing Tool** | Draw custom shapes and create visual elements in the editor. |
| **NinKaz's Editor Utils** | Multi-edit triggers, filter selections, and manage pasted object properties more easily. |
| **Object Groups** | Organize editor objects into custom tabs and groups. |

Object Workshop and Allium Drawing Tool are listed for Geometry Dash 2.2081. NinKaz's Editor Utils supports Windows, macOS, and Android. Check each mod's Geode page for current platform compatibility before installing.

## Developer tools

These are tools for developing the actual C++ Geode mod, not in-game editor mods.

| Tool | What it is for | Download |
| --- | --- | --- |
| Geode SDK / loader | SDK headers, bindings, and the modding framework | https://github.com/geode-sdk/geode/releases |
| Geode CLI | Create, configure, and build Geode projects | https://github.com/geode-sdk/cli/releases |
| Official starter templates | A starting point for a new C++ Geode mod | https://github.com/geode-sdk/template-mods |
| Geode documentation | Beginner guide, C++ hooks, resources, and mod configuration | https://docs.geode-sdk.org/ |
| VS Code | Recommended editor for C++ project files | https://code.visualstudio.com/ |

## Build environment

Keep the project target aligned with **Geode 5.11.2** and **Geometry Dash 2.2081**. Do not install a Geode 6.x SDK for this project unless it is deliberately ported to a newer Geometry Dash version.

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

The intended build targets are:
- Windows 64-bit
- macOS
- Android 32-bit (ARMv7)
- Android 64-bit (ARM64)

iOS is currently excluded from the project targets.
