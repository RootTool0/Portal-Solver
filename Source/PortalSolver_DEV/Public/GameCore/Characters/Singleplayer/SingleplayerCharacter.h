// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseCharacter.h"
#include "SingleplayerCharacter.generated.h"

class UMaterialBillboardComponent;
class UPhysicsHandleComponent;
class USpringArmComponent;
class USpotLightComponent;
class UPS_AudioComponent;
class USphereComponent;
class UCameraComponent;

UCLASS()
class PORTALSOLVER_DEV_API ASingleplayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	ASingleplayerCharacter();
	
	// GENERAL //
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General")
	UCameraComponent* CameraComponent;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General")
	USphereComponent* TriggerSphereComponent;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General")
	UPhysicsHandleComponent* PhysicsHandleComponent;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Solver Gun")
	USkeletalMeshComponent* SkM_SolverGun;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Solver Gun")
	UMaterialBillboardComponent* MBC_BlackHole;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Flashlight")
	USpringArmComponent* FlashlightSpringArmComponent;

	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Flashlight")
	UStaticMeshComponent* SM_Flashlight;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Flashlight")
	UStaticMeshComponent* SM_FlashlightSolverPlane;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Flashlight")
	USpotLightComponent* SLC_Flashlight;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_Foot;

	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_Motors;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_Floor_Material;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_SolverGun;

	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_SolverGunLoop;
	
	UPROPERTY(EditAnywhere, Category = "Singleplayer Character|General|Audio Components")
	UPS_AudioComponent* PS_AC_Fly;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (HideInDetailPanel))
	float SolverGunHandAngle = 0;
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;
	
	void SpawnPlayer();
	void KillPlayer(bool bRestartLevel = true);
	void SetMovementEnabled(bool bEnable);
	
#pragma region SingleplayerCharacterInput 
	void Move_FB(float Value);
	void Move_LR(float Value);
	void Distance(float Value);
	
	void Look_UD(float Value);
	void Look_LR(float Value);
	
	void OnThrow();
	void OnJump();
	void OnStopJump();
	
	void OnCrouch();
	void OnUncrouch();
	
	void OnUse();
	void OnFlashlight();
	void OnCallbackPing();
	void OnFreeze();
	void OnExperimental();
	
	void OnActivateRotate();
	void OnDeactivateRotate();

	void OnShiftPressed();
	void OnShiftReleased();
	
	void OnAltPressed();
	void OnAltReleased();
#pragma endregion
	
#pragma region SingleplayerCharacterConsole
	UFUNCTION(Exec, BlueprintCallable)
	void SetSolverGunEnabled(int Enabled);
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetFlashlightEnabled(int Enabled);
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetFlashlightState(int State);
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetCursorVisible(int Visible);
#pragma endregion
	
	bool bCheatsEnabled = false;
	bool bCheatsNoclip = false;
	bool bJumpEnabled = true;

private:
	bool bMovementBlocked = false;
	bool bPauseMenuOpened = false;
	bool bCrouch = false;
	
	bool bFootFlipLR; // Left / Right
	bool bWasInAir;
	float DistanceWalked;
	FVector LastFootLocation;
	
	float CrouchProgress = 0.f;
	float CrouchSpeed = 348;
	float CrouchCameraZ = 48;
	float CrouchCapsuleHalfHeight = 59;
	
	bool bLastModeIsFly = false;
	float MaxFlySoundCoeff = 0.f;
	
	void FootSoundTick();
	void CrouchTick();
	void FlyTick();
	
	void HitFloor(UPS_AudioComponent* PS_AudioComponent, FVector FootLocation, float AudioCoeff);
	void FalledOnFloor(FVector FootLocation);
	
	UPROPERTY()
	TArray<USoundWave*> SoundsMotorIdle;
	UPROPERTY()
	TArray<USoundWave*> SoundsFootL;
	UPROPERTY()
	TArray<USoundWave*> SoundsFootR;
	UPROPERTY()
	TArray<USoundWave*> SoundsFloorWhite;
	UPROPERTY()
	TArray<USoundWave*> SoundsFloorBlack;
	UPROPERTY()
	USoundWave* SoundFly;
	
	UPROPERTY()
	UMaterialInterface* WhiteMaterialParent;
	UPROPERTY()
	UMaterialInterface* BlackMaterialParent;
};
