// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class ALaserPanelElement;
class IHighlightableObjectInterface;
class ICubeElementInterface;

class ASingleplayerCharacter;
class AAbsoluteSolverActor;

struct FSolverGunStatics
{
	
public:
	#define SOLVER_GUN_STATICS_OBJECT_THROW_FORCE  800
	#define SOLVER_GUN_STATICS_OBJECT_MAX_VELOCITY 1000

	#define SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER         150
	#define SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX 4000
	#define SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MIN 150

	#define SOLVER_GUN_STATICS_SPECIAL_SPEED_WHEEL    0.3f
	#define SOLVER_GUN_STATICS_SPECIAL_SPEED_ROTATION 0.3f

	#define SOLVER_GUN_STATICS_CALLBACK_PING_DURATION_SECONDS         12
	#define SOLVER_GUN_STATICS_CALLBACK_PING_RELOAD_TIMER_MIN_SECONDS 2
	#define SOLVER_GUN_STATICS_CALLBACK_PING_RELOAD_TIMER_MAX_SECONDS 4
	
	#define SOLVER_GUN_STATICS_HAND_ROTATE_MAX   40.f
	#define SOLVER_GUN_STATICS_HAND_ROTATE_SPEED 0.2f
	
	#define SOLVER_GUN_CALLBACK_PING_DURATION 2.f
	
	#define SOLVER_GUN_STATICS_PHYSICS_ALPHA .2f
	
	static void Initialize();
	static void InitializeToWorld(ASingleplayerCharacter* InSingleplayerCharacter);
	static void Tick(float DeltaTime);
	
	static void SetEnabled(bool bInEnabled);
	static bool GetEnabled() { return bEnabled; }
	static void SwitchEnabled() { SetEnabled(!bEnabled); }
	
	static void PowerOn();
	static void PowerOff();
	static void Use();
	static void Shift(bool bState);
	static void Alt(bool State) { bIsAlt = State; }
	static void Freeze();
	static void Experimental();
	static void Release(bool bThrow, bool bImmediately = false, UObject* InObject = nullptr);
	static void ReleaseIfFrozen() { if(Grabbing == ESolverGunGrabbing::Cube && bIsFreeze) Release(false, true); }
	static void CallbackPing();
	
	static void MouseRotate(bool bState);
	static void MouseWheel(float InputVal);
	static void MouseMove(FVector2D RotationInput);
	
	static bool GetRotatingEnabled() { return Grabbing != ESolverGunGrabbing::None && bIsRotating; }

private:
	enum class ESolverGunGrabbing : uint8 { None = 0, Cube = 1, LaserPanel = 2 };
	
	static inline bool bEnabled = false;
	static inline ESolverGunGrabbing Grabbing = ESolverGunGrabbing::None;
	static inline bool bIsRotating = false;
	static inline bool bIsShift = false;
	static inline bool bIsAlt = false;
	static inline bool bIsFreeze = false;
	static inline bool bAnimationAvailable = true;
	static inline bool bIsCallbackPingAvailable = true;
	
	static inline float CurrentRayDistance = 0.f;
	static inline float CurrentWheelSpeed = 1.f;
	static inline float CurrentRotationSpeed = 1.f;
	
	static inline float TargetHandAngle = 0.f;
	static inline float CurrentHandAngle = 0.f;
	
	static inline FVector2D MouseRotator = FVector2D::ZeroVector;
	static inline float CachedSingleplayerCharacterYaw = 0.f;
	
	static inline TScriptInterface<ICubeElementInterface> CubeElementInterface = nullptr;
	static inline TScriptInterface<IHighlightableObjectInterface> HighlightableObjectInterface = nullptr;
	static inline TWeakObjectPtr<ALaserPanelElement> LaserPanelElement = nullptr;
	
	static inline TWeakObjectPtr<ASingleplayerCharacter> SingleplayerCharacter = nullptr;
	static inline TWeakObjectPtr<AAbsoluteSolverActor> AbsoluteSolverActor = nullptr;
	
	static void SolverTick();
	static void CursorTick();
	
	static void UpdateAbsoluteSolverState();
	
	static void PlayAnimation(UAnimSequence* Animation, bool bLoop = false, bool bIsWakeUp = false, bool bBreakIfAnyAnimationPlaying = false, bool bReverse = false);
	static void StopAnimation();
};
