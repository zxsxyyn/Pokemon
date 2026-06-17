# AGENTS.md

## Project Overview

C++17 2D tile-based Pokémon-style RPG game engine using SDL3. Windows-only, compiled with MSVC via CMake + Ninja.

---

## Build, Lint, and Test Commands

### Build

```bash
# Configure (generates build/compile_commands.json)
cmake -B build -G Ninja

# Build
cmake --build build                  # via CMake
ninja -C build                       # directly (if ninja on PATH)

# The executable is at build/pokemon_demo.exe
```

### Formatting

Formatting is enforced by `.clang-format` (Google-based, 120col, 4-space indent).
Run via IDE (VS Code C/C++ extension with "Format on Save") or CLI:

```bash
clang-format -i path/to/file.cpp
```

### Linting

No linter or static analysis is currently configured. The project uses `compile_commands.json`
for clangd-based IDE support (VSCode settings at `.vscode/settings.json`).

### Tests

There is no test framework. Ad-hoc tests live in the `unitTest()` function in `main.cpp`.
When adding tests, call them from `unitTest()` before `GameApp` initialization.

---

## Code Style Guidelines

### Header Guards

Use `#pragma once` — never use `#ifndef` / `#define` / `#endif` guards.

### Include Order

Group includes with blank lines between groups, in this order:

1. **Own header** (bare filename, e.g. `"SpriteComponent.h"`)
2. **Standard library** (`<memory>`, `<cstdint>`, etc.)
3. **Third-party** (`<spdlog/spdlog.h>`, `<SDL3/SDL.h>`, `<magic_enum/magic_enum.hpp>`, etc.)
4. **Project headers** using path-based includes:
   - Engine: `"engine/component/Component.h"`, `"engine/core/Context.h"`
   - Game: `"game/player/PlayerComponent.h"`, `"state/IdleState.h"`

Keep forward declarations in headers to minimize include dependencies.
Use the `extern` pattern for SDL types rather than including their full headers.

Example:

```cpp
#include "SpriteComponent.h"

#include <optional>

#include "TransformComponent.h"
#include "engine/core/Context.h"
#include "engine/render/RenderManager.h"
```

### Naming Conventions

| Item               | Convention                    | Example                      |
|--------------------|-------------------------------|------------------------------|
| Classes / Structs  | PascalCase                    | `PlayerComponent`            |
| Functions / Methods | camelCase                     | `handleInput()`, `loadMap()` |
| Member variables   | camelCase with `__` suffix    | `owner__`, `isRunning__`     |
| Local variables    | camelCase or `snake_case`     | `type_index`, `_Dt`          |
| Enum values        | UPPER_CASE                    | `Direction::UP`              |
| Files              | PascalCase matching class     | `GameObject.h`, `GameObject.cpp` |
| Namespaces         | Not used (global namespace)   | —                            |

### Formatting

- **Based on Google style** with overrides in `.clang-format`
- **Column limit:** 120 characters
- **Indent:** 4 spaces (no tabs)
- **Braces:** New line for class/struct/enum/function; same line for control flow (`if`, `for`, `while`)
- **Pointer alignment:** Right (`int *ptr`)
- **Bin pack:** off (`BinPackArguments: false`, `BinPackParameters: false`)
- Always add trailing commas in multi-line initializer lists

### Const Correctness

- Getters return by reference or `const` value
- Prefer `const` on function parameters that are not modified
- Use `const` on member functions that don't mutate state

### Error Handling

- Log errors via `spdlog::error()` or `spdlog::warn()`
- `init()` methods return `bool` — `false` on failure, caller handles early termination
- No exceptions are thrown or caught
- Resource loading failures are handled via null checks with `spdlog` logging

---

## Architecture Patterns

### Global Context

`g_ctx` is a `Context*` singleton initialized in `GameApp::init()`. It provides access to all engine
subsystems (renderer, camera, input, physics, scene manager, resource manager). Components access
it freely — no dependency injection:

```cpp
extern Context *g_ctx;   // declared in engine/core/Context.h

// Usage:
g_ctx->getCamera().setViewPort(...);
g_ctx->getResourceManager().getTexture(...);
```

### ECS-Lite Component System

Components derive from `Component` (in `engine/component/Component.h`):

```cpp
class Component {
    virtual void init() {}
    virtual void handleInput() {}
    virtual void update(float dt) = 0;  // pure virtual
    virtual void render() {}
    virtual void cleanup() {}
};
```

Components are owned by `GameObject` via `std::unique_ptr`, stored in a map keyed by
`std::type_index` — **one component per type per GameObject**. Attach with:

```cpp
auto* sprite = gameObject->addComponent<SpriteComponent>(textureKey, srcRect);
```

`addComponent<T>()` calls `setOwner(this)` and `init()` automatically. Retrieve with
`getComponent<T>()` which returns `nullptr` if the component is not present.

**Lifecycle order each frame** (called in `GameObject::update()` and `handleInput()`):
1. `handleInput()` on all components
2. `update(dt)` on all components
3. `render()` is managed separately by `RenderManager`

### State Machine (Player)

Player behavior uses a state pattern under `src/game/player/state/`:

```cpp
class State {
    virtual void enter() {}
    virtual std::unique_ptr<State> handleInput() { return nullptr; }
    virtual std::unique_ptr<State> update(float dt) { return nullptr; }
    virtual void exit() {}
};
```

States transition by returning a `std::unique_ptr<State>` from `handleInput()` or `update()`.
`nullptr` means stay in the current state. Known states: `IdleState`, `WalkState`, `TurnState`.

### Sequence Utility

`src/engine/utils/Sequence.h` provides a fluent API for choreographed actions:

```cpp
seq.when([&]{ return doorClosed; })
   .then([&]{ showText("Door opened!"); })
   .wait(1.0f)
   .then([&]{ scene.loadNext(); });
seq.start();  // call update(dt) each frame
```

### TileMap Loading

Maps are Tiled Editor `.tmj` JSON files parsed by `engine/scene/TileMapLoader`.
Reference the Tiled project file at `tilemap/pokemon.tiled-project` for custom property types.

---

## File Organization

```
src/
├── engine/
│   ├── component/     # Base Component + reusable components (sprite, animation, physics, tilemap, etc.)
│   ├── core/          # GameApp, Context, Config, Input, GameClock, PhysicalEngine
│   ├── object/        # GameObject
│   ├── render/        # Renderer, RenderManager, Camera, Sprite, Animation
│   ├── resource/      # ResourceManager, Texture/Audio/Font managers
│   ├── scene/         # Scene, SceneManager, TileMapLoader
│   └── utils/         # Sequence, math.h
└── game/
    ├── common/        # define.h (Direction enum, shared game types)
    ├── objects/       # Game-specific components (teleport, doors, exits, stairs)
    └── player/        # PlayerComponent + state machine (Idle/Walk/Turn states)

main.cpp               # Entry point, scene setup, unitTest()
CMakeLists.txt         # Build config
.clang-format          # Formatting rules
thirdparty/            # Vendored libs (SDL3, glm, jsoncpp, spdlog, magic_enum)
tilemap/               # Tiled Editor assets and map files
```
