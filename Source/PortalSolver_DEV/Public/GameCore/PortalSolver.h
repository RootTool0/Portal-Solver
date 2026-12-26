// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverEnums.h"
#include "Statics/UserInterfaceStatics.h"
#include "PortalSolver.generated.h"

class ABaseCharacter;
class UNiagaraSystem;

// Something Like UEngine :P
UCLASS()
class PORTALSOLVER_DEV_API UPortalSolver : public UObject
{
	GENERATED_BODY()
	
public:
#pragma region Basic
	static inline TWeakObjectPtr<APlayerController> PlayerController;
	static inline TWeakObjectPtr<ABaseCharacter> BaseCharacter;
#pragma endregion
	
#pragma region Level
	static inline ELevelName LevelName = ELevelName::MainMenu;
	static inline ELevelType LevelType = ELevelType::MainMenu;
#pragma endregion
	
#pragma region User Interface Statics
	UPROPERTY()
	TSubclassOf<UUI_Base> LoadedUserMenuClasses[static_cast<uint8>(EUserMenu::Count)];
	UPROPERTY()
	TSubclassOf<UUserWidget> LoadedUserWidgetClasses[static_cast<uint8>(EUserWidget::Count)];
#pragma endregion
	
#pragma region Solver Gun
	UPROPERTY()
	USoundWave* SolverGunSoundFailure = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundLoop = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundPickUp = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundPowerUp = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundRelease = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundThrow = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundCallbackPing = nullptr;
	UPROPERTY()
	USoundWave* SolverGunSoundSnap = nullptr;
	
	UPROPERTY()
	UAnimSequence* SolverGunAnimFailure = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimPowerUp = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimSnap = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimHold = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimThrow = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimNope = nullptr;
	UPROPERTY()
	UAnimSequence* SolverGunAnimRotate = nullptr;
	
	UPROPERTY()
	UMaterial* SolverGunMaterialTranslate = nullptr;
	UPROPERTY()
	UMaterial* SolverGunMaterialRotate = nullptr;
#pragma endregion
	
#pragma region Cube Physics
	UPROPERTY()
	USoundAttenuation* CubePhysicsSoundAttenuation;
	UPROPERTY()
	TArray<USoundWave*> CubePhysicsSoundsHitSoft;
	UPROPERTY()
	TArray<USoundWave*> CubePhysicsSoundsHitHard;
	UPROPERTY()
	USoundWave* CubePhysicsDestroySound;
	UPROPERTY()
	UMaterial* CubePhysicsDestroyMaterial;
	UPROPERTY()
	UNiagaraSystem* CubePhysicsDestroyNiagara;
#pragma endregion
	
#pragma region Button
	UPROPERTY()
	USoundWave* ButtonBackClickSound;
	UPROPERTY()
	USoundWave* ButtonClickSound;
	UPROPERTY()
	USoundWave* ButtonHoverSound;
	UPROPERTY()
	UTexture2D* ButtonCursorTexture;
#pragma endregion
};

// Something Like GEngine :P
PORTALSOLVER_DEV_API extern UPortalSolver* GPortalSolver;
