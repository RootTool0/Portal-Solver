// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/SolverGunStatics.h"

#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameCore/AbsoluteSolverActor.h"
#include "Elements/FlashlightElement.h"
#include "Elements/LaserPanelElement.h"
#include "Elements/PedestalButtonElement.h"
#include "Elements/SolverButtonElement.h"
#include "Elements/SolverGunPedestalElement.h"
#include "GameCore/PortalSolver.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Interfaces/CubeElementInterface.h"
#include "Statics/CubeElementStatics.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/AbsoluteSolverStatics.h"
#include "Statics/FlashlightStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI/UI_InGame.h"

#define Full2Half(x) ((x) <= 180 ? (x) : (x) - 360)

void FSolverGunStatics::Initialize()
{
	GPortalSolver->SolverGunSoundFailure      = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_Failure.SW_SolverHand_Failure");
	GPortalSolver->SolverGunSoundLoop         = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_Loop.SW_SolverHand_Loop");
	GPortalSolver->SolverGunSoundPickUp       = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_PickUp.SW_SolverHand_PickUp");
	GPortalSolver->SolverGunSoundPowerUp      = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_PowerUp.SW_SolverHand_PowerUp");
	GPortalSolver->SolverGunSoundRelease      = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_Release.SW_SolverHand_Release");
	GPortalSolver->SolverGunSoundThrow        = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_Throw.SW_SolverHand_Throw");
	GPortalSolver->SolverGunSoundCallbackPing = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_CallbackPing.SW_SolverHand_CallbackPing");
	GPortalSolver->SolverGunSoundSnap         = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverHand/SW_SolverHand_Snap.SW_SolverHand_Snap");
	
	GPortalSolver->SolverGunAnimFailure = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Failure.AS_SolverHand_Failure");
	GPortalSolver->SolverGunAnimPowerUp = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_PowerUp.AS_SolverHand_PowerUp");
	GPortalSolver->SolverGunAnimSnap    = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Snap.AS_SolverHand_Snap");
	GPortalSolver->SolverGunAnimHold    = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Hold.AS_SolverHand_Hold");
	GPortalSolver->SolverGunAnimThrow   = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Throw.AS_SolverHand_Throw");
	GPortalSolver->SolverGunAnimNope    = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Nope.AS_SolverHand_Nope");
	GPortalSolver->SolverGunAnimRotate  = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Weapons/SolverHand/AS_SolverHand_Rotate.AS_SolverHand_Rotate");
	
	GPortalSolver->SolverGunMaterialTranslate = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/AbsoluteSolver/Materials/M_AbsoluteSolver_Translate.M_AbsoluteSolver_Translate");
	GPortalSolver->SolverGunMaterialRotate    = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/AbsoluteSolver/Materials/M_AbsoluteSolver_Rotate.M_AbsoluteSolver_Rotate");
}

void FSolverGunStatics::InitializeToWorld(ASingleplayerCharacter* InSingleplayerCharacter)
{
	bEnabled = false;
	Grabbing = ESolverGunGrabbing::None;
	bIsRotating = false;
	bIsShift = false;
	bIsAlt = false;
	bIsFreeze = false;
	bAnimationAvailable = true;
	bAnimationAvailable = true;
	bIsCallbackPingAvailable = true;
	
	CurrentRayDistance = 0.f;
	CurrentWheelSpeed = 1.f;
	CurrentRotationSpeed = 1.f;
	
	TargetHandAngle = 0.f;
	CurrentHandAngle = 0.f;
	
	MouseRotator = FVector2D::ZeroVector;
	CachedSingleplayerCharacterYaw = 0.f;
	
	CubeElementInterface = nullptr;
	HighlightableObjectInterface = nullptr;
	LaserPanelElement = nullptr;
	
	SingleplayerCharacter = nullptr;
	AbsoluteSolverActor = nullptr;
	
	SingleplayerCharacter = InSingleplayerCharacter;
	AbsoluteSolverActor = InSingleplayerCharacter->GetWorld()->SpawnActor<AAbsoluteSolverActor>(AAbsoluteSolverActor::StaticClass());
	
	AbsoluteSolverActor->SetActorHiddenInGame(true);
}

