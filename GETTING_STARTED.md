# Getting started with Idesign Engine

How to build and run the engine, find your way around the editor, and complete a first 10-minute tour. For an overview of the engine itself, see the [README](../README.md).

> **Version note.** This guide describes the clean-engine build (`IDESIGN_ENABLE_GAMEPLAY=0`, the default). Controls marked *(sample game)* only do something when the sample game is enabled.

---

## 1. Before you start

| You need | Notes |
|---|---|
| Windows 10 or 11, 64-bit | The engine is Windows only. |
| A GPU and driver with **OpenGL 4.3** | If the window cannot be created you will see an error box explaining this. |
| **Visual Studio 2022** | *Desktop development with C++* workload, MSVC v143, C++20. |
| Git | Everything else (libraries, DLLs) is in the repository. |

## 2. Build and run

```bash
git clone https://github.com/Joshua-Sim/Idesign-Studio-Engine-GAM300.git
cd Idesign-Studio-Engine-GAM300
git checkout m5-main
```

1. Open `Idesign Engine/Idesign Engine.sln`.
2. Select **Release | x64** and build (*Build > Build Solution*). A post-build step copies the DLLs from `dll/` next to the executable.
3. Press **F5** to run with the debugger, or **Ctrl+F5** to run without it.

Visual Studio starts the engine with the project folder `Idesign Engine/Idesign Engine/` as the working directory. That matters, because the engine loads `Assets/`, `Resource/`, `Scenes/` and `Descriptor/` relative to it.

**The first run is slower.** The engine compiles every JSON asset into `Resource/*.bin` on start-up. Later runs only recompile what changed.

