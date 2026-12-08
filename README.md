# iDesign Engine

iDesign Engine is a custom 3D game engine written in **C++20** with an **OpenGL** renderer, an **Entity-Component-System (ECS)** core, an in-engine **ImGui editor**, and **Lua scripting**. It was built by iDesign Studio and ships with a sample game, [*Runes and Remedies*](https://drive.google.com/file/d/1qLlUc0Z11e2PmNBiQPdL5Og44cNaB0Pv/view?usp=sharing), which was made to show what the engine can do.

> Platform: Windows (x64) · Toolset: MSVC v143 (Visual Studio 2022) · Language standard: C++20

---

## Table of Contents

1. [Features](#features)
2. [Architecture Overview](#architecture-overview)
3. [Repository Layout](#repository-layout)
4. [Engine Systems](#engine-systems)
5. [Asset Pipeline](#asset-pipeline)
6. [Editor](#editor)
7. [Lua Scripting](#lua-scripting)
8. [Sample Game: Runes and Remedies](#sample-game-runes-and-remedies)
9. [Third-Party Libraries](#third-party-libraries)
10. [Building and Running](#building-and-running)
11. [Credits](#credits)

---

## Features

**Core**
- Data-oriented ECS (`Coordinator`, `EntityManager`, `ComponentManager`, `ECSystemManager`) with bitset signatures (up to 9,999 entities and 64 component types).
- Fixed-timestep game loop at 60 Hz with frame pacing and per-system timing.
- Engine state stack (`Editor`, `Play`, `Paused`, `Menu`, `Dialogue`, `Cutscene`, and more) so that gameplay and UI modes can be pushed and popped cleanly.
- Property reflection system used to drive serialization, the inspector, and ECS registration from a single description of each component.
- Event bus, message system, and timer system.

**Rendering**
- OpenGL renderer with GLFW/GLEW.
- HDR framebuffer with bloom (blur ping-pong) and a post-process pass.
- Directional, point, and spot lights, including shadow mapping and point-light shadows.
- Skinned mesh rendering with skeletal animation.
- Instanced rendering for foliage, pebbles, and particles.
- Heightmap-style terrain and a skybox.
- Frustum culling, cached per-frame entity lists, and GPU colour-picking for object selection.
- Two viewports (a main view and a secondary view) and a font/text renderer built on FreeType.
- DDS texture support alongside regular image formats.

**Physics, AI, and Audio**
- 3D rigid-body physics and raycasting with **Jolt Physics**, including trigger enter/exit events.
- Navigation mesh generation and pathfinding with **Recast & Detour**.
- 3D spatial audio with **FMOD Studio** (banks, events, listener component, BGM/SFX/master volume).

**Tooling**
- ImGui-based editor with hierarchy, inspector, asset browser, console, and transform gizmos.
- Prefab creation and instantiation, scene save/load, and entity duplication.
- JSON assets compiled into binary resources, with file-watching and hot reload.
- Lua scripts attached to entities, with hot reload and a large engine API.

---

## Architecture Overview

`main.cpp` builds everything in this order:

```
1. ecsInterface.Init()                      Global Coordinator (ECS)
2. AssetManager: CompileAllAssets()         JSON  ->  Resource/*.bin
   AssetManager: LoadAllAssets()
3. RegisterComponentTypes()                 Reflect components
   AutoRegisterAllReflectedComponents()     Hook them into the ECS
4. RegisterSystem<...>()                    Graphics, Animation, Physics, Audio, ...
5. CoreEngine::AddSystem(...)               Defines update order
6. CoreEngine::Initialize()                 Init all systems, then FMOD
7. Run cook_all.lua, load the first scene
8. CoreEngine::GameLoop()                   Fixed-timestep update
9. DestroySystems() / shutdown singletons
```

Every system derives from `ISystem` (`System.h`) and implements `Initialize()`, `Update(float dt)`, and `GetName()`. `CoreEngine` (`Core.cpp`) owns the ordered list of systems and calls `Update` on each one every logic tick. When the engine is not in `Play` mode, systems are updated with `dt = 0`, which keeps the editor responsive while freezing gameplay.

**System update order**

`Animation → Graphics → Input → ImGui → Scripting → NavMesh → Audio → Physics → Tag → PlayerInteract → FileCheck → Event → Game → Button → Dialogue → Scene → SceneInterface → Loading → Particle → Timer`

---

## Repository Layout

```
Idesign-Studio-Engine-GAM300/
└── Idesign Engine/
    ├── Idesign Engine.sln            Visual Studio solution
    ├── dll/                          Runtime DLLs copied next to the exe after build
    ├── lib/                          Third-party libraries (see below)
    └── Idesign Engine/
        ├── src/                      Engine and game source code
        ├── Assets/                   Source assets (see Asset Pipeline)
        │   ├── Audio/                FMOD banks and raw sound files
        │   ├── Font/
        │   ├── JSON/                 Asset descriptions (meshes, textures, prefabs, ...)
        │   ├── Materials/
        │   ├── Objects/              .obj / .fbx models
        │   ├── Prefabs/
        │   ├── Scripts/              Lua gameplay scripts
        │   ├── Textures/
        │   ├── shaders/              GLSL shaders
        │   └── fontshaders/
        ├── Descriptor/               .desc files describing each asset type
        ├── Resource/                 Compiled binary assets (*.bin)
        └── Scenes/                   Scene files (JSON)
```

### Inside `src/`

The source folder is flat; files group naturally by role.

| Area | Key files |
|---|---|
| **Entry / core loop** | `main.cpp`, `Core.cpp/.h`, `System.h`, `EngineState.cpp/.h`, `SignalHandler.cpp`, `Debugger.cpp/.h` |
| **ECS** | `Coordinator`, `EntityManager`, `ComponentManager`, `ComponentArray.h`, `ECSystemManager.h`, `ComponentList.h`, `Types.h` |
| **Reflection / properties** | `PropertySystem.h`, `PropertyMacro.h`, `TypeRegistry.h`, `PropertyWidget`, `*Properties.h` |
| **Rendering** | `Graphics`, `GraphicsShader`, `GraphicsWindows.cpp`, `ShaderProgram`, `Mesh`, `Camera.h`, `Lighting`, `Skybox`, `Terrain`, `FoliageRenderer`, `PebbleRenderer`, `FontSystem` |
| **Asset loading** | `AssetManager`, `AssetCompiler`, `AssetHandler.h`, `AssetLoader.h`, `MeshLoader`, `TextureLoader`, `TextureLoaderDDS`, `MaterialLoader`, `AnimationLoader`, `JsonSerialize.h` |
| **Animation** | `AnimationSystem`, `Animation.h`, `AnimationProperties.h` |
| **Physics / collision** | `PhysicsSystem`, `Collision`, `BoxColliderComponent`, `PhysicsProperties.h` |
| **AI / navigation** | `NavMeshSystem`, `NavMeshProperties.h`, `NavMeshAgentProperties.h`, `Recast/` |
| **Audio** | `AudioSystem`, `AudioComponent.h` |
| **Scripting** | `ScriptingSystem`, `ScriptProperties.h` |
| **Events / messaging** | `EventManager`, `EventSystem`, `EventSenderComponent.h`, `EventReceiverComponent.h`, `Message.h`, `MessageSystem`, `GameMessages.h` |
| **Scenes / prefabs** | `SceneManager`, `SceneInterface`, `SceneProperties.h`, `PrefabProperties.h`, `PrefabComponent.h` |
| **UI / input** | `InputHandler`, `ButtonSystem`, `ButtonComponent.h`, `DialogueSystem`, `LoadingSystem` |
| **Editor** | `ImguiManager`, `Imgui_Hierarchy.h`, `PropertyWidget`, `FileCheckSystem` |
| **Gameplay** | `GameSystem`, `PhaseManager`, `PlayerInteractSystem`, `Inventory`, `RecipeBookManager.h`, `Upgrade`, `ItemComponent.h`, `TimerSystem`, `TagManager` |
| **Math** | `Vector2D`, `Vector3D`, `Matrix3x3`, `Matrix4x4`, `MainMath` (alongside GLM) |
| **Bundled third-party code** | `rapidjson/`, `Recast/`, `backward.hpp` |

---

## Engine Systems

### ECS
The `Coordinator` is the single interface to the ECS and exists as a global (`ecsInterface`). It creates and destroys entities, registers components and systems, and sets system signatures, so each system only iterates the entities that carry the components it cares about. Components live in packed `ComponentArray`s.

Built-in components include `TransformComponent`, `HierarchyComponent`, `TagComponent`, `RenderComponent`, `LayerComponent`, `LightComponent`, `AnimationComponent`, `PhysicsBodyComponent`, `BoxColliderComponent`, `AudioComponent`, `ListenerComponent`, `NavMeshComponent`, `NavMeshAgentComponent`, `ParticleEmitterComponent`, `ButtonComponent`, `TimerComponent`, `EventSenderComponent`, `EventReceiverComponent`, `PrefabComponent`, `ItemComponent`, `PlayerComponent`, and `ScriptProperties`.

### Reflection and properties
Instead of writing serialization and inspector code per component, each component declares a property list with macros such as `PROP_INT`, `PROP_FLOAT`, `PROP_VEC3`, `PROP_BOOL`, `PROP_STRING`, and `PROP_COLOR3`, plus variants for sliders, drag fields, read-only, and hidden fields. For example:

```cpp
struct TransformComponent { glm::vec3 position, rotation, scale; bool isActive; };

inline const std::array g_TransformPropsArray = {
    PROP_VEC3(position, TransformComponent),
    PROP_VEC3(rotation, TransformComponent),
    PROP_VEC3(scale,    TransformComponent),
    PROP_BOOL(isActive, TransformComponent),
};
```

That single description is reused for JSON load/save, binary compilation, the editor's inspector widgets, and automatic ECS registration through `TypeRegistry`.

### Graphics
`Graphics` is the largest system. It owns the GLFW window (configured from the `WindowConfig` asset), the HDR/bloom pipeline, shadow passes, mesh/skinned/UI/text/transparent draw lists, debug collider rendering, picking, and the two camera views. Lua can drive the camera, light nudging, HDR and bloom values, and ground mode through the scripting API.

### Physics
`PhysicsSystem` wraps Jolt: a temp allocator, a thread-pool job system, a body interface, and a contact listener that queues trigger enter/exit events behind a mutex. It also provides `Raycast(...)`, which returns a `RaycastHit` with entity, point, normal, and distance, and `RemoveBodyForEntity(...)` for safe body removal from scripts.

### Navigation
`NavMeshSystem` collects scene geometry, converts it to Recast input, builds a Detour nav mesh, and exposes `FindPath`, `IsPointOnNavmesh`, `GetNearestPointOnNavmesh`, and `SetAgentDestination` for AI agents.

### Audio
`AudioSystem` integrates FMOD Core and FMOD Studio. It handles bank loading, event playback, 2D and 3D sources (`STEREO_2D`, `WORLD_3D`, `AMBIENT_3D`, `HYBRID`), per-channel 3D settings, listener updates from the player, and master/BGM/SFX volume. `SceneManager` also starts per-scene background music.

### Scenes and prefabs
`SceneManager` handles deferred, safe scene loading (replace or additive), unloading, and entity deletion between frames. `AssetCompiler` provides `loadScene`, `saveScene`, `CreatePrefabFromEntity`, `InstantiatePrefab` (by GUID or by name, with optional position/rotation/scale), and `DuplicateEntity`.

### Events and messaging
`EventManager`/`EventSystem` provide named events (e.g. `OnDayStart`) that scripts and C++ can fire and subscribe to, while `MessageSystem` provides a message bus between systems.

---

## Asset Pipeline

Assets are authored as readable JSON and compiled into binary for fast loading:

```
Assets/JSON/*.json  ──(AssetCompiler)──►  Resource/*.bin   +   Descriptor/*.desc
                                              │
                                      AssetManager::LoadAllAssets()
```

- Every asset gets a **GUID**, so references survive renames and moves.
- Supported asset types: **Mesh, Texture, Material, Animation, Audio, Audio Bank, Prefab, Scene, Script, and Window config**.
- Models are imported with **Assimp** (`.obj`, `.fbx`), and textures with **stb_image** or the DDS loader.
- `FileCheckSystem` watches the asset folders and notifies the editor when files change, which powers hot reload.

---

## Editor

The engine launches with an ImGui editor (`ImguiManager`) that provides:

- **Menu bar and entity menu** for creating and managing entities
- **Hierarchy panel** with parent/child relationships and sibling ordering
- **Inspector** generated automatically from the reflected property lists
- **Asset panel** with a folder tree and per-type views (meshes, textures, audio, prefabs, scenes, scripts, animations)
- **Console** for engine logs, successes, and errors
- **Transform gizmos** for the selected entity
- **Hot reload prompt** when assets or scripts change on disk
- **Debug tools** for system timings, FPS, and collider visualisation

Switch between editing and playing through the engine state stack (`Editor` / `Play`).

---

## Lua Scripting

Lua 5.4 scripts live in `Assets/Scripts/` and attach to entities through `ScriptProperties`. Each script is a Lua table with lifecycle and event functions that C++ calls through the templated `ScriptingSystem::Call<T>(entity, "FunctionName", args...)`. Void calls broadcast to every script on the entity, while typed calls return the first script's result.

The engine registers roughly 100 functions to Lua, grouped as follows:

| Category | Examples |
|---|---|
| **Input** | `IsKeyDown`, `IsMouseButtonDown`, `GetMousePosition` |
| **Entities** | `FindEntityByName`, `GetEntitiesByTag`, `AddTagToEntity`, `DestroyEntity`, `IsEntityValid`, `SpawnPrefab` |
| **Transform** | `GetPosition`, `SetPosition`, `SetRotation`, `SetScale`, `TeleportPlayer` |
| **Rendering / UI** | `SetMesh`, `SetTexture`, `SetText`, `SetTextComponent`, `CameraMove`, `SetCameraLock` |
| **Animation** | `PlayEntityAnimation`, `StopAnimation`, `SetAnimationAsset` |
| **Audio** | `PlayEntitySound`, `SetEntityVolume` |
| **Physics / AI** | `SetGravity`, `BuildNavMesh`, `PathfindTo`, `PathfindToPos` |
| **Events** | `FireEvent`, `SubscribeToEvent`, `CallLuaFunction`, `RegisterButtonCallback`, `RegisterButtonHoverCallback` |
| **Engine state** | `PushEngineState`, `PopEngineState`, `ClearEngineStates`, `IsEngineState`, `LoadScene` |
| **Dialogue** | `DialogueAdd`, `DialogueStart`, `DialogueEnd`, `DialogueIsActive` |
| **Game logic** | inventory, currency, upgrade, recipe, and phase functions (see the sample game) |

`ScriptingSystem` supports hot reloading (`HotReloadScript`) so scripts can be edited while the engine is running.

---

## Sample Game: Runes and Remedies

The engine's demo game is a potion-crafting game that cycles between a **Day phase** (gather herbs and resources by pressing `E`) and a **Night phase** (brew potions and serve customers), guided by an in-game tutorial character. It exercises most engine features:

- **PhaseManager** switches between Day and Night and fires `OnDayStart`/night events.
- **PlayerInteractSystem** handles raycast-based interaction and picking things up.
- **Inventory**, **RecipeBookManager**, and **ItemComponent** implement items, recipes, and potion results (data in `Assets/JSON/items.json`).
- **Upgrade** system covers inventory slots, backpack size, currency multiplier, and unlockable areas (Forest and Quarry).
- **DialogueSystem** drives story and tutorial text.
- **Customer and herbivore AI** uses navmesh pathfinding (`Customer.lua`, `Herbivore_AI.lua`, `Pathfinding.lua`).
- **Menus** (start, pause, settings, how-to-play, map selection, cutscene) are built from `ButtonSystem` plus the `GameState*.lua` scripts.

---

## Third-Party Libraries

| Library | Purpose |
|---|---|
| [GLFW](https://www.glfw.org/) / [GLEW](https://glew.sourceforge.net/) | Window, input, and OpenGL extension loading |
| [GLM](https://github.com/g-truc/glm) | Math |
| [Dear ImGui](https://github.com/ocornut/imgui) | Editor UI |
| [Jolt Physics](https://github.com/jrouwe/JoltPhysics) | Rigid-body physics and raycasts |
| [Recast & Detour](https://github.com/recastnavigation/recastnavigation) | Nav mesh generation and pathfinding |
| [FMOD Core / Studio](https://www.fmod.com/) | Audio and spatial sound |
| [Lua 5.4](https://www.lua.org/) | Scripting |
| [Assimp](https://github.com/assimp/assimp) | Model import |
| [FreeType](https://freetype.org/) | Font rendering |
| [stb_image](https://github.com/nothings/stb), [lodepng](https://github.com/lvandeve/lodepng), [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) | Image and model loading |
| [RapidJSON](https://rapidjson.org/), [pugixml](https://pugixml.org/) | JSON / XML |
| [RTTR](https://www.rttr.org/) | Linked into the project (the engine's own property system handles reflection) |
| [backward-cpp](https://github.com/bombela/backward-cpp) | Stack traces on crashes |

---

## Building and Running

**Requirements**
- Windows 10/11, x64
- Visual Studio 2022 with the **Desktop development with C++** workload (MSVC v143, C++20)
- A GPU and driver with OpenGL support

**Steps**
1. Clone the repository:
   ```bash
   git clone https://github.com/Joshua-Sim/Idesign-Studio-Engine-GAM300.git
   ```
2. Open `Idesign Engine/Idesign Engine.sln` in Visual Studio.
3. Select the **x64** platform and either **Debug** or **Release**.
4. Build the solution. A post-build step copies everything in `dll/` next to the executable.
5. Run with the working directory set to the project folder (`Idesign Engine/Idesign Engine/`), since the engine loads `Assets/`, `Resource/`, `Scenes/`, and `Descriptor/` using relative paths.

On startup the engine compiles and loads all assets, registers its systems, runs `Assets/Scripts/cook_all.lua`, and loads `Scenes/GameScene - WithCollision.json`.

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
