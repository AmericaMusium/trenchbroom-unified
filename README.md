# TrenchBroom

[![TrenchBroom Icon](app/TrenchBroom/resources/graphics/images/AppIcon.png)](https://www.youtube.com/watch?v=shcAvnYp9ow)

TrenchBroom is a modern cross-platform level editor for Quake-engine based games.

- Trailer:   https://www.youtube.com/watch?v=shcAvnYp9ow
- Website:   https://github.com/TrenchBroom/TrenchBroom
- Discord:   https://discord.gg/WGf9uve
- Mastodon:  https://mastodon.gamedev.place/@trenchbroom
- Bluesky:   https://bsky.app/profile/trenchbroom.bsky.social
- Video Tutorial Series:  https://www.youtube.com/playlist?list=PLgDKRPte5Y0AZ_K_PZbWbgBAEt5xf74aE
- Manual:    https://trenchbroom.github.io/manual/latest

## Unified build: TrenchBroom NG + ReyondBroom

This repository is a unified fork that merges two feature branches of
TrenchBroom NG into a single codebase:

- **KreedzBroom line** (Play Mode with embedded Counter-Strike 1.6 movement,
  asset library, custom theming, GoldSrc entity rendering, lightmaps, MCP and
  Python automation, Smart Face Selection, Chamfer/Path/Terrain tools);
- **ReyondBroom line** (Array, Sculpt, Polygon Cut/Spawn, Bezier Bend,
  Symmetry, Rock/Terrain generators, Subdivision tools; Bevel/Inset/Spin face
  and edge modes; Settle with Bullet physics, Fracture, Perforate, Spawn
  Master, Unity Sync, Entity list and Prefab inspectors, guide capture,
  preview Quake lighting, grid rotation, non-Latin keyboard layout fix for
  fly mode on Windows).

Everything can be mixed freely at runtime: **File → Preferences → "Reyond
Tools"** has a master switch plus per-tool checkboxes (Array, Sculpt, Polygon
Cut/Spawn, Bezier Bend, Symmetry, Generators, Subdivision), face/edge modes
(Bevel/Inset/Spin), Quake lighting preview, grid rotation and the unified 3D
grid. The KreedzBroom options live in the "KreedzBroom" pane. All toggles
default to on.

### Building

Prerequisites: CMake ≥ 3.20, a C++20 compiler, Qt 6 (Core, Widgets, OpenGL,
OpenGLWidgets, Network, Svg, Test, Multimedia, Concurrent, Qml) and Python 3.
All other dependencies (including Bullet Physics for the Settle tool) are
fetched automatically by CPM at configure time — no submodules, no vcpkg.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/path/to/Qt6
cmake --build build --parallel
```

Windows x64 CI builds run automatically on push (`.github/workflows/ci.yml`
→ `ci-windows.yml`, windows-2022, Qt 6.10.3 via install-qt-action). Release
packaging uses `CI-windows.bat` / the existing `release.yml` pipeline.

### Notes on the merge

- Bullet Physics is wired through CPM (`cmake/dependencies/bullet.cmake`),
  replacing ReyondBroom's vcpkg setup for a single dependency system.
- Tool toggles are enforced in `MapViewToolBox` (28 call sites) and
  `SwitchableMapViewContainer`, so disabled tools gray out in menus and the
  toolbar but everything keeps compiling and running.
- The fly-mode WASD fix uses native virtual keys on Windows, so movement works
  on Russian and other non-Latin layouts.

## Features
* **General**
  - Full support for editing in 3D and in up to three 2D views
  - High performance renderer with support for huge maps
  - Unlimited Undo and Redo
  - Macro-like command repetition
  - Issue browser with automatic quick fixes
  - Point file support
  - Automatic backups
  - .obj file export
  - Free and cross platform
* **Brush Editing**
  - Robust vertex editing with edge and face splitting and manipulating multiple vertices together
  - Clipping tool with two and three points
  - Scaling and shearing tools
  - CSG operations: merge, subtract, intersect
  - UV view for easy texture manipulations
  - Precise texture lock for all brush editing operations
  - Multiple material collections
* **Entity Editing**
  - Entity browser with drag and drop support
  - Support for FGD and DEF files for entity definitions
  - Mod support
  - Entity link visualization
  - Displays 3D models in the editor
  - Smart entity property editors
* **Supported Games**
  - Quake (Standard and Valve 220 file formats)
  - Quake 2
  - Quake 3 (partial, no patches or brush primitives yet)
  - Hexen 2
  - Daikatana
  - Generic (for custom engines)
  - More games can be supported with custom game configurations


## Releases

Binary builds are available from [releases](https://github.com/kduske/TrenchBroom/releases).

## Compiling

Read [BUILD.md](BUILD.md) for instructions.

# Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for more information.

# Credits
- [Qt](https://www.qt.io/)
- [FreeType](https://www.freetype.org/)
- [FreeImage](https://freeimage.sourceforge.io/)
- [TinyXML](http://www.grinninglizard.com/tinyxml/)
- miniz
- [Assimp](https://www.assimp.org/)
- [Catch2](https://github.com/catchorg/Catch2)
- [CMake](https://cmake.org/)
- [Pandoc](https://www.pandoc.org/)
- Quake icons by [Th3 ProphetMan](https://www.deviantart.com/th3-prophetman)
- Hexen 2 icon by [thedoctor45](https://www.deviantart.com/thedoctor45)
- [Source Sans Pro](https://fonts.google.com/specimen/Source+Sans+Pro) font

## Changes

See [releases](https://github.com/TrenchBroom/TrenchBroom/releases) for latest changes.
