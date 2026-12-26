// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "New_Source_FPS.h"
#include "PS_AudioComponent.h"
#include "UI/UI_ESC_Menu.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Settings/PortalSolverSettings.h"

void ANew_Source_FPS::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// DEFAULT //
	PlayerInputComponent->BindAxis("Axis_Look_UD", this, &ANew_Source_FPS::Look_UD);
	PlayerInputComponent->BindAxis("Axis_Look_LR", this, &ANew_Source_FPS::Look_LR);
	PlayerInputComponent->BindAxis("Axis_Distance", this, &ANew_Source_FPS::Distance);
	
	// AXIS //
	PlayerInputComponent->BindAxis("Axis_Move_FB", this, &ANew_Source_FPS::Move_FB);
	PlayerInputComponent->BindAxis("Axis_Move_LR", this, &ANew_Source_FPS::Move_LR);
	
	// ACTIONS //
	PlayerInputComponent->BindAction("Action_AS_Throw", IE_Pressed, this, &ANew_Source_FPS::OnThrow);
	
	PlayerInputComponent->BindAction("Action_Jump", IE_Pressed, this, &ANew_Source_FPS::OnJump);
	PlayerInputComponent->BindAction("Action_Jump", IE_Repeat, this, &ANew_Source_FPS::OnJump);

	PlayerInputComponent->BindAction("Action_Crouch", IE_Pressed, this, &ANew_Source_FPS::OnCrouch);
	PlayerInputComponent->BindAction("Action_Crouch", IE_Released, this, &ANew_Source_FPS::OnUncrouch);
	
	PlayerInputComponent->BindAction("Action_AS_Use", IE_Pressed, this, &ANew_Source_FPS::OnUse);
	PlayerInputComponent->BindAction("Action_Flashlight", IE_Pressed, this, &ANew_Source_FPS::OnFlashlight);
	PlayerInputComponent->BindAction("Action_CallbackPing", IE_Pressed, this, &ANew_Source_FPS::OnCallbackPing);
	
	PlayerInputComponent->BindAction("Action_AS_Rotate", IE_Pressed, this, &ANew_Source_FPS::OnActivateASRotation);
	PlayerInputComponent->BindAction("Action_AS_Rotate", IE_Released, this, &ANew_Source_FPS::OnDeactivateASRotation);
	
	PlayerInputComponent->BindAction("Action_Shift", IE_Pressed,  this, &ANew_Source_FPS::OnShiftPressed);
	PlayerInputComponent->BindAction("Action_Shift", IE_Released, this, &ANew_Source_FPS::OnShiftReleased);
	
	PlayerInputComponent->BindAction("Action_Alt", IE_Pressed,  this, &ANew_Source_FPS::OnAltPressed);
	PlayerInputComponent->BindAction("Action_Alt", IE_Released, this, &ANew_Source_FPS::OnAltReleased);
	
	PlayerInputComponent->BindAction("Action_ESC", IE_Pressed, this, &ANew_Source_FPS::OnESC).bExecuteWhenPaused = true;
	PlayerInputComponent->BindAction("Action_Customization_Hold", IE_Pressed,  this, &ANew_Source_FPS::OnMousePressed).bExecuteWhenPaused = true;
	PlayerInputComponent->BindAction("Action_Customization_Hold", IE_Released, this, &ANew_Source_FPS::OnMouseReleased).bExecuteWhenPaused = true;
}

void ANew_Source_FPS::EnableMovement(bool enable)
{
	BlockedMovement = !enable;
	PC->SetIgnoreMoveInput(!enable);
	
	if (enable)
	{
		GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	}
	else
	{
		GetCharacterMovement()->StopMovementImmediately();
		CloseESCMenu();
	}
	
	PS_AC_Ambient->SetPaused(!enable);
}

// KEY FUNCS //
void ANew_Source_FPS::Move_FB(float Value)
{
	if (Value == 0.0f) return;
	FVector ForwardDirection = CameraComponent->GetForwardVector();
	ForwardDirection.Z = 0;
	ForwardDirection.Normalize();
	AddMovementInput(ForwardDirection, Value);
}
void ANew_Source_FPS::Move_LR(float Value)
{
	if (Value == 0.0f) return;
	FVector RightDirection = CameraComponent->GetRightVector();
	RightDirection.Z = 0;
	RightDirection.Normalize();
	AddMovementInput(RightDirection, Value);
}

void ANew_Source_FPS::Look_UD(float Value)
{
	if(SolverGunLogic->GetRotatingEnabled()) SolverGunLogic->SolverGun_MouseMove(FVector2D(0, PortalSolverSettings->Controls_Mouse_AbsoluteSolver_Inverse_Y ? -Value : Value));
	else AddControllerPitchInput(Value * PortalSolverSettings->Controls_Mouse_Sensitivity);
}

void ANew_Source_FPS::Look_LR(float Value)
{
	if(SolverGunLogic->GetRotatingEnabled()) SolverGunLogic->SolverGun_MouseMove(FVector2D(PortalSolverSettings->Controls_Mouse_AbsoluteSolver_Inverse_X ? -Value : Value, 0));
	else AddControllerYawInput(Value * PortalSolverSettings->Controls_Mouse_Sensitivity);
}

void ANew_Source_FPS::Distance(float Value)
{
	SolverGunLogic->SolverGun_MouseWheel(Value * PortalSolverSettings->Controls_Mouse_AbsoluteSolver_Speed);
}

void ANew_Source_FPS::OnESC()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, L"OnESC");
	if(BlockedMovement) return;
	IsESCOpen ? CloseESCMenu() : OpenESCMenu();
	UserInterfaceSubsystem->OnESCPressed.Broadcast();
}

