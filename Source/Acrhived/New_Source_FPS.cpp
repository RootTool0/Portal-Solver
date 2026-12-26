// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "New_Source_FPS.h"

#include "PortalSolverUtilities.h"
#include "AbsoluteSolverActor.h"
#include "Subsystems/LevelTransitionSubsystem.h"
#include "PS_AudioComponent.h"
#include "UI/UI_ESC_Menu.h"
#include "UI/UI_Fade.h"
#include "UI/UI_LoadingScreen.h"
#include "WorldSettingsActor.h"
#include "Blueprint/UserWidget.h"
#include "Logics/SolverGunSpringArmLogic.h"
#include "Components/CapsuleComponent.h"
#include "Components/MaterialBillboardComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Settings/PortalSolverSettings.h"
#include "Subsystems/AbsoluteSolverSubsystem.h"

#if UE_BUILD_DEVELOPMENT
#include "Elements/LaserCubeElement.h"
#include "Elements/WeightCubeElement.h"
#endif

ANew_Source_FPS::ANew_Source_FPS()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(L"FirstPersonCamera");
	CameraComponent->SetupAttachment(RootComponent);

	TriggerSphereComponent = CreateDefaultSubobject<USphereComponent>(L"TriggerSphereComponent");
	TriggerSphereComponent->SetupAttachment(RootComponent);
	
	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(L"PhysicsHandle");
	
	SkM_SolverGun = CreateDefaultSubobject<USkeletalMeshComponent>(L"SM_SolverGun1");
	SkM_SolverGun->SetupAttachment(CameraComponent);

	MBC_BlackHole = CreateDefaultSubobject<UMaterialBillboardComponent>(L"MBC_BlackHole");
	MBC_BlackHole->SetupAttachment(SkM_SolverGun, L"blackhole_end");
	
	FlashlightArm = CreateDefaultSubobject<USpringArmComponent>(L"FlashlightArm");
	FlashlightArm->SetupAttachment(CameraComponent);
	
	SM_Flashlight = CreateDefaultSubobject<UStaticMeshComponent>(L"SM_Flashlight");
	SM_Flashlight->SetupAttachment(FlashlightArm);
	
	SM_FlashlightSolverPlane = CreateDefaultSubobject<UStaticMeshComponent>(L"SM_FlashlightSolverPlane");
	SM_FlashlightSolverPlane->SetupAttachment(SM_Flashlight);
	
	LCB_Flashlight = CreateDefaultSubobject<USpotLightComponent>(L"LCB_Flashlight");
	LCB_Flashlight->SetupAttachment(SM_Flashlight);
	
	PS_AC_Foot           = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Foot");
	PS_AC_Motors         = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Motors");
	PS_AC_Floor_Material = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Material");
	PS_AC_Ambient        = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AС_Ambient");
	PS_AC_SolverGun      = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_SolverGun");
	PS_AC_SolverGunLoop  = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_SolverGunLoop");
}

void ANew_Source_FPS::BeginPlay()
{
	Super::BeginPlay();
	check(GEngine != nullptr)
	
	PS_AC_Foot->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Motors->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Floor_Material->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Ambient->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_SolverGun->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_SolverGunLoop->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	FPS_CapsuleComponent = GetCapsuleComponent();
	FPS_CharacterMovementComponent = GetCharacterMovement();
	SM_FlashlightSolverPlane->SetRelativeRotation(FRotator(90, 0, 0));
	SM_FlashlightSolverPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SM_FlashlightSolverPlane->SetCastShadow(false);
	
	SolverGunLogic = NewObject<USolverGunLogic>(this);
	/*SolverGunLogic->Init(
		FSolverGunData(
			GetWorld(),
			this,
			UAbsoluteSolverSubsystem::Get(this),
			PhysicsHandle,
			PS_AC_SolverGun,
			PS_AC_SolverGunLoop,
			GetWorld()->SpawnActor<AAbsoluteSolverActor>(AAbsoluteSolverActor::StaticClass())
		)
	);*/
	//SolverGunLogic->BeginPlay();
	
	FString LevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	SetActorTickEnabled(LevelName != "Main_Menu");
	if(LevelName != "DefaultAndSafeWorldTrustMe") SolverGunLogic->SolverGun_StartUp();
	if(LevelName == "Main_Menu" || LevelName == "LVL_TestMainMenu") return;
	
	PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "PC Not Loaded !");

	//PS_GI = UPS_GI::Get(this);
	//if (!PS_GI) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "PS_GI Not Loaded !");

	PortalSolverSettings = UPortalSolverSettings::Get();
	UserInterfaceSubsystem = UUserInterfaceSubsystem::Get(this);
	
	//SolverGunArm1->InitArm(this);
	FlashlightArm->SetRelativeRotation(FRotator(-90, -160, 0));
	
	InitUI();
	UserInterfaceSubsystem->InitUserInterface(false, GetWorld());

	ULevelStreamSubsystem::Get(this)->InitFPS(this);
	
	PC->SetInputMode(FInputModeGameOnly());
	PC->SetShowMouseCursor(false);
	PC->SetPause(false);
	//SetCursorVisible(true);
	
	LastFootLocation = GetActorLocation();
	OnAmbientPlayFinished();
}