void FSolverGunStatics::Tick(float DeltaTime)
{
	SolverTick();
	CursorTick();
	
	if(CurrentHandAngle == 0.f && TargetHandAngle == 0.f) return;
	/*SolverGunAnimInstance->Speed*/ SingleplayerCharacter->SolverGunHandAngle = CurrentHandAngle = FMath::Lerp(CurrentHandAngle, TargetHandAngle, SOLVER_GUN_STATICS_HAND_ROTATE_SPEED);
}

void FSolverGunStatics::SetEnabled(bool bInEnabled)
{
	SingleplayerCharacter->SkM_SolverGun->SetHiddenInGame(!bInEnabled, true);
	bEnabled = bInEnabled;
	
	if(bInEnabled)
		PowerOn();
	else
	{
		PowerOff();
		FFlashlightStatics::SetEnabled(false);
	}
}

#pragma region Tick
void FSolverGunStatics::SolverTick()
{
	if(Grabbing == ESolverGunGrabbing::None) return;
	if(!SingleplayerCharacter->PhysicsHandleComponent
		|| (Grabbing == ESolverGunGrabbing::Cube && (!CubeElementInterface || !CubeElementInterface.GetObject()))
		|| (Grabbing == ESolverGunGrabbing::LaserPanel && !LaserPanelElement.IsValid())
	)
	{
		StopAnimation();
		Grabbing = ESolverGunGrabbing::None;
		return;
	}
	
	if(Grabbing == ESolverGunGrabbing::Cube)
	{
		UPrimitiveComponent* GrabbableInterfaceRootComponent = FCubeElementStatics::GetRootComponent(CubeElementInterface);
		
		// Ray I (Begin -> SingleplayerCharacter Cursor Point)
		FVector Begin =          SingleplayerCharacter->CameraComponent->GetComponentLocation();
		FVector End   = Begin + (SingleplayerCharacter->CameraComponent->GetForwardVector() * CurrentRayDistance);
		
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(SingleplayerCharacter.Get());
		Params.AddIgnoredActor(AbsoluteSolverActor.Get());
		Params.AddIgnoredComponent(GrabbableInterfaceRootComponent);
		
		if(SingleplayerCharacter->GetWorld()->LineTraceSingleByChannel(Hit, Begin, End, ECC_GameTraceChannel4, Params) && !Hit.GetComponent()->IsSimulatingPhysics())
			End = Hit.ImpactPoint;
		
		// Ray II (Object -> SingleplayerCharacter Cursor Point)
		Begin = FCubeElementStatics::GetRootComponent(CubeElementInterface)->GetComponentLocation();
		
		if(SingleplayerCharacter->GetWorld()->LineTraceSingleByChannel(Hit, Begin, End, ECC_GameTraceChannel6, Params) && !Hit.GetComponent()->IsSimulatingPhysics())
			End = Hit.ImpactPoint;
		
		if(FVector::Dist(Begin, End) >= 1.5f*(bEnabled ? SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX : SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER))
		{
			Release(false);
			return;
		}
		
		if(!bIsFreeze)
		{
			SingleplayerCharacter->PhysicsHandleComponent->SetTargetLocation(FMath::Lerp(GrabbableInterfaceRootComponent->GetComponentLocation(), End, SOLVER_GUN_STATICS_PHYSICS_ALPHA));
			CachedSingleplayerCharacterYaw = SingleplayerCharacter->GetControlRotation().Yaw;
		}

		FRotator Rotator = FRotator(MouseRotator.Y, MouseRotator.X + CachedSingleplayerCharacterYaw, 0);
		if(FPortalSolverSettings::SolverGun_Experimental)
		{
			const FRotator PlayerYawRotator = FRotator(0.f, CachedSingleplayerCharacterYaw, 0.f);
			const FVector AxisOfRotation = FRotationMatrix(PlayerYawRotator).GetUnitAxis(EAxis::Y);
			const FQuat BaseQuat = FRotator(0.f, MouseRotator.X + CachedSingleplayerCharacterYaw, 0.f).Quaternion();
			const FQuat VerticalQuat = FQuat(AxisOfRotation, FMath::DegreesToRadians(-MouseRotator.Y));
			Rotator = (VerticalQuat * BaseQuat).Rotator();
			
			/*
			// FVector::RightVector
			// GrabbableInterfaceRootComponent->GetRightVector()
			const FRotator PlayerYawRotator = FRotator(0.f, CachedSingleplayerCharacterYaw, 0.f);
			const FVector AxisOfRotation = FRotationMatrix(PlayerYawRotator).GetUnitAxis(EAxis::Y);
			
			const FQuat BaseQuat = FRotator(0.f, MouseRotator.X + CachedSingleplayerCharacterYaw, 0.f).Quaternion();
			const FQuat VerticalQuat = FQuat(AxisOfRotation, FMath::DegreesToRadians(-MouseRotator.Y));
			
			Rotator = (VerticalQuat * BaseQuat).Rotator();
			*/
		}
		
		GrabbableInterfaceRootComponent->SetWorldRotation(FMath::Lerp(GrabbableInterfaceRootComponent->GetComponentRotation(), Rotator, SOLVER_GUN_STATICS_PHYSICS_ALPHA));
		GrabbableInterfaceRootComponent->SetAllPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
		GrabbableInterfaceRootComponent->SetPhysicsLinearVelocity(GrabbableInterfaceRootComponent->GetPhysicsLinearVelocity().GetClampedToSize(-SOLVER_GUN_STATICS_OBJECT_MAX_VELOCITY, SOLVER_GUN_STATICS_OBJECT_MAX_VELOCITY));
		
		if(bIsShift)
		{
			AbsoluteSolverActor->SetAbsoluteSolverRotation(MouseRotator.X + CachedSingleplayerCharacterYaw, MouseRotator.Y);
			AbsoluteSolverActor->UpdateAbsoluteSolverShift();
		}
		
		if(bEnabled)
			SingleplayerCharacter->PS_AC_SolverGunLoop->PlaySound(GPortalSolver->SolverGunSoundLoop, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation(), true, nullptr, true);

		return;
	}
	
	if(Grabbing == ESolverGunGrabbing::LaserPanel)
	{
		LaserPanelElement->Angle = MouseRotator.X;
		LaserPanelElement->UpdateAngle();
		MouseRotator.X = LaserPanelElement->Angle;
		return;
	}
}

