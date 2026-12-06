#pragma once
///\file EngineConfig.h
///\brief Build-time switches for the engine.
///
/// IDESIGN_ENABLE_GAMEPLAY
///   0 (default) : CLEAN ENGINE. Starts in the editor with an empty scene. The sample game's systems
///                 (GameSystem, PlayerInteractSystem, SceneInterface), inventory/hotbar drawing, cheat keys
///                 and gameplay hotkeys are not active.
///   1           : the "Runes and Remedies" sample game, exactly as before (intro, game scene, all gameplay).
///
/// To switch without editing source: Project Properties > C/C++ > Preprocessor > Preprocessor Definitions,
/// add  IDESIGN_ENABLE_GAMEPLAY=1  (all gameplay source files stay compiled either way).
#ifndef IDESIGN_ENABLE_GAMEPLAY
#define IDESIGN_ENABLE_GAMEPLAY 0
#endif

/// IDESIGN_PROCEDURAL_ENVIRONMENT
///   The sample game's generated world in Graphics: the flat terrain "field", ~3000 pine trees, ~1000 pebbles and the
///   grass texture (plus the ground-clamped camera). 0 = empty space (just the skybox). Defaults to following
///   IDESIGN_ENABLE_GAMEPLAY, so the clean engine is empty and the sample game keeps its world.
#ifndef IDESIGN_PROCEDURAL_ENVIRONMENT
#define IDESIGN_PROCEDURAL_ENVIRONMENT IDESIGN_ENABLE_GAMEPLAY
#endif

/// Engine version. Shown in the window title, the log header and crash reports. Bump it for every release.
#define IDESIGN_ENGINE_VERSION "0.1.0"
