// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class ASingleplayerCharacter;

struct FFlashlightStatics
{
	
public:
	#define FLASHLIGHT_STATICS_MAX_DISTANCE 2000
	
	#define FLASHLIGHT_STATICS_ARM_ON    -10
	#define FLASHLIGHT_STATICS_ARM_OFF   -90
	#define FLASHLIGHT_STATICS_ARM_ALPHA 120
	
	#define FLASHLIGHT_STATICS_ROTATING_ALPHA .05f
	#define FLASHLIGHT_STATICS_ROTATING_SPEED 0.4f
	
	static void InitializeToWorld(ASingleplayerCharacter* InSingleplayerCharacter);
	static void Tick(float DeltaTime);
	
	static void SetEnabled(bool bInEnabled);
	static bool GetEnabled() { return bEnabled; }
	
	static void SetState(bool bInState);
	static bool GetState() { return bState; }
	
	static void SwitchState() { SetState(!bState); }

private:
	static inline bool bEnabled = false;
	static inline bool bState = false;
	static inline float ArmAngle = FLASHLIGHT_STATICS_ARM_OFF;
	
	static inline TWeakObjectPtr<ASingleplayerCharacter> SingleplayerCharacter = nullptr;
};