void FSolverGunStatics::CursorTick()
{
	if(!bEnabled || (!bIsFreeze && Grabbing != ESolverGunGrabbing::None))
	{
		FUserInterfaceStatics::UI_InGame->SetCursorAbsoluteSolverState(false);
		if(HighlightableObjectInterface)
		{
			HighlightableObjectInterface->UnhighlightObject();
			HighlightableObjectInterface = nullptr;
		}
		return;
	}
	
	FVector Begin =         SingleplayerCharacter->CameraComponent->GetComponentLocation();
	FVector End   = Begin + SingleplayerCharacter->CameraComponent->GetForwardVector() * SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX;
	
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(SingleplayerCharacter.Get());
	
	if(SingleplayerCharacter->GetWorld()->LineTraceSingleByChannel(Hit, Begin, End, ECC_GameTraceChannel4, Params))
	{
		TScriptInterface<IHighlightableObjectInterface> Interface(Hit.GetActor());
		if(Interface)
		{
			bool bIsInteractable = Hit.GetActor() != CubeElementInterface.GetObject() && Interface->IsInteractable(bEnabled, Hit.Distance <= SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER, bIsFreeze);
			FUserInterfaceStatics::UI_InGame->SetCursorAbsoluteSolverState(bIsInteractable);
			
			if(bIsInteractable)
			{
				if(HighlightableObjectInterface != Interface)
				{
					if(HighlightableObjectInterface) HighlightableObjectInterface->UnhighlightObject();
					HighlightableObjectInterface = Interface;
					HighlightableObjectInterface->HighlightObject();
				}
				return;
			}
		}
	}
	
	FUserInterfaceStatics::UI_InGame->SetCursorAbsoluteSolverState(false);
	if(HighlightableObjectInterface.GetInterface() && HighlightableObjectInterface.GetObject())
	{
		HighlightableObjectInterface->UnhighlightObject();
		HighlightableObjectInterface = nullptr;
	}
}
#pragma endregion

