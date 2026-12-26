// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverEnums.h"

struct FPortalSolverSettings
{
	
public:
	static inline FKey Controls_Movement_Forward = EKeys::W;
	static inline FKey Controls_Movement_Backward = EKeys::S;
	static inline FKey Controls_Movement_Left = EKeys::A;
	static inline FKey Controls_Movement_Right = EKeys::D;
	static inline FKey Controls_Movement_Jump = EKeys::SpaceBar;
	static inline FKey Controls_Movement_Crouch = EKeys::LeftControl;
	static inline FKey Controls_SolverGun_Use = EKeys::E;
	static inline FKey Controls_SolverGun_Rotate = EKeys::RightMouseButton;
	static inline FKey Controls_SolverGun_Throw = EKeys::LeftMouseButton;
	static inline FKey Controls_SolverGun_CallbackPing = EKeys::T;
	static inline FKey Controls_SolverGun_Special = EKeys::LeftShift;
	static inline FKey Controls_SolverGun_Freeze = EKeys::G;
	static inline FKey Controls_SolverGun_Experimental = EKeys::R;
	static inline FKey Controls_Another_Flashlight = EKeys::F;
	
	static inline float Controls_Mouse_Sensitivity = 1.f;
	static inline float Controls_Mouse_SolverGun_Speed = 13.5f;
	static inline bool  Controls_Mouse_SolverGun_Inverse_X = false;
	static inline bool  Controls_Mouse_SolverGun_Inverse_Y = false;
	
	static inline float Volume_Master = 0.71f;
	static inline float Volume_Music = 0.37f;
	static inline float Volume_SFX = 1.f;
	static inline float Volume_Dialogue = 1.f;
	static inline float Volume_UI = 1.f;
	
	static inline FString GameJolt_Username = "";
	static inline FString GameJolt_Token = "";
	
	static inline FLinearColor UI_Foreground_Color = FLinearColor(1.000000f, 1.000000f, 0.099899f);
	static inline FLinearColor UI_Background_Color = FLinearColor(0.017000f, 0.010132f, 0.002474f);
	
	static inline ELanguage Choiced_Language = ELanguage::None;
	static inline int32 Available_Chapters = 1;
	static inline bool StandardEditor_Autosave = false;
	static inline bool SolverGun_Experimental = false;
	
	static void Load();
	static void Save();
	
	static void ApplyControlsToUnreal();
	
	static void UpdateAvailableChapters(ELevelName InLevelName) { UpdateAvailableChapters(static_cast<int32>(InLevelName)); };
	static void UpdateAvailableChapters(int32 NewAvailableChapters) { if(NewAvailableChapters > Available_Chapters) Available_Chapters = NewAvailableChapters; Save(); }
};

// 28 лет стандартизации C++ ради того, чтобы я сам, будучи полным деменщиком, сидел и заполнял рефлексию через макросы
#define PORTAL_SOLVER_SETTINGS_REFLECTION_KEYS \
	X(Controls_Movement_Forward) \
	X(Controls_Movement_Backward) \
	X(Controls_Movement_Left) \
	X(Controls_Movement_Right) \
	X(Controls_Movement_Jump) \
	X(Controls_Movement_Crouch) \
	X(Controls_SolverGun_Use) \
	X(Controls_SolverGun_Rotate) \
	X(Controls_SolverGun_Throw) \
	X(Controls_SolverGun_CallbackPing) \
	X(Controls_SolverGun_Special) \
	X(Controls_SolverGun_Freeze) \
	X(Controls_SolverGun_Experimental) \
	X(Controls_Another_Flashlight)

#define PORTAL_SOLVER_SETTINGS_REFLECTION_OTHER \
	X(Controls_Mouse_Sensitivity) \
	X(Controls_Mouse_SolverGun_Speed) \
	X(Controls_Mouse_SolverGun_Inverse_X) \
	X(Controls_Mouse_SolverGun_Inverse_Y) \
	X(Volume_Master) \
	X(Volume_Music) \
	X(Volume_SFX) \
	X(Volume_Dialogue) \
	X(Volume_UI) \
	X(GameJolt_Username) \
	X(GameJolt_Token) \
	X(UI_Foreground_Color) \
	X(UI_Background_Color) \
	X(Choiced_Language) \
	X(Available_Chapters) \
	X(StandardEditor_Autosave) \
	X(SolverGun_Experimental)
