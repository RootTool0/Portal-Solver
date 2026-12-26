// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#define GAMEJOLT_SUBSYSTEM_GAME_ID     "898591"
#define GAMEJOLT_SUBSYSTEM_PRIVATE_KEY "feb719ad83d89da7cd0d062c277b5b1f"

#define GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID_EDITOR "1034324"
#define GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID_ALPHA  "1033254"
#define GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID_BETA   "1097937"

#if !UE_BUILD_SHIPPING
#define GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID_EDITOR
#else
#define GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID_BETA
#endif

#define UMG_STYLE_COLOR_TEXT_HOVERED   FLinearColor(     1.f,      1.f,      1.f, 1)
// #define UMG_STYLE_COLOR_TEXT_UNHOVERED FLinearColor(.501961f, .501961f, .501961f, 1)
#define UMG_STYLE_COLOR_TEXT_UNHOVERED FLinearColor(.701961f, .701961f, .701961f, 1)

#define UMG_STYLE_COLOR_IMAGE_HOVERED   FLinearColor(     1.f,      1.f,      1.f, 1)
#define UMG_STYLE_COLOR_IMAGE_UNHOVERED FLinearColor(.701961f, .701961f, .701961f, 1)

#define UMG_STYLE_COLOR_BUTTON_HOVERED   FLinearColor(     1.f,      1.f,      1.f, 1)
#define UMG_STYLE_COLOR_BUTTON_UNHOVERED FLinearColor(.701961f, .701961f, .701961f, 1)

#define PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR   FLinearColor(1.f     , .795344f, .350314f, 1)
#define PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR FLinearColor(.350314f, 1.f     , 1.f     , 1)