#pragma region Solver Gun Logic
void FSolverGunStatics::PowerOn()
{
	if(!bEnabled) return;
	
	PlayAnimation(GPortalSolver->SolverGunAnimPowerUp, false, true);
	SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundPowerUp, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
}

void FSolverGunStatics::PowerOff()
{
	if(!bEnabled) return;
	
	PlayAnimation(GPortalSolver->SolverGunAnimPowerUp, false, false, false, true);
}

void FSolverGunStatics::Use()
{
	if(!bIsFreeze && Grabbing != ESolverGunGrabbing::None)
	{
		Release(false);
		return;
	}
	
	FVector Begin =         SingleplayerCharacter->CameraComponent->GetComponentLocation();
	FVector End   = Begin + SingleplayerCharacter->CameraComponent->GetForwardVector() * (bEnabled ? SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX : SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER);
	
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(SingleplayerCharacter.Get());
	
	if(!SingleplayerCharacter->GetWorld()->LineTraceSingleByChannel(Hit, Begin, End, ECC_GameTraceChannel4, Params) && bEnabled)
	{
		PlayAnimation(GPortalSolver->SolverGunAnimFailure);
		SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundFailure, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
	}
	
	if(Hit.Distance <= SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER)
	{
		// PEDESTAL BUTTON //
		if(APedestalButtonElement* PedestalButtonElement = Cast<APedestalButtonElement>(Hit.GetActor()))
		{
			PedestalButtonElement->Click();
			return;
		}
		
		// PEDESTAL SOLVER GUN //
		if(ASolverGunPedestalElement* SolverGunPedestalElement = Cast<ASolverGunPedestalElement>(Hit.GetActor()))
		{
			if(bEnabled || SolverGunPedestalElement->State == 0) return;
			SolverGunPedestalElement->GrabSolverGun();
			SetEnabled(true);
			return;
		}
	}
	
	if(bEnabled)
		if(AActor* HitActor = Hit.GetActor())
		{
			// SOLVER BUTTON ELEMENT //
			if(ASolverButtonElement* SolverButtonElement = Cast<ASolverButtonElement>(HitActor))
			{
				if(SolverButtonElement->GetBlocked())
				{
					PlayAnimation(GPortalSolver->SolverGunAnimFailure);
					SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundFailure, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
				}
				else
				{
					SolverButtonElement->Click();
					SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundPickUp, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
				}
				return;
			}
			
			// FLASHLIGHT ELEMENT //
			if(HitActor->IsA(AFlashlightElement::StaticClass()))
			{
				HitActor->Destroy();
				SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundPickUp, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
				SingleplayerCharacter->SetFlashlightEnabled(true);
				return;
			}
		}
	
	if(Grabbing != ESolverGunGrabbing::None)
	{
		Release(false);
		return;
	}
	
	if(bEnabled)
		if(AActor* HitActor = Hit.GetActor())
		{
			// LASER PANEL ELEMENT //
			if(ALaserPanelElement* LaserPanelElementHit = Cast<ALaserPanelElement>(HitActor))
			{
				if(!LaserPanelElementHit->IsSolverGunAvailable()) return;
				
				LaserPanelElement = LaserPanelElementHit;
				MouseRotator = FVector2D(LaserPanelElementHit->Angle, 0.f);
				
				PlayAnimation(GPortalSolver->SolverGunAnimHold, true);
				SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundPickUp, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
				
				Grabbing = ESolverGunGrabbing::LaserPanel;
				
				return;
			}
		}
	
	// GRABBING OBJECT //
	if(PortalSolverTemplates::GetInterfaceFromActor<ICubeElementInterface>(CubeElementInterface, Hit.GetActor()))
	{
		UPrimitiveComponent* GrabbableInterfaceRootComponent = FCubeElementStatics::GetRootComponent(CubeElementInterface);
		
		if(bEnabled)
		{
			AbsoluteSolverActor->AttachToObject(Cast<AActor>(CubeElementInterface.GetObject()));
			AbsoluteSolverActor->SetupAbsoluteSolver(CubeElementInterface->GetAbsoluteSolverBaseScale(), CubeElementInterface->GetAbsoluteSolverRingScale());
			AbsoluteSolverActor->SetAbsoluteSolverIsRotating(bIsRotating);
			AbsoluteSolverActor->SetAbsoluteSolverShiftVisible(bIsShift);
			AbsoluteSolverActor->SetActorHiddenInGame(false);
			
			PlayAnimation(GPortalSolver->SolverGunAnimHold, true);
			SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundPickUp, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation());
		}
		
		SingleplayerCharacter->PhysicsHandleComponent->GrabComponentAtLocation(Hit.GetComponent(), NAME_None, Hit.GetComponent()->GetCenterOfMass());
		GrabbableInterfaceRootComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		
		if(bIsAlt)
		{
			// MouseRotator = GrabbableInterfaceRootComponent->GetComponentRotation() - FRotator(0, SingleplayerCharacter->GetControlRotation().Yaw, 0);
			const FRotator RelativeRot = GrabbableInterfaceRootComponent->GetComponentRotation() - FRotator(0, SingleplayerCharacter->GetControlRotation().Yaw, 0);
			
			MouseRotator.X = RelativeRot.Yaw;
			MouseRotator.Y = FMath::Clamp(RelativeRot.Pitch, -89.f, 89.f);
		}
		else
		{
			MouseRotator = CubeElementInterface->GetIsMultiTake() ? FVector2D(FMath::RoundToDouble(Full2Half(Full2Half(SingleplayerCharacter->GetControlRotation().Yaw) - GrabbableInterfaceRootComponent->GetComponentRotation().Yaw) / 45.0) * -45.0, 0.f) : FVector2D::ZeroVector;
		}
		
		if(bEnabled) CurrentRayDistance = bIsShift ? SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MIN : FMath::Clamp(Hit.Distance, SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MIN, SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX);
		else CurrentRayDistance = SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER;
		
		Grabbing = ESolverGunGrabbing::Cube;
		bIsFreeze = false;
		CachedSingleplayerCharacterYaw = SingleplayerCharacter->GetControlRotation().Yaw;
		
		return;
	}
}