void ANew_Source_FPS::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if(GetWorld() && TH_Ambient.IsValid()) GetWorldTimerManager().ClearTimer(TH_Ambient);
	Super::EndPlay(EndPlayReason);
}

void ANew_Source_FPS::InitUI()
{
	/*if(BP_UI_ESC_Menu)
	{
		BP_UI_ESC_Menu->AddToViewport(1);
		BP_UI_ESC_Menu->SetVisibility(ESlateVisibility::Hidden);
		
		UE_DEPRECATED(5.3, L"Something....")
		int i = 0;
		BP_UI_ESC_Menu->OnResumeGame.AddDynamic(this, &ANew_Source_FPS::CloseESCMenu);
	} else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No BP_UI_ESC_Menu");
	
	if(BP_UI_LoadingScreen)
	{
		BP_UI_LoadingScreen->AddToViewport(2);
		BP_UI_LoadingScreen->SetVisibility(ESlateVisibility::Hidden);
	} else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No BP_UI_LoadingScreen");
	
	if(BP_UI_InGame)
	{
		BP_UI_InGame->AddToViewport(0);
	} else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No BP_UI_InGame");

	if(BP_UI_Fade)
	{
		BP_UI_Fade->AddToViewport(5);
		BP_UI_Fade->FadeTo(false, .5f, [this](){});
	} else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No BP_UI_Fade");*/
}

//#define NEW_SOURCE_FPS_DRAW_DEBUG_CAPSULE
//#define NEW_SOURCE_FPS_DRAW_DEBUG_CAMERA_DIR
//#define NEW_SOURCE_FPS_DRAW_DEBUG_FLASHLIGHT_DIR
void ANew_Source_FPS::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
	FootSoundTick();
	FlashlightTick(DeltaTime);
	CrouchTick();

	SolverGunLogic->Tick(DeltaTime);
	
	//SolverGunArm1->SetRelativeRotation(SolverGunArm1->GetArmAngle());
	//SolverGunArm->SetRelativeLocation(SolverGunArm->TickArm(FirstPersonCameraComponent, SkM_SolverGun, DeltaTime));
	//SolverGunArm1->TickArm(DeltaTime);
	
	//SkM_SolverGun->SetWorldRotation(FRotator(-3.8f, -89.7f + SolverGunAngle.Yaw, -2.4f + SolverGunAngle.Pitch));
	
	//SolverGunArm->CalcSolverGunRotation(FirstPersonCameraComponent, SkM_SolverGun);

	/*
	if(bShowpos)
	{
		GEngine->AddOnScreenDebugMessage(-1, 0, FColor::White, "Vel: " + FString::Printf(L"%.1f", FPS_CharacterMovementComponent->Velocity.Size()));
		GEngine->AddOnScreenDebugMessage(-1, 0, FColor::White, "Ang: " + RotatorToString(CameraComponent->GetComponentRotation()));
		GEngine->AddOnScreenDebugMessage(-1, 0, FColor::White, "Pos: " + VectorToString(CameraComponent->GetComponentLocation()));
	}
	*/
	
#ifdef NEW_SOURCE_FPS_DRAW_DEBUG_CAPSULE
	DrawDebugCapsule(GetWorld(), GetActorLocation(), FPS_CapsuleComponent->GetScaledCapsuleHalfHeight(), FPS_CapsuleComponent->GetScaledCapsuleRadius(), FPS_CapsuleComponent->GetComponentQuat(), FColor::White);
#endif

#ifdef NEW_SOURCE_FPS_DRAW_DEBUG_CAMERA_DIR
	DrawDebugLine(GetWorld(), 
		FirstPersonCameraComponent->GetComponentLocation(),
		 FirstPersonCameraComponent->GetComponentLocation() + FirstPersonCameraComponent->GetForwardVector() * 100,
		FColor::Red);
#endif

#ifdef NEW_SOURCE_FPS_DRAW_DEBUG_FLASHLIGHT_DIR
	DrawDebugLine(GetWorld(),
		FlashlightArm->GetComponentLocation(),
		FlashlightArm->GetComponentLocation() - FlashlightArm->GetForwardVector() * FlashlightArm->TargetArmLength, FColor::Red);
#endif