**Debug builds** need two extra things: copy the DLLs from `dll/` into the Debug output folder once (only Release does this automatically), and, if the linker reports `LNK2038`, replace `lib/Jolt/out/build/x64-Debug/Jolt.lib` with `x64-Debug/Jolt Lib variant/Jolt.lib`. See the [README troubleshooting table](../README.md#troubleshooting).

## 3. What you should see on first launch

- [ ] A normal window, about **1920x1080**, centred on your primary monitor (smaller on a 1080p screen so the title bar stays visible).
- [ ] The **editor is open** with panels arranged as in the diagram below.
- [ ] The scene is **empty**: just the sky, with no terrain, trees or UI.
- [ ] The normal Windows mouse cursor.
- [ ] A new `Logs/engine.log` starting with `=== Idesign Engine 0.1.0 | log started ... ===`.

![Default editor layout](images/editor-default-layout.png)

If the panels are anywhere else, choose **Windows > Reset Layout**. Your layout is remembered between runs in `imgui.ini` (project folder).

---

## 4. A tour of the editor

| Panel | Use it to |
|---|---|
| **Entity List [Hierarchy]** | See every entity. **Click** to select. **Drag** an entity onto another to make it a child. **Right-click** for *Duplicate Entity* and *Create Prefab from Entity*. |
| **Entity** | *Create New Entity*: a **Basic** entity, a **Shape** entity (None, Box, Sphere or Triangle) or a **Text** entity. *Entity Management*: delete the selected entity, or delete **all** entities (both ask for confirmation). |
| **Entity Properties** | Edit the selected entity. Sections for **Name**, **Tags** (*Add Tag* / *Remove*) and every component it has, with widgets generated from each component's property list. |
| **Main Viewport** / **Secondary Viewport** | Two views of the world: the **scene camera** (the one you fly) and the **game camera**. `F2` makes the scene camera the main view and `F3` makes the game camera the main view. **Left-click an object** to select it. |
| **Gizmos** | Tick **Enabled**, then choose **Translate**, **Rotate** or **Scale**, in **Local** or **World** space. Drag the handles on the selected entity in the viewport. |
| **Game Controls** | **Play**, **Pause**, **Stop**, and **Debug** (toggles collider outlines). |
| **Project** | Browse assets: a folder explorer plus one tab per asset type. The **audio** tab has a search box, a type filter (All, Music, SFX, Ambient, UI), preview **Play/Stop**, and **Add to Selected Entity**. |
| **Console Window** | The engine log. Filter by **Info / Warning / Error / Success**, type in the filter box (not case sensitive), **Clear**, and **Auto-scroll**. |

The **Idesign Engine** menu has **Open** and **Save** (scene files, through a standard file dialog) plus developer tools: **Test Spawn Prefab**, **Build Navmesh** and **Agent Go**. The **Windows** menu shows the console and has **Reset Layout**.

When a file on disk changes, a **Hot Reload** dialog appears with *Hot Reload* and *Ignore*.

---

## 5. Controls

### Camera (editor)

| Input | Action |
|---|---|
| Hold **right mouse button** | Look around (the cursor is hidden while held) |
| `W` `A` `S` `D` | Fly forward / left / back / right |
| `E` / `Q` | Up / down |
| `Shift` | Fly faster (about 3x) |

### Editor and views

| Key | Action |
|---|---|
| `=` | Switch between the **editor** and **game-only** view |
| `TAB` | Move keyboard and mouse between the **editor UI** and the **game** |
| `F2` / `F3` | Main viewport shows the **scene camera** / the **game camera** |
| `ESC` | Pause / resume while in play mode |

### Rendering hotkeys

| Key | Action |
|---|---|
| Hold `N` / `M` | Cross-fade the skybox between the two sky sets |
| Hold `O` / `P` | Raise / lower HDR exposure |
| `Y` | Print the engine-state stack to the console |

> **Heads-up:** these three read the keyboard directly, so typing the letters N, M, O, P or Y in a text box also triggers them. This is a [known issue](../README.md#known-issues).

*(sample game)* `I` opens the backpack, `X` toggles day/night, `R`, `/`, `M` (map) and the numpad keys are gameplay hotkeys and are inactive in the clean engine.

---

## 6. Your first 10 minutes

1. **Create something.** In the **Entity** panel open *Create New Entity*, set **Shape Type** to *Box*, and click **Create Shape Entity**. It appears in the Hierarchy.
2. **Select it.** Click it in the **Hierarchy** (or left-click it in the viewport). The **Entity Properties** panel fills in.
3. **Move it.** In **Gizmos** tick *Enabled* and pick **Translate**. Drag the handles in the viewport. Try **Rotate** and **Scale**, and flip between **Local** and **World**.
4. **Fly around.** Hold the right mouse button and use `W A S D` / `Q` `E` to look at it from different sides.
5. **Label it.** In **Entity Properties**, open **Name** and rename it, then open **Tags** and use **Add Tag**.
6. **Make a family.** Create a second entity and **drag it onto the first one** in the Hierarchy to make it a child. Move the parent and watch the child follow.
7. **Add a sound.** Open the **Project** panel's audio tab, search for a sound, press **Play** to preview, then select your entity and click **Add to Selected Entity**.
8. **Make a prefab.** Right-click your entity in the Hierarchy and choose **Create Prefab from Entity**. Then drag the prefab from the **Project** panel's prefab tab onto the **Secondary Viewport** to spawn another copy. (Prefab drops are currently only accepted by the Secondary Viewport.)
9. **Duplicate.** Right-click an entity and choose **Duplicate Entity**.
10. **Save and reload.** Use **Idesign Engine > Save** to write the scene to a file, make a change, then **Idesign Engine > Open** to load it back.
11. **Try Play.** In **Game Controls** press **Play**, then **Pause** and **Stop**. Press **Debug** to see collider outlines.
12. **Check the log.** Watch the **Console Window** while you work, and open `Logs/engine.log` afterwards.

### Where things live

| You want to... | Look here |
|---|---|
| Change the start-up scene | `Scenes/EmptyScene.json` (loaded by `main.cpp`) |
| Write gameplay scripts | `Assets/Scripts/*.lua` (see [Lua scripting](../README.md#lua-scripting)) |
| Add textures, models, audio | `Assets/Textures`, `Assets/Objects`, `Assets/Audio`, described by `Assets/JSON/*.json` |
| Add shaders | `Assets/shaders` |
| Add a component | Declare its properties in a `*Properties.h` file, register it in `ComponentList.h`, and it appears in the inspector automatically |
| Switch on the sample game | `IDESIGN_ENABLE_GAMEPLAY=1` (see [build switches](../README.md#build-switches)) |

---

## 7. If something goes wrong

| Problem | Fix |
|---|---|
| The editor ignores the mouse and keyboard | Press `TAB` (input is on the game). |
| Panels are missing or stacked oddly | **Windows > Reset Layout**. |
| The engine can't find assets | Run from the project folder `Idesign Engine/Idesign Engine/`. |
| "Could not create an OpenGL 4.3 window" | Update your graphics driver. |
| Missing DLL on start | Copy `dll/*.dll` next to the executable. |
| Anything else | Send `Logs/engine.log` and any `error_log/crash_*.txt`. |