void FSolverGunStatics::Shift(bool bState)
{
	if(!bEnabled) return;
	
	bIsShift = bState;
	CurrentWheelSpeed    = bIsShift ? SOLVER_GUN_STATICS_SPECIAL_SPEED_WHEEL    : 1.f;
	CurrentRotationSpeed = bIsShift ? SOLVER_GUN_STATICS_SPECIAL_SPEED_ROTATION : 1.f;
	
	UpdateAbsoluteSolverState();
}

void FSolverGunStatics::Freeze()
{
	if(!bEnabled || Grabbing != ESolverGunGrabbing::Cube) return;
	
	bIsFreeze = !bIsFreeze;
	// GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(L"[FSolverGunStatics] Freeze: %s!", bIsFreeze ? L"Enabled" : L"Disabled!"));
}

void FSolverGunStatics::Experimental()
{
	FPortalSolverSettings::SolverGun_Experimental = !FPortalSolverSettings::SolverGun_Experimental;
	// GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(L"[FSolverGunStatics] Experimental: %s!", FPortalSolverSettings::SolverGun_Experimental ? L"Enabled" : L"Disabled!"));
}

void FSolverGunStatics::Release(bool bThrow, bool bImmediately, UObject* InObject)
{
	if(InObject && InObject != CubeElementInterface.GetObject()) return;
	
	ASingleplayerCharacter* SingleplayerCharacterPtr = SingleplayerCharacter.Get();
	if(!SingleplayerCharacterPtr) return;
	
	if(Grabbing == ESolverGunGrabbing::Cube)
	{
		if(!CubeElementInterface || !CubeElementInterface.GetObject()) return;
		
		UPrimitiveComponent* GrabbableInterfaceRootComponent = FCubeElementStatics::GetRootComponent(CubeElementInterface);
		if(!bImmediately && SingleplayerCharacterPtr->GetCapsuleComponent()->IsOverlappingComponent(GrabbableInterfaceRootComponent)) return;
		
		AbsoluteSolverActor->SetActorHiddenInGame(true);
		AbsoluteSolverActor->DetachFromObject();
		
		GrabbableInterfaceRootComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
		if(bEnabled)
		{
			if(bThrow)
			{
				GrabbableInterfaceRootComponent->AddImpulse(SingleplayerCharacterPtr->CameraComponent->GetForwardVector() * SOLVER_GUN_STATICS_OBJECT_THROW_FORCE, NAME_None, true);
				PlayAnimation(GPortalSolver->SolverGunAnimThrow);
				SingleplayerCharacterPtr->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundThrow, SingleplayerCharacterPtr->SkM_SolverGun->GetComponentLocation());
			}
			else
			{
				StopAnimation();
				SingleplayerCharacterPtr->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundRelease, SingleplayerCharacterPtr->SkM_SolverGun->GetComponentLocation());
			}
		}
		
		GrabbableInterfaceRootComponent->SetPhysicsLinearVelocity(GrabbableInterfaceRootComponent->GetPhysicsLinearVelocity().GetClampedToSize(-SOLVER_GUN_STATICS_OBJECT_MAX_VELOCITY, SOLVER_GUN_STATICS_OBJECT_MAX_VELOCITY));
		SingleplayerCharacterPtr->PhysicsHandleComponent->ReleaseComponent();
	}
	else if(Grabbing == ESolverGunGrabbing::LaserPanel)
	{
		LaserPanelElement = nullptr;
		
		StopAnimation();
		SingleplayerCharacterPtr->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundRelease, SingleplayerCharacterPtr->SkM_SolverGun->GetComponentLocation());
	}
	
	SingleplayerCharacterPtr->PS_AC_SolverGunLoop->StopSound();
	
	MouseRotator = FVector2D::ZeroVector;
	CubeElementInterface = nullptr;
	bIsFreeze = false;
	TargetHandAngle = 0.f;
	Grabbing = ESolverGunGrabbing::None;
}

