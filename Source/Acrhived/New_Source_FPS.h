// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Gameframework/Character.h"
#include "UI/UI_InGame.h"
#include "Camera/CameraComponent.h"
//#include "Character/Singleplayer/SolverGunLogic.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Logics/SolverGunLogic.h"
#include "Subsystems/UserInterfaceSubsystem.h"
#include "New_Source_FPS.generated.h"

class UMaterialBillboardComponent;
class UPortalSolverSettings;
class UInputMappingContext;
class USolverGunSpringArmLogic;
class AWorldSettingsActor;
class USpotLightComponent;
class USpringArmComponent;
class ULightComponentBase;
class UUI_LoadingScreen;
class APS_WorldSettings;
class USphereComponent;
class UCameraComponent;
class UInputComponent;
class UBoxComponent;
class UInputAction;
class UUI_ESC_Menu;
class UStaticMesh;
class UUI_Fade;

struct FInputActionValue;

UCLASS()
class PORTALSOLVER_DEV_API ANew_Source_FPS : public ACharacter
{
	GENERATED_BODY()
public:
	ANew_Source_FPS();

	// GENERAL //
	UPROPERTY(EditAnywhere, Category = "FPS|General")
	UCameraComponent* CameraComponent;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General")
	USphereComponent* TriggerSphereComponent;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General")
	UPhysicsHandleComponent* PhysicsHandle;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Solver Gun")
	USolverGunSpringArmLogic* SolverGunArm1;

	UPROPERTY(EditAnywhere, Category = "FPS|General|Solver Gun")
	USkeletalMeshComponent* SkM_SolverGun;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Solver Gun")
	UMaterialBillboardComponent* MBC_BlackHole;

	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Flashlight")
	USpringArmComponent* FlashlightArm;

	UPROPERTY(EditAnywhere, Category = "FPS|General|Flashlight")
	UStaticMeshComponent* SM_Flashlight;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Flashlight")
	UStaticMeshComponent* SM_FlashlightSolverPlane;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Flashlight")
	USpotLightComponent* LCB_Flashlight;

	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_Foot;

	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_Motors;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_Floor_Material;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_Ambient;
	
	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_SolverGun;

	UPROPERTY(EditAnywhere, Category = "FPS|General|Audio Components")
	UPS_AudioComponent* PS_AC_SolverGunLoop;

	// SOUNDS //
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> SoundMotorIdle; // coop_bot_egg_motor_idle
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> SoundFootL; // coop_bot_egg_fs_robotics_l
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> SoundFootR; // coop_bot_egg_fs_robotics_r
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> SoundFloorWhite; // fs_fm_white_tile
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> SoundFloorBlack; // fs_fm_black_tile
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	TArray<USoundWave*> AmbientSounds;
	
	// MATERIALS //
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	UMaterialInterface* WhiteMaterialParent;
	
	UPROPERTY(EditAnywhere, Category = "FPS|Sounds")
	UMaterialInterface* BlackMaterialParent;

#pragma region KEY FUNCS 
	void Move_FB(float Value);
	void Move_LR(float Value);
	
	void Look_UD(float Value);
	void Look_LR(float Value);
	
	void Distance(float Value);
	
	void OnThrow() { SolverGunLogic->SolverGun_ThrowObject(CameraComponent->GetForwardVector()); }
	void OnJump() { if(!BlockedMovement) bPressedJump = true; }
	
	void OnCrouch() { bIsCrouch = true;  }
	void OnUncrouch() { bIsCrouch = false; }
	
	void OnUse() { SolverGunLogic->SolverGun_Use(); }
	void OnFlashlight() { if(FlashlightEnabled) FlashlightState = !FlashlightState; }
	void OnCallbackPing() { SolverGunLogic->SolverGun_CallbackPing(); }
	
	void OnActivateASRotation() { SolverGunLogic->SolverGun_MouseRotate(true); }
	void OnDeactivateASRotation() { SolverGunLogic->SolverGun_MouseRotate(false); }

	void OnShiftPressed()  { SolverGunLogic->SolverGun_Shift(true); }
	void OnShiftReleased() { SolverGunLogic->SolverGun_Shift(false); }
	
	void OnAltPressed()  { SolverGunLogic->SolverGun_Alt(true); }
	void OnAltReleased() { SolverGunLogic->SolverGun_Alt(false); }
	