#if UE_BUILD_DEVELOPMENT
	if (GetLocalViewingPlayerController()->IsInputKeyDown(EKeys::One))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Spawn AWeightCubeElement");
		
		FActorSpawnParameters SpawnParams;
		if(ULevel* OverrideLevel = ULevelStreamSubsystem::Get(this)->GetLoadedLevel()) SpawnParams.OverrideLevel = OverrideLevel;
		GetWorld()->SpawnActor<AWeightCubeElement>(
			GetActorTransform().TransformPosition(FVector(100, 0, 0)),
			GetActorRotation(),
			SpawnParams);
	}
	
	if (GetLocalViewingPlayerController()->IsInputKeyDown(EKeys::Two))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Spawn ALaserCubeElement");
		
		FActorSpawnParameters SpawnParams;
		if(ULevel* OverrideLevel = ULevelStreamSubsystem::Get(this)->GetLoadedLevel()) SpawnParams.OverrideLevel = OverrideLevel;
		GetWorld()->SpawnActor<ALaserCubeElement>(
			GetActorTransform().TransformPosition(FVector(100, 0, 0)),
			GetActorRotation(),
			SpawnParams);
	}
	
	if (GetLocalViewingPlayerController()->IsInputKeyDown(EKeys::Three))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Noclip: ON");
	
		FPS_CharacterMovementComponent->SetMovementMode(MOVE_Flying);
		SetActorEnableCollision(false);
	}
	
	if (GetLocalViewingPlayerController()->IsInputKeyDown(EKeys::Four))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Noclip: OFF");
		
		FPS_CharacterMovementComponent->SetMovementMode(MOVE_Walking);
		SetActorEnableCollision(true);
	}
#endif
}

//#define NEW_SOURCE_FPS_CROUCH_UP_ALPHA .1f
//#define NEW_SOURCE_FPS_CROUCH_DOWN_ALPHA .03f
#define NEW_SOURCE_FPS_CAMERA_CROUCH_Z 24
#define NEW_SOURCE_FPS_CAMERA_WALK_Z 48
#define NEW_SOURCE_FPS_CAMERA_START_CHECK_Z 36
#define NEW_SOURCE_FPS_CAPSULE_CROUCH_HALF_HEIGHT 35
#define NEW_SOURCE_FPS_CAPSULE_WALK_HALF_HEIGHT 65
#define NEW_SOURCE_FPS_CAPSULE_WALK_RADIUS 25
#define NEW_SOURCE_FPS_WALK_SPEED 348
#define NEW_SOURCE_FPS_CROUCH_SPEED 88
void ANew_Source_FPS::CrouchTick()
{
	if(BlockedMovement) return;
	if(!bIsCrouch && CrouchCapsuleHalfHeight < NEW_SOURCE_FPS_CAPSULE_WALK_HALF_HEIGHT - 1)
	{
		const FVector Point = GetActorLocation() + FVector(0, 0, -CrouchCapsuleHalfHeight + 2*NEW_SOURCE_FPS_CAPSULE_WALK_HALF_HEIGHT - NEW_SOURCE_FPS_CAPSULE_WALK_RADIUS);
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		if(GetWorld()->SweepSingleByChannel(Hit, Point, Point, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(NEW_SOURCE_FPS_CAPSULE_WALK_RADIUS), Params)) return;
	}
	
	CrouchCameraZ = FMath::Lerp(CrouchCameraZ, bIsCrouch ? NEW_SOURCE_FPS_CAMERA_CROUCH_Z : NEW_SOURCE_FPS_CAMERA_WALK_Z, bIsCrouch ? NEW_SOURCE_FPS_CROUCH_DOWN_ALPHA : NEW_SOURCE_FPS_CROUCH_UP_ALPHA);
	CrouchCapsuleHalfHeight = FMath::Lerp(CrouchCapsuleHalfHeight, bIsCrouch ? NEW_SOURCE_FPS_CAPSULE_CROUCH_HALF_HEIGHT : NEW_SOURCE_FPS_CAPSULE_WALK_HALF_HEIGHT, bIsCrouch ? NEW_SOURCE_FPS_CROUCH_DOWN_ALPHA : NEW_SOURCE_FPS_CROUCH_UP_ALPHA);
	CrouchSpeed = FMath::Lerp(CrouchSpeed, bIsCrouch ? NEW_SOURCE_FPS_CROUCH_SPEED : NEW_SOURCE_FPS_WALK_SPEED, bIsCrouch ? NEW_SOURCE_FPS_CROUCH_DOWN_ALPHA : NEW_SOURCE_FPS_CROUCH_UP_ALPHA);
	
	CameraComponent->SetRelativeLocation(FVector(0, 0, CrouchCameraZ));
	FPS_CapsuleComponent->SetCapsuleHalfHeight(CrouchCapsuleHalfHeight);
	FPS_CharacterMovementComponent->MaxWalkSpeed = CrouchSpeed;
}