void FSolverGunStatics::CallbackPing()
{
	if(!bEnabled) return;
	if(SingleplayerCharacter->SkM_SolverGun->GetAnimInstance()->IsSlotActive(FName("DefaultSlot"))) return;
	if(!bIsCallbackPingAvailable) { PlayAnimation(GPortalSolver->SolverGunAnimNope, false, false); return; }
	
	bIsCallbackPingAvailable = false;
	PlayAnimation(GPortalSolver->SolverGunAnimSnap, false, false);
	SingleplayerCharacter->PS_AC_SolverGun->PlaySound(GPortalSolver->SolverGunSoundSnap, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation(), false);
	
	FTimerHandle TimerHandle1;
	GPortalSolver->GetWorld()->GetTimerManager().SetTimer(TimerHandle1, FTimerDelegate::CreateLambda([]()
	{
		FAbsoluteSolverStatics::CallCallbackPing(SOLVER_GUN_STATICS_CALLBACK_PING_DURATION_SECONDS);
		if(ASingleplayerCharacter* SingleplayerCharacterPtr = SingleplayerCharacter.Get())
			SingleplayerCharacterPtr->PS_AC_SolverGunLoop->PlaySound(GPortalSolver->SolverGunSoundCallbackPing, SingleplayerCharacter->SkM_SolverGun->GetComponentLocation(), true);
	}), 0.57f, false);
	
	FTimerHandle TimerHandle2;
	GPortalSolver->GetWorld()->GetTimerManager().SetTimer(TimerHandle2, FTimerDelegate::CreateLambda([]()
	{
		bIsCallbackPingAvailable = true;
	}), FMath::RandRange(SOLVER_GUN_STATICS_CALLBACK_PING_RELOAD_TIMER_MIN_SECONDS + SOLVER_GUN_STATICS_CALLBACK_PING_DURATION_SECONDS, SOLVER_GUN_STATICS_CALLBACK_PING_RELOAD_TIMER_MAX_SECONDS + SOLVER_GUN_STATICS_CALLBACK_PING_DURATION_SECONDS), false);
}
#pragma endregion

