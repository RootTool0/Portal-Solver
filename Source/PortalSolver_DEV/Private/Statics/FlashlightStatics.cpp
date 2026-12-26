// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/FlashlightStatics.h"

#include "Camera/CameraComponent.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/SpringArmComponent.h"

void FFlashlightStatics::InitializeToWorld(ASingleplayerCharacter* InSingleplayerCharacter)
{
	SingleplayerCharacter = InSingleplayerCharacter;
	
	bEnabled = false;
	bState = false;
	ArmAngle = FLASHLIGHT_STATICS_ARM_OFF;
	
	InSingleplayerCharacter->FlashlightSpringArmComponent->SetRelativeRotation(FRotator(ArmAngle, -160, 0));
	InSingleplayerCharacter->SM_Flashlight->SetVisibility(bEnabled && bState, true);
}

void FFlashlightStatics::Tick(float DeltaTime)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::SanitizeFloat(ArmAngle));
	if(!bEnabled) return;
	if(!bState && FMath::IsNearlyEqual(ArmAngle, FLASHLIGHT_STATICS_ARM_OFF, 1.0f)) return;

	// SOLVER ROTATING //
	FVector Begin =         SingleplayerCharacter->CameraComponent->GetComponentLocation();
	FVector End   = Begin + SingleplayerCharacter->CameraComponent->GetForwardVector() * FLASHLIGHT_STATICS_MAX_DISTANCE;
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(SingleplayerCharacter.Get());
	if(SingleplayerCharacter->GetWorld()->LineTraceSingleByChannel(Hit, Begin, End, ECC_Pawn, Params)) End = Hit.ImpactPoint;
	
	FRotator LookAtRotation = (End - SingleplayerCharacter->SM_Flashlight->GetComponentLocation()).Rotation();
	FRotator LerpedRotation = FMath::Lerp(SingleplayerCharacter->SM_Flashlight->GetComponentRotation(), LookAtRotation, FLASHLIGHT_STATICS_ROTATING_ALPHA);
	LerpedRotation.Roll += (LookAtRotation.Pitch - LerpedRotation.Pitch) * FLASHLIGHT_STATICS_ROTATING_SPEED;
	SingleplayerCharacter->SM_Flashlight->SetWorldRotation(LerpedRotation);
	
	// ARM ROTATING //
	if(bState && FMath::IsNearlyEqual(ArmAngle, FLASHLIGHT_STATICS_ARM_ON, 1.0f)) return;

	ArmAngle += (bState ? 1.f : -1.f) * FLASHLIGHT_STATICS_ARM_ALPHA * DeltaTime;
	ArmAngle = FMath::Clamp(ArmAngle, FLASHLIGHT_STATICS_ARM_OFF, FLASHLIGHT_STATICS_ARM_ON);
	SingleplayerCharacter->FlashlightSpringArmComponent->SetRelativeRotation(FRotator(ArmAngle, -160, 0));
	SingleplayerCharacter->SLC_Flashlight->SetVisibility(FMath::IsNearlyEqual(ArmAngle, FLASHLIGHT_STATICS_ARM_ON,  1.0f), true);
	SingleplayerCharacter->SM_Flashlight->SetVisibility(!FMath::IsNearlyEqual(ArmAngle, FLASHLIGHT_STATICS_ARM_OFF, 1.0f), true);
}

void FFlashlightStatics::SetEnabled(bool bInEnabled)
{
	bEnabled = bInEnabled;
	SingleplayerCharacter->SM_Flashlight->SetVisibility(bEnabled && bState, true);
}

void FFlashlightStatics::SetState(bool bInState)
{
	bState = bInState;
	if(bEnabled && bState) SingleplayerCharacter->SM_Flashlight->SetVisibility(true, true);
}