#define NEW_SOURCE_FPS_FOOT_DISTANCE 120
#define NEW_SOURCE_FPS_FOOT_SOUND_VOLUME .5f
#define NEW_SOURCE_FPS_JUMP_SOUND_VOLUME .5f
#define NEW_SOURCE_FPS_IDLE_SOUND_VOLUME .275f
#define NEW_SOURCE_FPS_FLOOR_SOUND_VOLUME .35f
void ANew_Source_FPS::FootSoundTick()
{
	if(BlockedMovement) return;
	if(SoundMotorIdle.IsEmpty() || SoundFootL.IsEmpty() || SoundFootR.IsEmpty() || SoundFloorWhite.IsEmpty() || SoundFloorBlack.IsEmpty()) return;
	
	/*
	if(FPS_CharacterMovementComponent->IsFalling() && !bWasInAir)
	{
		// Делаем вид, будто заиграло 2 звука сразу
		PS_AC_Foot->SetAudioCoeff(NEW_SOURCE_FPS_JUMP_SOUND_VOLUME);
		PS_AC_Motors->SetAudioCoeff(NEW_SOURCE_FPS_JUMP_SOUND_VOLUME);
		PS_AC_Foot->PlaySound(GetRandomSound(SoundFootL), GetFootPoint(GetActorLocation()));
		PS_AC_Motors->PlaySound(GetRandomSound(SoundFootR), GetFootPoint(GetActorLocation()));
		
		// Да, я использую не тот аудио-компонент. Но почему бы и нет ? =] Зачем нам хранить еще 1 PS_AC_Idle
		PS_AC_Floor_Material->SetAudioCoeff(NEW_SOURCE_FPS_IDLE_SOUND_VOLUME);
		PS_AC_Floor_Material->PlaySound(GetRandomSound(SoundMotorIdle), GetActorLocation());
		
		bWasInAir = true;
		return;
	}*/
    
	if(!FPS_CharacterMovementComponent->IsFalling() && bWasInAir) { bWasInAir = false; return; }
	
	/*
	if(FPS_CharacterMovementComponent->IsMovingOnGround())
	{
		FVector CurrentLocation = GetActorLocation();
		DistanceWalked += FVector::Dist2D(CurrentLocation, LastFootLocation);
		LastFootLocation = CurrentLocation;
		
		if(DistanceWalked < NEW_SOURCE_FPS_FOOT_DISTANCE) return;

		PS_AC_Foot->SetAudioCoeff(NEW_SOURCE_FPS_FOOT_SOUND_VOLUME);
		PS_AC_Foot->PlaySound(
			FootFlipLR ? GetRandomSound(SoundFootL) : GetRandomSound(SoundFootR),
			GetFootPoint(GetActorLocation()));

		LastFootLocation = CurrentLocation;
		DistanceWalked = 0.f;
		FootFlipLR = !FootFlipLR;
		if (UPrimitiveComponent* HitComp = FPS_CharacterMovementComponent->CurrentFloor.HitResult.GetComponent())
			if (UMaterialInterface* Material = HitComp->GetMaterial(0))
				if (UMaterialInstance* MaterialInstance = Cast<UMaterialInstance>(Material))
				{
					if(!MaterialInstance->Parent) return;
					PS_AC_Floor_Material->SetAudioCoeff(NEW_SOURCE_FPS_FLOOR_SOUND_VOLUME);
					if (MaterialInstance->Parent == WhiteMaterialParent) PS_AC_Floor_Material->PlaySound(GetRandomSound(SoundFloorWhite), GetFootPoint(GetActorLocation()));
					if (MaterialInstance->Parent == BlackMaterialParent) PS_AC_Floor_Material->PlaySound(GetRandomSound(SoundFloorBlack), GetFootPoint(GetActorLocation()));
				}
	}
	else DistanceWalked = 0.f;*/
}

void ANew_Source_FPS::KillPlayer()
{
	SolverGunLogic->SolverGun_Release();
	EnableMovement(false);
	SetCursorVisible(false);
	CameraComponent->SetRelativeLocation(FVector(0, 0, -CameraComponent->GetRelativeLocation().Z));
	
	//BP_UI_InGame->SetFadeState(true);
	//BP_UI_InGame->FadeTo(true, .5f, 1.f, [this](){ ULevelStreamSubsystem::Get(this)->AsyncRestartLevel(); });
	UserInterfaceSubsystem->UI_Fade->FadeTo(true, .5f, [this](){ ULevelStreamSubsystem::Get(this)->AsyncRestartLevel(); });
	//BP_UI_InGame->OnFadeDone.AddDynamic(this, &ANew_Source_FPS::RestartLevel);
}

void ANew_Source_FPS::UpdateStatesByWorld(AWorldSettingsActor* WorldSettingsActor)
{
	SetSolverGunEnabled(WorldSettingsActor->bSolverGunEnabled);
	SetFlashlightEnabled(WorldSettingsActor->bFlashlightEnabled);
}
	