	void OnESC();
	void OnMousePressed()  { /*PS_GI->IsMouseHold = true; PS_GI->IsMouseStartHold = UWidgetLayoutLibrary::GetMousePositionOnViewport(this);*/ }
	void OnMouseReleased() { /*PS_GI->IsMouseHold = false;*/ }
#pragma endregion
	
	UFUNCTION()
	void CloseESCMenu();
	void OpenESCMenu();
	
	void KillPlayer();
	void UpdateStatesByWorld(AWorldSettingsActor* WorldSettingsActor);
	void EnableMovement(bool enable);
	
	UFUNCTION(Exec)
	void cl_showpos() { bShowpos = !bShowpos; }
	
	UFUNCTION(Exec)
	void cl_fov(float FOV) { CameraComponent->SetFieldOfView(FOV); }
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetSolverGunVisible(int Visible) { SetSolverGunVisible(Visible != 0); }
	void SetSolverGunVisible(bool Visible) { if(SkM_SolverGun) SkM_SolverGun->SetHiddenInGame(!Visible, true); }
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetSolverGunEnabled(int Enable) { SetSolverGunEnabled(Enable != 0); }
	void SetSolverGunEnabled(bool Enable) { SolverGunLogic->bIsSolverGun = Enable; /*SolverGunArm1->SetComponentTickEnabled(Enable);*/ SetSolverGunVisible(Enable); if(Enable) SolverGunLogic->SolverGun_StartUp(); }
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetCursorVisible(int Visible) { SetCursorVisible(Visible != 0); }
	void SetCursorVisible(bool Visible) { UserInterfaceSubsystem->UI_InGame->SetCursorVisible(Visible); }

	UFUNCTION(Exec, BlueprintCallable)
	void SetFlashlightEnabled(int Enable) { SetFlashlightEnabled(Enable != 0); }
	void SetFlashlightEnabled(bool Enable) { FlashlightEnabled = Enable; SM_Flashlight->SetHiddenInGame(!Enable, true); }
	
	UFUNCTION(Exec, BlueprintCallable)
	void SetFlashlightState(int Visible) { SetFlashlightState(Visible != 0); }
	void SetFlashlightState(bool Visible) { FlashlightState = Visible; }
	bool GetFlashlightState() const { return FlashlightState; };
	
	//UFUNCTION(Exec, BlueprintCallable)
	//void map(FName LevelName) const { UGameplayStatics::OpenLevel(this, LevelName); }
	
	UPROPERTY()
	UPS_GI* PS_GI;
	
	UPROPERTY(EditAnywhere, Category = "FPS|Crouch")
	float NEW_SOURCE_FPS_CROUCH_UP_ALPHA = .1f;

	UPROPERTY(EditAnywhere, Category = "FPS|Crouch")
	float NEW_SOURCE_FPS_CROUCH_DOWN_ALPHA = .05f;
	
	void OnAmbientPlayFinished();

	USolverGunLogic* GetSolverGunLogic() { return SolverGunLogic; }
	
	UPROPERTY()
	USolverGunLogic* SolverGunLogic;
	
	UPROPERTY()
	UUserInterfaceSubsystem* UserInterfaceSubsystem;
	
private:
	float CrouchProgress = 0.f;
	bool bIsCrouch = false;
	float CrouchSpeed = 348;
	float CrouchCameraZ = 48;
	float CrouchCapsuleHalfHeight = 59;
	
	bool FlashlightEnabled = false;
	bool FlashlightState = true;
	float FlashlightArmAngle = -90;

	FTimerHandle TH_Ambient;
	uint8_t CurrentAmbientSoundsIndex = 0;
	
	// SFX //
	float DistanceWalked = 0.f;
	bool FootFlipLR = false; // Left / Right
	FVector LastFootLocation;
	bool bWasInAir = false;
	
	bool bShowpos = false;
	bool IsESCOpen = false;
	bool BlockedMovement = false;
	
	void InitUI();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	virtual void Tick(float DeltaTime) override;
	
	void FootSoundTick();
	void FlashlightTick(float DeltaTime);
	void CrouchTick();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY()
	APlayerController* PC;
	
	UPROPERTY()
	UCapsuleComponent* FPS_CapsuleComponent;

	UPROPERTY()
	UCharacterMovementComponent* FPS_CharacterMovementComponent;
	
	UPROPERTY()
	UPortalSolverSettings* PortalSolverSettings;


};