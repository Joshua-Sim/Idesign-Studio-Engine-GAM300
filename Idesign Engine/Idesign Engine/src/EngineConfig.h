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
