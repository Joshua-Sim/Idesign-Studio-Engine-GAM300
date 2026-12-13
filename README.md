# iDesign Engine


![Platform](https://img.shields.io/badge/platform-Windows%20x64-blue)
![C++](https://img.shields.io/badge/C%2B%2B-20-blue)
![OpenGL](https://img.shields.io/badge/OpenGL-4.3-green)
![Status](https://img.shields.io/badge/status-alpha%200.1.0-orange)

A custom **3D game engine** written in C++20 with an OpenGL renderer, an Entity-Component-System core, an in-engine ImGui editor and Lua scripting. Built by **Idesign Studio** for the DigiPen **GAM300** module.

<p align="center">
  <img src="docs/images/sample-game-menu.jpg" alt="Runes and Remedies main menu art" width="760"><br>
  <em><b>Runes &amp; Remedies</b>, the sample game built on the engine (main-menu art from the game's UI textures).</em>
</p>


iDesign Engine is a custom 3D game engine written in **C++20** with an **OpenGL** renderer, an **Entity-Component-System (ECS)** core, an in-engine **ImGui editor**, and **Lua scripting**. It was built by iDesign Studio and ships with a sample game, [*Runes and Remedies*](https://drive.google.com/file/d/1qLlUc0Z11e2PmNBiQPdL5Og44cNaB0Pv/view?usp=sharing), which was made to show what the engine can do.

> Platform: Windows (x64) · Toolset: MSVC v143 (Visual Studio 2022) · Language standard: C++20

The engine builds as a **clean engine by default**: it opens in the editor on an empty scene. The sample game is kept intact behind a single build switch ([details](#build-switches)).

**New here?** Go straight to **[docs/GETTING_STARTED.md](docs/GETTING_STARTED.md)** for the build steps, the controls, and a 10-minute first tour of the editor.

---

## Contents

1. [Highlights](#highlights)
2. [Gallery](#gallery)
3. [Quick start](#quick-start)
4. [Using the editor](#using-the-editor)
5. [Build switches](#build-switches)
6. [Architecture](#architecture)
7. [Repository layout](#repository-layout)
8. [Engine systems](#engine-systems)
9. [Asset pipeline](#asset-pipeline)
10. [Lua scripting](#lua-scripting)
11. [Logs and crash reports](#logs-and-crash-reports)
12. [Troubleshooting](#troubleshooting)
13. [Known issues](#known-issues)
14. [Roadmap](#roadmap)
15. [Third-party libraries](#third-party-libraries)
16. [Credits and license](#credits-and-license)

---

## Highlights

**Core**
- Data-oriented **ECS** (`Coordinator`, `EntityManager`, `ComponentManager`): up to 9,999 entities and 64 component types, with bitset system signatures.
- **Fixed-timestep logic (60 Hz)** with rendering once per frame afterwards, VSync matched to the monitor's refresh rate, an accurate frame limiter, and frame-time snapping to avoid periodic stutter.
- **Engine state stack** (`Editor`, `Play`, `Paused`, `Menu`, `Dialogue`, `Cutscene`, ...) so modes can be pushed and popped cleanly.
- **Property reflection**: one description per component drives JSON serialization, binary asset compilation, the inspector widgets and ECS registration.

**Rendering**
- OpenGL 4.3 core renderer: HDR framebuffer with bloom, directional/point/spot lights, shadow maps (including point-light shadows), skinned meshes with skeletal animation, instanced rendering, skybox with a day/night blend, GPU colour-picking, frustum culling, and FreeType text.
- Two independent views (a scene camera and a game camera) rendered to framebuffers shown inside the editor.

**Simulation**
- **Jolt Physics** (rigid bodies, raycasts, trigger enter/exit events), **Recast & Detour** navigation meshes and agents, **FMOD** spatial audio with banks and events.

**Tooling**
- **ImGui editor** with dockable panels, hierarchy with drag-and-drop reparenting, auto-generated inspector, asset browser, console, transform gizmos, prefabs, and scene save/load.
- **Lua 5.4** scripting with hot reload and an engine API of around 100 functions.
- Asset hot-reload prompt, crash reports, and a rotating log file.

---

## Gallery

**The engine's default sky.** An empty scene in the clean engine shows this day/night skybox (the real cubemap faces from `Assets/Textures`, laid out as a ring). Hold `N` / `M` to cross-fade between the two.

![Noon and midnight skybox](docs/images/skybox-day-night.jpg)

**The default editor layout** (diagram of the layout built on first run or via *Windows > Reset Layout*):

![Default editor layout](docs/images/editor-default-layout.png)

> Editor screenshots are welcome. See [docs/images/README.md](docs/images/README.md) for the shots that would round this page out.

---

## Quick start

**Requirements:** Windows 10/11 (x64), a GPU and driver that support **OpenGL 4.3**, and **Visual Studio 2022** with the *Desktop development with C++* workload (MSVC v143, C++20). All other libraries ship inside the repository under `lib/` and `dll/`.

```bash
git clone https://github.com/Joshua-Sim/Idesign-Studio-Engine-GAM300.git
cd Idesign-Studio-Engine-GAM300
git checkout m5-main          # latest engine work (update this once it is merged to main)
```

1. Open `Idesign Engine/Idesign Engine.sln` in Visual Studio.
2. Choose **Release | x64** and build. A post-build step copies the DLLs from `dll/` next to the executable.
3. Press **F5** (or Ctrl+F5). Visual Studio runs the engine from the project folder `Idesign Engine/Idesign Engine/`, which is where `Assets/`, `Scenes/` and `Resource/` live.

You should get a normal, resizable **1920x1080 window** (smaller on a 1080p screen so the title bar stays reachable) with the **editor open on an empty scene**: just the skybox.

> **Debug|x64** needs two extra steps (copy the DLLs by hand, and possibly swap the Jolt library). See [Troubleshooting](#troubleshooting).
>
> Running the `.exe` straight from `x64/Release/` only works when `Assets/` sits next to it, which is what a packaged release does. During development, run from Visual Studio.

---

## Using the editor

The editor starts open. `=` switches between the editor and the game view, and `TAB` moves keyboard and mouse input between the editor UI and the game.

| Panel | What it does |
|---|---|
| **Entity List [Hierarchy]** | Every entity in the scene. Click to select, drag onto another entity to reparent, right-click to *Duplicate* or *Create Prefab*. |
| **Entity** | Create basic, shape (box, sphere, triangle) and text entities; delete the selection or everything. |
| **Entity Properties** | Inspector for the selected entity: name, tags and every component, generated from the reflection system. |
| **Main / Secondary Viewport** | The scene view and the game view (`F2` / `F3` choose which is "main"). Click to pick an entity. |
| **Gizmos** | Translate / rotate / scale, local or world space. |
| **Game Controls** | Play, Pause, Stop and a collider-debug toggle. |
| **Project** | Asset browser (folders and per-type tabs); the audio tab previews sounds and adds them to the selected entity. |
| **Console Window** | Engine log with level filters and a case-insensitive text filter. |

**Camera:** hold the **right mouse button** and use `W A S D` to fly, `Q` / `E` for down / up, `Shift` for speed.

Full controls, a guided first 10 minutes, and tips are in **[docs/GETTING_STARTED.md](docs/GETTING_STARTED.md)**.

---

## Build switches

Defined in `src/EngineConfig.h`. Override any of them without editing source via *Project Properties > C/C++ > Preprocessor > Preprocessor Definitions*.

| Switch | Default | Effect |
|---|---|---|
| `IDESIGN_ENABLE_GAMEPLAY` | `0` | `0`: clean engine. Starts in the editor on an empty scene; the sample game's systems (`GameSystem`, `PlayerInteractSystem`, `SceneInterface`), inventory/hotbar, cheat keys and gameplay hotkeys are inactive. `1`: the *Runes & Remedies* sample game with its intro and game scene. |
| `IDESIGN_PROCEDURAL_ENVIRONMENT` | follows `IDESIGN_ENABLE_GAMEPLAY` | The sample game's generated world (flat terrain, pine trees, pebbles, grass texture, ground-clamped camera). Off in the clean engine, so the empty scene is just the skybox. |
| `Graphics::kEnableVSync` | `true` | VSync with a swap interval matched to the refresh rate (60 Hz = 1, 120 Hz = 2, ...). When off, a 60 FPS frame limiter takes over. |
| `IDESIGN_ENGINE_VERSION` | `"0.1.0"` | Shown in the window title, the log header and crash reports. |

All gameplay source files stay compiled in both modes, so nothing was deleted and the sample game can be re-enabled at any time.

---

## Architecture

**Start-up order** (`main.cpp`):

```
 1. Find Assets/ and start the file logger (Logs/engine.log)
 2. Create the ECS (Coordinator) and the Graphics system / window
 3. AssetManager: compile JSON assets to Resource/*.bin, then load them all
 4. Register component types (reflection) and systems
 5. CoreEngine::AddSystem(...)  defines the update order
 6. CoreEngine::Initialize()    initialise every system, then FMOD
 7. Run Assets/Scripts/cook_all.lua, push the start-up engine state and load the first scene
 8. CoreEngine::GameLoop()
 9. Destroy systems and shut down
```

**The game loop** runs in two stages:

| Stage | Runs | Systems |
|---|---|---|
| **Fixed** | 0..N times per frame at a constant 60 Hz | Animation, Input, Scripting, NavMesh, Audio, Physics, Tag, FileCheck, Event, Button, Dialogue, Scene, Loading, Particle, Timer (plus the sample game's systems when enabled) |
| **Frame** | exactly once per rendered frame, after the logic steps | Graphics, ImGui (editor UI and the buffer swap) |

Events are polled once per frame. When the engine is not in `Play` mode, fixed-stage systems update with `dt = 0`, which freezes gameplay while the editor stays responsive.

Every system derives from `ISystem` (`System.h`) and implements `Initialize()`, `Update(float dt)` and `GetName()`; rendering systems override `GetUpdateStage()` to return `UpdateStage::Frame`.

---

## Repository layout

```
Idesign-Studio-Engine-GAM300/
├── README.md
├── docs/                         Getting started guide and images
└── Idesign Engine/
    ├── Idesign Engine.sln        Visual Studio solution
    ├── dll/                      Runtime DLLs (copied next to the exe on Release builds)
    ├── lib/                      Third-party headers and libraries (incl. vcpkg and Jolt builds)
    └── Idesign Engine/           The engine project and its runtime content
        ├── src/                  Engine source (flat folder, see the map below)
        ├── Assets/               Source assets: Audio, Font, JSON, Materials, Objects,
        │                         Prefabs, Scripts (Lua), Textures, shaders
        ├── Descriptor/           .desc files describing each asset type
        ├── Resource/             Compiled binary assets (*.bin)
        └── Scenes/               Scene files (JSON); EmptyScene.json is the clean-engine start
```

<details>
<summary><b>Source map (<code>src/</code>)</b></summary>

| Area | Key files |
|---|---|
| Entry and core loop | `main.cpp`, `Core.cpp/.h`, `System.h`, `EngineState`, `EngineConfig.h`, `Startup.h`, `SignalHandler`, `Debugger` |
| ECS | `Coordinator`, `EntityManager`, `ComponentManager`, `ComponentArray.h`, `ECSystemManager.h`, `ComponentList.h`, `Types.h` |
| Reflection and properties | `PropertySystem.h`, `PropertyMacro.h`, `TypeRegistry.h`, `PropertyWidget`, `*Properties.h` |
| Rendering | `Graphics`, `GraphicsShader`, `ShaderProgram`, `Mesh`, `Camera.h`, `Lighting`, `Skybox`, `Terrain`, `FoliageRenderer`, `PebbleRenderer`, `FontSystem` |
| Assets | `AssetManager`, `AssetCompiler`, `MeshLoader`, `TextureLoader(DDS)`, `MaterialLoader`, `AnimationLoader`, `JsonSerialize.h` |
| Animation | `AnimationSystem`, `Animation.h` |
| Physics and navigation | `PhysicsSystem`, `Collision`, `NavMeshSystem`, `Recast/` |
| Audio | `AudioSystem`, `AudioComponent.h` |
| Scripting | `ScriptingSystem`, `ScriptProperties.h` |
| Events and messages | `EventManager`, `EventSystem`, `Message.h`, `MessageSystem` |
| Scenes and prefabs | `SceneManager`, `SceneInterface`, `PrefabProperties.h` |
| UI and input | `InputHandler`, `ButtonSystem`, `DialogueSystem`, `LoadingSystem` |
| Editor | `ImguiManager`, `Imgui_Hierarchy.h`, `PropertyWidget`, `FileCheckSystem` |
| Sample game | `GameSystem`, `PhaseManager`, `PlayerInteractSystem`, `Inventory`, `RecipeBookManager`, `Upgrade`, `ItemComponent` |
| Bundled third-party | `rapidjson/`, `Recast/`, `backward.hpp` |

</details>

---

## Engine systems

- **ECS.** The `Coordinator` (global `ecsInterface`) creates entities, registers components and systems, and sets system signatures so each system only iterates the entities that carry the components it needs. Built-in components include `Transform`, `Hierarchy`, `Tag`, `Render`, `Layer`, `Light`, `Animation`, `PhysicsBody`, `BoxCollider`, `Audio`, `Listener`, `NavMesh`, `NavMeshAgent`, `ParticleEmitter`, `Button`, `Timer`, `EventSender/Receiver`, `Prefab` and `Script`.
- **Reflection.** Components declare a property list with macros such as `PROP_FLOAT`, `PROP_VEC3` and `PROP_BOOL`; the same list serialises to JSON, compiles to binary, builds the inspector and registers the component.
- **Graphics.** Owns the GLFW window, the HDR/bloom pipeline, shadow passes, the draw lists (mesh, skinned, UI, text, transparent), debug collider rendering, picking and both camera views.
- **Physics.** Jolt Physics with a job system, body interface and contact listener (trigger events are queued behind a mutex), plus `Raycast(...)`.
- **Navigation.** Recast builds a Detour nav mesh from scene geometry; `FindPath`, `IsPointOnNavmesh` and `SetAgentDestination` drive agents.
- **Audio.** FMOD Core and Studio: banks, events, 2D and 3D sources, listener, and master/BGM/SFX volume.
- **Scenes and prefabs.** `SceneManager` loads (replace or additive) and unloads scenes between frames; `AssetCompiler` creates and instantiates prefabs and duplicates entities.
- **Events and messages.** Named events (e.g. `OnDayStart`) that scripts and C++ can fire and subscribe to, plus a message bus between systems.

---

## Asset pipeline

```
Assets/JSON/*.json  --(AssetCompiler)-->  Resource/*.bin  +  Descriptor/*.desc
                                              |
                                     AssetManager::LoadAllAssets()
```

- Every asset has a **GUID**, so references survive renames and moves.
- Asset types: mesh, texture, material, animation, audio, audio bank, prefab, scene, script and window config.
- Models load through **Assimp** (`.obj`, `.fbx`), textures through **stb_image** or the DDS loader.
- `FileCheckSystem` watches the asset folders; when a file changes the editor shows a **Hot Reload** dialog with *Hot Reload* and *Ignore*.
- Assets are compiled on start-up, which writes to `Resource/`, so the game folder must be writable.

---

## Lua scripting

Lua 5.4 scripts live in `Assets/Scripts/` and attach to entities through `ScriptProperties`. Each script is a table with lifecycle and event functions that C++ calls through `ScriptingSystem::Call<T>(entity, "FunctionName", ...)`. Scripts can be hot-reloaded while the engine runs.

The engine exposes around 100 functions to Lua: input (`IsKeyDown`, `GetMousePosition`), entities (`FindEntityByName`, `GetEntitiesByTag`, `SpawnPrefab`, `DestroyEntity`), transforms (`GetPosition`, `SetPosition`, `SetRotation`), rendering and UI (`SetMesh`, `SetTexture`, `SetText`), animation, audio (`PlayEntitySound`), physics and navigation (`SetGravity`, `PathfindTo`), events (`FireEvent`, `SubscribeToEvent`), engine state (`PushEngineState`, `LoadScene`) and dialogue.

---

## Logs and crash reports

| Where | What |
|---|---|
| `Logs/engine.log` | Everything printed to the console is mirrored here (a Release build has no console window). The previous four runs are kept as `engine.1.log` to `engine.4.log`. Falls back to a temp folder if the install folder is not writable. |
| `error_log/crash_<timestamp>.txt` | Written automatically on a crash: engine version plus a stack trace. |
| Start-up checks | If no OpenGL 4.3 window can be created, a message box explains why and the engine exits cleanly. If `Assets/` is not in the current folder but sits next to the executable, the engine switches to the executable's folder. |

When reporting a problem, attach `Logs/engine.log` and any `error_log/crash_*.txt`.

---

## Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| "Could not create an OpenGL 4.3 window" | The GPU or driver does not support OpenGL 4.3. Update the graphics driver, or run on a different GPU. Details are in `Logs/engine.log`. |
| Missing `.dll` error on start | Copy everything from `dll/` next to the executable. Only **Release** does this automatically after the build. |
| **Debug|x64** fails with `LNK2038` mentioning `_ITERATOR_DEBUG_LEVEL` or `RuntimeLibrary` | The Jolt library in `lib/Jolt/out/build/x64-Debug/` is a release-runtime build. The real debug build is `x64-Debug/Jolt Lib variant/Jolt.lib`; copy it over `x64-Debug/Jolt.lib`. |
| Engine cannot find `Assets/` | Run it from the project folder `Idesign Engine/Idesign Engine/` (Visual Studio does this), or keep `Assets/` next to the executable. |
| The editor ignores the mouse and keyboard | Input is on the game. Press `TAB` to give it back to the editor. |
| Panels are in the wrong place or missing | *Windows > Reset Layout*. The layout is saved to `imgui.ini` in the project folder; deleting that file also resets it. |
| Window larger than the screen | It shrinks to fit the work area on small monitors. You can also resize it freely. |

---

## Known issues

- Typing the letters **N, M, O, P or Y** into an ImGui text field also triggers the skybox fade, HDR exposure and state-stack hotkeys, because those hotkeys read the keyboard directly.
- Prefab drag-and-drop spawns only when dropped on the **Secondary Viewport**, not the Main Viewport.
- The viewports render at window size and are scaled into their panels, rather than rendering at panel size.
- Logic runs at 60 Hz without render interpolation, so motion can judder slightly on 144 Hz displays (it is smooth at 60, 120 and 240 Hz).
- The hierarchy panel does not clip rows, so very large scenes are slower than they need to be.
- There is no undo/redo yet.
- The **Play** button pushes the sample game's Play + Menu states; a dedicated clean-engine play mode is planned.
- No `LICENSE` file has been chosen yet (see below).

---

## Roadmap

- [x] Fixed-step logic with a once-per-frame render stage, VSync and frame pacing
- [x] Persistent dockable editor layout, new font and theme, faster console and hierarchy
- [x] Clean engine mode, windowed start, empty scene
- [x] Log file, crash reports, start-up checks, version string
- [ ] Viewports that render at panel size, a play/pause/stop toolbar, and input focus that follows the mouse
- [ ] Undo/redo, hierarchy search and rename, multi-select, delete/duplicate shortcuts
- [ ] Render interpolation for high-refresh displays
- [ ] Shader uniform caching and other performance work
- [ ] Packaged release (zip/installer), third-party notices, and a chosen engine licence

---

## Third-party libraries

Versions were read from the bundled headers. A consolidated `THIRD_PARTY_NOTICES` file is planned before the first binary release.

| Library | Version | Used for | License |
|---|---|---|---|
| [Dear ImGui](https://github.com/ocornut/imgui) (docking) | 1.91.5 | Editor UI | MIT |
| [ImGuizmo](https://github.com/CedricGuillemet/ImGuizmo) | n/a | Transform gizmos | MIT |
| [GLFW](https://www.glfw.org/) | 3.4 | Window and input | zlib/libpng |
| [GLEW](https://glew.sourceforge.net/) | 2.3 | OpenGL loading | Modified BSD / MIT |
| [GLM](https://github.com/g-truc/glm) | 1.0.2 | Math | MIT |
| [Jolt Physics](https://github.com/jrouwe/JoltPhysics) | 5.4.1 | Physics | MIT |
| [Recast & Detour](https://github.com/recastnavigation/recastnavigation) | 1.6.0 | Navigation | zlib |
| [FMOD Core / Studio](https://www.fmod.com/) | n/a | Audio | **Proprietary** (Firelight Technologies). Distribution requires FMOD's own license and credit line. |
| [Lua](https://www.lua.org/) | 5.4.2 | Scripting | MIT |
| [Assimp](https://github.com/assimp/assimp) | 6.0.2 | Model import | BSD-3 |
| [FreeType](https://freetype.org/) | 2.13.3 | Font rendering | FreeType License / GPLv2 |
| [RTTR](https://www.rttr.org/) | 0.9.6 | Linked (the engine uses its own reflection) | MIT |
| [stb_image](https://github.com/nothings/stb) | n/a | Image loading | MIT / public domain |
| [RapidJSON](https://rapidjson.org/) | bundled | JSON | MIT |
| [backward-cpp](https://github.com/bombela/backward-cpp) | bundled | Stack traces | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | n/a | Editor font | Apache-2.0 |

---

## Credits

Built by **iDesign Studio** as a Singapore Institute of Technology (Joint-Degree with DigiPen Institute of Technology) project.

### Authors & Developers
- Joshua Sim Yue Chen
- Edwin Leow 
- Victor Lee
- Dylan Lau 
- Teo Joel
- Jason Yeo
- Belinda Chua 
- Dylan Lau
- Jay Lim
- Jasper Ho
- Sim Rui Jie

The original `CoreEngine` framework is credited to Chris Peters.

Copyright © 2024–2025 DigiPen Institute of Technology. All rights reserved unless a license file states otherwise.
