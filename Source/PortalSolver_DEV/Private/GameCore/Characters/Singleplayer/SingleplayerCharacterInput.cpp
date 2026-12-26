// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"

#include "Statics/FlashlightStatics.h"
#include "Statics/SolverGunStatics.h"
#include "Settings/PortalSolverSettings.h"
#include "Camera/CameraComponent.h"

void ASingleplayerCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// DEFAULT //
	PlayerInputComponent->BindAxis("Axis_Look_UD", this,  &ASingleplayerCharacter::Look_UD);
	PlayerInputComponent->BindAxis("Axis_Look_LR", this,  &ASingleplayerCharacter::Look_LR);
	PlayerInputComponent->BindAxis("Axis_Distance", this, &ASingleplayerCharacter::Distance);
	
	// AXIS //
	PlayerInputComponent->BindAxis("Axis_Move_FB", this, &ASingleplayerCharacter::Move_FB);
	PlayerInputComponent->BindAxis("Axis_Move_LR", this, &ASingleplayerCharacter::Move_LR);
	
	// ACTIONS //
	PlayerInputComponent->BindAction("Action_Throw", IE_Pressed, this, &ASingleplayerCharacter::OnThrow);
	
	PlayerInputComponent->BindAction("Action_Jump", IE_Pressed, this, &ASingleplayerCharacter::OnJump);
	PlayerInputComponent->BindAction("Action_Jump", IE_Repeat,  this, &ASingleplayerCharacter::OnJump);
	PlayerInputComponent->BindAction("Action_Jump", IE_Released,  this, &ASingleplayerCharacter::OnStopJump);

	PlayerInputComponent->BindAction("Action_Crouch", IE_Pressed,  this, &ASingleplayerCharacter::OnCrouch);
	PlayerInputComponent->BindAction("Action_Crouch", IE_Released, this, &ASingleplayerCharacter::OnUncrouch);
	
	PlayerInputComponent->BindAction("Action_Use",          IE_Pressed, this, &ASingleplayerCharacter::OnUse);
	PlayerInputComponent->BindAction("Action_Flashlight",   IE_Pressed, this, &ASingleplayerCharacter::OnFlashlight);
	PlayerInputComponent->BindAction("Action_CallbackPing", IE_Pressed, this, &ASingleplayerCharacter::OnCallbackPing);
	PlayerInputComponent->BindAction("Action_Freeze",       IE_Pressed, this, &ASingleplayerCharacter::OnFreeze);
	PlayerInputComponent->BindAction("Action_Experimental", IE_Pressed, this, &ASingleplayerCharacter::OnExperimental);
	
	PlayerInputComponent->BindAction("Action_Rotate", IE_Pressed, this,  &ASingleplayerCharacter::OnActivateRotate);
	PlayerInputComponent->BindAction("Action_Rotate", IE_Released, this, &ASingleplayerCharacter::OnDeactivateRotate);
	
	PlayerInputComponent->BindAction("Action_Shift", IE_Pressed,  this, &ASingleplayerCharacter::OnShiftPressed);
	PlayerInputComponent->BindAction("Action_Shift", IE_Released, this, &ASingleplayerCharacter::OnShiftReleased);
	
	PlayerInputComponent->BindAction("Action_Alt", IE_Pressed,  this, &ASingleplayerCharacter::OnAltPressed);
	PlayerInputComponent->BindAction("Action_Alt", IE_Released, this, &ASingleplayerCharacter::OnAltReleased);
}

/*
void ASingleplayerCharacter::Move_FB(float Value)
{
	if (Value == 0.0f) return;
	FVector ForwardDirection = CameraComponent->GetForwardVector();
	
#if !UE_BUILD_SHIPPING
	if(!bNoclip)
#endif
	ForwardDirection.Z = 0;
	
	ForwardDirection.Normalize();
	AddMovementInput(ForwardDirection, Value);
}
void ASingleplayerCharacter::Move_LR(float Value)
{
	if (Value == 0.0f) return;
	FVector RightDirection = CameraComponent->GetRightVector();

#if !UE_BUILD_SHIPPING
	if(!bNoclip)
#endif
	RightDirection.Z = 0;
	
	RightDirection.Normalize();
	AddMovementInput(RightDirection, Value);
}
*/

void ASingleplayerCharacter::Move_FB(float Value)
{
	if(Value == 0.0f) return;
	
	if(bCheatsNoclip)
	{
		AddMovementInput(CameraComponent->GetForwardVector(), Value);
		return;
	}
	
	AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X), Value);
}

void ASingleplayerCharacter::Move_LR(float Value)
{
	if(Value == 0.0f) return;
	
	if(bCheatsNoclip)
	{
		AddMovementInput(CameraComponent->GetRightVector(), Value);
		return;
	}
	
	AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::Y), Value);
}

void ASingleplayerCharacter::Distance(float Value)
{
	FSolverGunStatics::MouseWheel(Value * FPortalSolverSettings::Controls_Mouse_SolverGun_Speed);
}

void ASingleplayerCharacter::Look_UD(float Value)
{
	if(FSolverGunStatics::GetRotatingEnabled()) FSolverGunStatics::MouseMove(FVector2D(0, FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_Y ? -Value : Value));
	else AddControllerPitchInput(Value * FPortalSolverSettings::Controls_Mouse_Sensitivity);
}

void ASingleplayerCharacter::Look_LR(float Value)
{
	if(FSolverGunStatics::GetRotatingEnabled()) FSolverGunStatics::MouseMove(FVector2D(FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_X ? -Value : Value, 0));
	else AddControllerYawInput(Value * FPortalSolverSettings::Controls_Mouse_Sensitivity);
}

void ASingleplayerCharacter::OnThrow() { FSolverGunStatics::Release(true); }
void ASingleplayerCharacter::OnJump() { if(!bMovementBlocked && bJumpEnabled) bPressedJump = true; }
void ASingleplayerCharacter::OnStopJump()  { if(!bMovementBlocked && bJumpEnabled) { bPressedJump = false; StopJumping(); } }

void ASingleplayerCharacter::OnCrouch()   { bCrouch = true;  }
void ASingleplayerCharacter::OnUncrouch() { bCrouch = false; }

void ASingleplayerCharacter::OnUse()          { FSolverGunStatics::Use(); }
void ASingleplayerCharacter::OnFlashlight()   { FFlashlightStatics::SwitchState(); }
void ASingleplayerCharacter::OnCallbackPing() { FSolverGunStatics::CallbackPing(); }
void ASingleplayerCharacter::OnFreeze()       { FSolverGunStatics::Freeze(); }
void ASingleplayerCharacter::OnExperimental() { FSolverGunStatics::Experimental(); }

void ASingleplayerCharacter::OnActivateRotate()   { FSolverGunStatics::MouseRotate(true); }
void ASingleplayerCharacter::OnDeactivateRotate() { FSolverGunStatics::MouseRotate(false); }

void ASingleplayerCharacter::OnShiftPressed()  { FSolverGunStatics::Shift(true); }
void ASingleplayerCharacter::OnShiftReleased() { FSolverGunStatics::Shift(false); }

void ASingleplayerCharacter::OnAltPressed()  { FSolverGunStatics::Alt(true); }
void ASingleplayerCharacter::OnAltReleased() { FSolverGunStatics::Alt(false); }
