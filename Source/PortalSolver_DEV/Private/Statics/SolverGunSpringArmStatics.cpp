// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Statics/SolverGunSpringArmStatics.h"

#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Camera/CameraComponent.h"

FVector RotateAroundPoint(const FVector& Point, const FVector& Center, const FVector& Axis, float AngleDegrees)
{
	return Center + (Point - Center).RotateAngleAxis(AngleDegrees, Axis);
}

FVector RotateAroundPointWithFixedRadius(const FVector& Point, const FVector& Center, const FVector& Axis, float Radius, float AngleDegrees)
{
	return RotateAroundPoint(Center + (Point - Center).GetSafeNormal() * Radius, Center, Axis, AngleDegrees);
}

void FSolverGunSpringArmStatics::Initialize(ASingleplayerCharacter* InSingleplayerCharacter)
{
	OldCameraRotation = FRotator::ZeroRotator;
	SolverGunDefaultPosition = FVector::ZeroVector;
	SolverGunImAxis = FVector::ZeroVector;

	SolverGunCurrentPosition = FVector::ZeroVector;
	SolverGunAngle = 0;
	
	SolverGunDefaultPosition = InSingleplayerCharacter->SkM_SolverGun->GetRelativeLocation();
	SolverGunImAxis = SolverGunDefaultPosition - FVector(SOLVER_GUN_SPRING_ARM_STATICS_RADIUS, 0, 0);
}

void FSolverGunSpringArmStatics::Tick(ASingleplayerCharacter* InSingleplayerCharacter, float DeltaTime)
{
	FRotator DeltaRotation = OldCameraRotation - InSingleplayerCharacter->CameraComponent->GetComponentRotation();
	DeltaRotation.Normalize();
	OldCameraRotation = InSingleplayerCharacter->CameraComponent->GetComponentRotation();
	
	FVector2D Delta = FVector2D(DeltaRotation.Yaw, DeltaRotation.Pitch) * 4.f;
	
#if SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_ENABLED
		Delta.X = FMath::Clamp(Delta.X, SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_HORIZONTAL_MIN, SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_HORIZONTAL_MAX);
		Delta.Y = FMath::Clamp(Delta.Y, SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_VERTICAL_MIN, SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_VERTICAL_MAX);
#endif
	
	float F = Delta.X;
	float Fabs = FMath::Abs(Delta.X);
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, Delta.ToString());
	
	if(Fabs >= SOLVER_GUN_SPRING_ARM_STATICS_LIMIT_TO_START_ROTATING) SolverGunCurrentPosition = RotateAroundPointWithFixedRadius
	(
		SolverGunCurrentPosition,
		SolverGunImAxis,
		FVector::UpVector,
		SOLVER_GUN_SPRING_ARM_STATICS_RADIUS,
		FMath::Sign(F) * (Fabs - SOLVER_GUN_SPRING_ARM_STATICS_LIMIT_TO_START_ROTATING) * SOLVER_GUN_SPRING_ARM_STATICS_HORIZONTAL_SPEED
	);
	else SolverGunCurrentPosition = RotateAroundPoint(SolverGunDefaultPosition, SolverGunImAxis, FVector::UpVector, F);
	
	SolverGunCurrentPosition = RotateAroundPointWithFixedRadius
	(
		SolverGunCurrentPosition,
		SolverGunImAxis,
		FVector::RightVector,
		SOLVER_GUN_SPRING_ARM_STATICS_RADIUS,
		-Delta.Y * SOLVER_GUN_SPRING_ARM_STATICS_VERTICAL_SPEED
	);
	
	// SetSolverGunOffset(DeltaTime);
	{
		FVector pos = FMath::Lerp(
			   InSingleplayerCharacter->SkM_SolverGun->GetRelativeLocation(),
			   SolverGunCurrentPosition,
			   FMath::Clamp(DeltaTime * SOLVER_GUN_SPRING_ARM_STATICS_INTERP_SPEED, 0.f, 1.f));

		pos.Y += SOLVER_GUN_SPRING_ARM_STATICS_WALK_POS_AMPL * FMath::Sin(InSingleplayerCharacter->GetWorld()->GetTimeSeconds() * SOLVER_GUN_SPRING_ARM_STATICS_WALK_FREQ) * InSingleplayerCharacter->GetVelocity().Size2D();
	
		InSingleplayerCharacter->SkM_SolverGun->SetRelativeLocation(pos);
		SolverGunCurrentPosition = pos;
	}
	
	// CalcSolverGunRotation();
	{
		FVector CenterPoint = InSingleplayerCharacter->CameraComponent->GetComponentLocation() + InSingleplayerCharacter->CameraComponent->GetForwardVector() * SOLVER_GUN_SPRING_ARM_STATICS_CENTER_POINT_DISTANCE;
		float aaa = SOLVER_GUN_SPRING_ARM_STATICS_WALK_ROT_AMPL * FMath::Sin(InSingleplayerCharacter->GetWorld()->GetTimeSeconds() * SOLVER_GUN_SPRING_ARM_STATICS_WALK_FREQ) * InSingleplayerCharacter->GetVelocity().Size2D();
		CenterPoint += InSingleplayerCharacter->CameraComponent->GetUpVector() * -FMath::Abs(aaa);
		FVector ToTarget = (CenterPoint - InSingleplayerCharacter->SkM_SolverGun->GetComponentLocation()).GetSafeNormal();

		FMatrix LookAtMatrix = FRotationMatrix::MakeFromYZ(ToTarget, InSingleplayerCharacter->CameraComponent->GetUpVector());
		InSingleplayerCharacter->SkM_SolverGun->SetWorldRotation(LookAtMatrix.Rotator());
	}
	
	// Pitch - Up/Down
	// Yaw - Left/Right
	
	// X - Forward/Backward
	// Y - Right/Left
	// Z - Up/Down
}