#pragma region Mouse
void FSolverGunStatics::MouseRotate(bool bState)
{
	bIsRotating = bState;
	if(!bIsRotating) TargetHandAngle = 0.f;
	if(bEnabled)
	{
		UpdateAbsoluteSolverState();
		if(Grabbing != ESolverGunGrabbing::None) PlayAnimation(bState ? GPortalSolver->SolverGunAnimRotate : GPortalSolver->SolverGunAnimHold, true);
		
		if(bState && bIsFreeze && CubeElementInterface && CubeElementInterface.GetObject() && CubeElementInterface.GetInterface())
		{
			const UPrimitiveComponent* GrabbableInterfaceRootComponent = FCubeElementStatics::GetRootComponent(CubeElementInterface);
			if(!GrabbableInterfaceRootComponent) return;
			
			CachedSingleplayerCharacterYaw = SingleplayerCharacter->GetControlRotation().Yaw;
			
			/*
			if(FPortalSolverSettings::SolverGun_Experimental)
			{
				
			}
			else
			{
				const FRotator Rotator = GrabbableInterfaceRootComponent->GetComponentRotation() - FRotator(0, SingleplayerCharacter->GetControlRotation().Yaw, 0);
				MouseRotator.X = Rotator.Yaw;
				MouseRotator.Y = FMath::Clamp(Rotator.Pitch, -89.f, 89.f);
			}
			*/
			/*
			if(FPortalSolverSettings::SolverGun_Experimental)
			{
				// 1. Получаем текущую ориентацию объекта
				const FQuat CurrentQuat = GrabbableInterfaceRootComponent->GetComponentRotation().Quaternion();

				// 2. Извлекаем Yaw (горизонтальный угол) из направления объекта на плоскости
				const FVector ForwardVector = CurrentQuat.GetForwardVector();
				MouseRotator.X = FRotator::NormalizeAxis(ForwardVector.Rotation().Yaw - CachedSingleplayerCharacterYaw);

				// 3. Восстанавливаем базовый кватернион (как в исходной функции)
				const FQuat BaseQuat = FRotator(0.f, MouseRotator.X + CachedSingleplayerCharacterYaw, 0.f).Quaternion();

				// 4. Находим чистый вертикальный кватернион: VerticalQuat = CurrentQuat * BaseQuat.Inverse()
				const FQuat VerticalQuat = CurrentQuat * BaseQuat.Inverse();

				// 5. Задаем ось вращения персонажа
				const FRotator PlayerYawRotator = FRotator(0.f, SingleplayerCharacter->GetControlRotation().Yaw, 0.f);
				const FVector AxisOfRotation = FRotationMatrix(PlayerYawRotator).GetUnitAxis(EAxis::Y);

				// 6. Извлекаем угол twist вокруг AxisOfRotation (в радианах)
				const float TwistAngleRadians = VerticalQuat.GetTwistAngle(AxisOfRotation);

				// Переводим в градусы и инвертируем знак, так как в оригинале было -MouseRotator.Y
				const float UnclampedPitch = -FMath::RadiansToDegrees(TwistAngleRadians);

				// Нормализуем ось, чтобы избежать проблем при переходе через 180 градусов, и зажимаем в лимиты
				MouseRotator.Y = FMath::Clamp(FRotator::NormalizeAxis(UnclampedPitch), -89.f, 89.f);
			}
			else
			{
				// Стандартная (не экспериментальная) логика
				const FRotator Rotator = GrabbableInterfaceRootComponent->GetComponentRotation() - FRotator(0, CachedSingleplayerCharacterYaw, 0);
				MouseRotator.X = Rotator.Yaw;
				MouseRotator.Y = FMath::Clamp(Rotator.Pitch, -89.f, 89.f);
			}
			*/
			
			const FRotator Rotator = GrabbableInterfaceRootComponent->GetComponentRotation() - FRotator(0, SingleplayerCharacter->GetControlRotation().Yaw, 0);
			MouseRotator.X = Rotator.Yaw;
			MouseRotator.Y = FMath::Clamp(Rotator.Pitch, -89.f, 89.f);
		}
	}
}