void ANew_Source_FPS::OpenESCMenu()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, L"OpenESCMenu");
	if (IsESCOpen) return;
	IsESCOpen = true;
	UserInterfaceSubsystem->UI_InGame->SetEscModeVisible(true);
	UserInterfaceSubsystem->ShowStartMenu(EUIType::UIT_ESC_Menu);
	/*UI_ESC_Menu->SetVisibility(ESlateVisibility::Visible);
	UI_ESC_Menu->SetKeyboardFocus();
	UI_ESC_Menu->SetUserFocus(PC);*/
	
	//PC->SetInputMode(FInputModeGameAndUI());
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	PC->SetInputMode(InputMode);
	PC->SetShowMouseCursor(true);
	PC->SetPause(true);
	SetCursorVisible(false);
}

void ANew_Source_FPS::CloseESCMenu()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, L"CloseESCMenu");
	if (!IsESCOpen || !UserInterfaceSubsystem->IsRootWidget()) return;
	IsESCOpen = false;
	if (!PC) return;
	UserInterfaceSubsystem->UI_InGame->SetEscModeVisible(false);
	UserInterfaceSubsystem->HideStartMenu();

	PC->SetInputMode(FInputModeGameOnly());
	PC->SetShowMouseCursor(false);
	PC->SetPause(false);
	SetCursorVisible(true);
}

#define NEW_SOURCE_FPS_FLASHLIGHT_MAX_DISTANCE 2000
#define NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON -10
#define NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF -90
#define NEW_SOURCE_FPS_FLASHLIGHT_ARM_ALPHA 120
#define NEW_SOURCE_FPS_FLASHLIGHT_ROTATING_ALPHA .05f
#define NEW_SOURCE_FPS_FLASHLIGHT_ROTATING_SPEED 0.4f
void ANew_Source_FPS::FlashlightTick(float DeltaTime)
{
	if(!FlashlightEnabled) return;
	//if(!FlashlightState && FlashlightArmAngle <= NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF) return;
	if (!FlashlightState && FMath::IsNearlyEqual(FlashlightArmAngle, NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF, 1.0f)) return;
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::SanitizeFloat(FlashlightArmAngle));

	// SOLVER ROTATING //
	FVector begin = CameraComponent->GetComponentLocation();
	FVector end = begin + CameraComponent->GetForwardVector() * NEW_SOURCE_FPS_FLASHLIGHT_MAX_DISTANCE;
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(this);
	
	if (GetWorld()->LineTraceSingleByChannel(hit, begin, end, ECC_Pawn, params)) end = hit.ImpactPoint;
	FRotator LookAtRotation = (end - SM_Flashlight->GetComponentLocation()).Rotation();
	FRotator LerpedRotation = FMath::Lerp(SM_Flashlight->GetComponentRotation(), LookAtRotation, NEW_SOURCE_FPS_FLASHLIGHT_ROTATING_ALPHA);
	LerpedRotation.Roll += (LookAtRotation.Pitch - LerpedRotation.Pitch) * NEW_SOURCE_FPS_FLASHLIGHT_ROTATING_SPEED;
	SM_Flashlight->SetWorldRotation(LerpedRotation);

	// ARM ROTATING //
	//if (FlashlightState && FlashlightArmAngle >= NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON) return;
	if (FlashlightState && FMath::IsNearlyEqual(FlashlightArmAngle, NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON, 1.0f)) return;

	//FlashlightArmAngle = FMath::Lerp(FlashlightArmAngle, FlashlightState ? NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON : NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF, NEW_SOURCE_FPS_FLASHLIGHT_ARM_ALPHA);
	//FlashlightArmAngle = FMath::FInterpTo(FlashlightArmAngle, FlashlightState ? NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON : NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF, DeltaTime, NEW_SOURCE_FPS_FLASHLIGHT_ARM_ALPHA);
	FlashlightArmAngle += (FlashlightState ? 1.f : -1.f) * NEW_SOURCE_FPS_FLASHLIGHT_ARM_ALPHA * DeltaTime;
	FlashlightArmAngle = FMath::Clamp(FlashlightArmAngle, NEW_SOURCE_FPS_FLASHLIGHT_ARM_OFF, NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON);
	FlashlightArm->SetRelativeRotation(FRotator(FlashlightArmAngle, -160, 0));
	LCB_Flashlight->SetVisibility(FMath::IsNearlyEqual(FlashlightArmAngle, NEW_SOURCE_FPS_FLASHLIGHT_ARM_ON, 1.0f), true);
}


void ANew_Source_FPS::OnAmbientPlayFinished()
{
	if (!PS_AC_Ambient || AmbientSounds.Num() == 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("No music tracks set!"));
		return;
	}

	if (!AmbientSounds.IsValidIndex(CurrentAmbientSoundsIndex) || !AmbientSounds[CurrentAmbientSoundsIndex])
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Invalid track index!"));
		return;
	}
	
	PS_AC_Ambient->PlaySound2D(AmbientSounds[CurrentAmbientSoundsIndex], false, false, EVirtualizationMode::PlayWhenSilent);
	
	if (GetWorld()) GetWorld()->GetTimerManager().SetTimer(TH_Ambient, this, &ANew_Source_FPS::OnAmbientPlayFinished, AmbientSounds[CurrentAmbientSoundsIndex]->Duration, false);
	
	CurrentAmbientSoundsIndex = (CurrentAmbientSoundsIndex + 1) % AmbientSounds.Num();
}