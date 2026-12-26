// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AntiCheatSubsystem.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API UAntiCheatSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	//void InstallHook();
	virtual void Deinitialize() override;

	/*
	static bool HookExec(UConsole* Self, const TCHAR* Cmd, FOutputDevice& Ar);
	static inline bool(*OriginalExec)(UConsole*, const TCHAR*, FOutputDevice*) = nullptr;

	static inline void* TargetAddress = nullptr;
	static inline uint8 OriginalBytes[14] = { 0 };*/
};