void FSolverGunStatics::MouseWheel(float InputVal)
{
	if(bEnabled) CurrentRayDistance = FMath::Clamp(CurrentRayDistance + InputVal * CurrentWheelSpeed, SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MIN, SOLVER_GUN_STATICS_RAY_DISTANCE_SOLVER_GUN_MAX);
	else CurrentRayDistance = SOLVER_GUN_STATICS_RAY_DISTANCE_PLAYER;
}

void FSolverGunStatics::MouseMove(FVector2D RotationInput)
{
	if(RotationInput.Y != 0) // Up - Down
	{
		if(bIsShift) return;
		
		MouseRotator.Y = FMath::Clamp(MouseRotator.Y + (RotationInput.Y * CurrentRotationSpeed), -89.f, 89.f);
	}
	
	if(RotationInput.X != 0) // Left - Right
	{
		const float DeltaAngle = RotationInput.X * CurrentRotationSpeed;
		
		MouseRotator.X += DeltaAngle;
		FAbsoluteSolverStatics::UpdateRotating(DeltaAngle);
		TargetHandAngle = FMath::Clamp(TargetHandAngle + DeltaAngle, -SOLVER_GUN_STATICS_HAND_ROTATE_MAX, SOLVER_GUN_STATICS_HAND_ROTATE_MAX);
	}
}
#pragma endregion

void FSolverGunStatics::UpdateAbsoluteSolverState()
{
	if(Grabbing != ESolverGunGrabbing::None)
	{
		AbsoluteSolverActor->SetAbsoluteSolverIsRotating(bIsRotating);
		AbsoluteSolverActor->SetAbsoluteSolverShiftVisible(bIsShift && bEnabled);
	}
	if(SingleplayerCharacter->SkM_SolverGun) SingleplayerCharacter->SkM_SolverGun->SetMaterial(0, bIsRotating ? GPortalSolver->SolverGunMaterialRotate : GPortalSolver->SolverGunMaterialTranslate);
}

void FSolverGunStatics::PlayAnimation(UAnimSequence* Animation, bool bLoop, bool bIsWakeUp, bool bBreakIfAnyAnimationPlaying, bool bReverse)
{
	if(!bEnabled || !bAnimationAvailable) return;
	if(UAnimInstance* SolverGunAnimInstance = SingleplayerCharacter->SkM_SolverGun->GetAnimInstance())
		if(bBreakIfAnyAnimationPlaying ? !SolverGunAnimInstance->IsSlotActive(FName("DefaultSlot")) : !SolverGunAnimInstance->IsPlayingSlotAnimation(Animation, FName("DefaultSlot")))
			SolverGunAnimInstance->PlaySlotAnimationAsDynamicMontage(
				Animation,
				FName("DefaultSlot"),
				bIsWakeUp ? .0f : .25f,
				.25f,
				bReverse ? -1 : 1,
				bLoop ? 65536 : 1,
				-1,
				bReverse ? Animation->GetPlayLength() : 0);
}

void FSolverGunStatics::StopAnimation()
{
	if(!bEnabled) return;
	if(UAnimInstance* SolverGunAnimInstance = SingleplayerCharacter->SkM_SolverGun->GetAnimInstance())
		SolverGunAnimInstance->StopSlotAnimation(.25f, FName("DefaultSlot"));
}
