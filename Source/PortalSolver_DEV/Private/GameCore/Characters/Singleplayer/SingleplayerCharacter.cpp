// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"

#include "EngineUtils.h"
#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "Statics/SolverGunSpringArmStatics.h"
#include "Statics/SolverGunStatics.h"
#include "PS_AudioComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/MaterialBillboardComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SpotLightComponent.h"
#include "Elements/ExitElevatorElement.h"
#include "GameCore/PortalSolver.h"
#include "GameCore/PortalSolverWorldSettings.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Elements/LaserCubeElement.h"
#include "Elements/WeightCubeElement.h"
#include "Statics/FlashlightStatics.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"

#define SINGLEPLAYER_CHARACTER_CAMERA_CROUCH_Z 24
#define SINGLEPLAYER_CHARACTER_CAMERA_WALK_Z 48
#define SINGLEPLAYER_CHARACTER_CAMERA_START_CHECK_Z 36
#define SINGLEPLAYER_CHARACTER_CAPSULE_CROUCH_HALF_HEIGHT 35
#define SINGLEPLAYER_CHARACTER_CAPSULE_WALK_HALF_HEIGHT 59
#define SINGLEPLAYER_CHARACTER_CAPSULE_RADIUS 25
#define SINGLEPLAYER_CHARACTER_WALK_SPEED 348
#define SINGLEPLAYER_CHARACTER_CROUCH_SPEED 88
#define SINGLEPLAYER_CHARACTER_CROUCH_UP_ALPHA .1f
#define SINGLEPLAYER_CHARACTER_CROUCH_DOWN_ALPHA .05f

#define SINGLEPLAYER_CHARACTER_DRAW_DEBUG_CAPSULE        0
#define SINGLEPLAYER_CHARACTER_DRAW_DEBUG_CAMERA_DIR     0
#define SINGLEPLAYER_CHARACTER_DRAW_DEBUG_FLASHLIGHT_DIR 0

#define SINGLEPLAYER_CHARACTER_FOOT_DISTANCE 120
#define SINGLEPLAYER_CHARACTER_FOOT_SOUND_VOLUME .5f
#define SINGLEPLAYER_CHARACTER_JUMP_SOUND_VOLUME .5f
#define SINGLEPLAYER_CHARACTER_IDLE_SOUND_VOLUME .275f
#define SINGLEPLAYER_CHARACTER_FLOOR_SOUND_VOLUME .35f

#define SINGLEPLAYER_CHARACTER_FLY_SPEED_FOR_AUDIO 2400
#define SINGLEPLAYER_CHARACTER_FLY_AUDIO_POW 2
#define SINGLEPLAYER_CHARACTER_FLY_MAX_AUDIO_COEFF 1.3f

ASingleplayerCharacter::ASingleplayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(L"CameraComponent");
	CameraComponent->SetupAttachment(RootComponent);
	
	TriggerSphereComponent = CreateDefaultSubobject<USphereComponent>(L"TriggerSphereComponent");
	TriggerSphereComponent->SetupAttachment(RootComponent);
	
	PhysicsHandleComponent = CreateDefaultSubobject<UPhysicsHandleComponent>(L"PhysicsHandleComponent");
	
	SkM_SolverGun = CreateDefaultSubobject<USkeletalMeshComponent>(L"SkM_SolverGun");
	SkM_SolverGun->SetupAttachment(CameraComponent);
	
	MBC_BlackHole = CreateDefaultSubobject<UMaterialBillboardComponent>(L"MBC_BlackHole");
	MBC_BlackHole->SetupAttachment(SkM_SolverGun, L"blackhole_end");
	
	FlashlightSpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(L"FlashlightSpringArmComponent");
	FlashlightSpringArmComponent->SetupAttachment(CameraComponent);
	
	SM_Flashlight = CreateDefaultSubobject<UStaticMeshComponent>(L"SM_Flashlight");
	SM_Flashlight->SetupAttachment(FlashlightSpringArmComponent);
	SM_Flashlight->SetRenderCustomDepth(true);
	
	SM_FlashlightSolverPlane = CreateDefaultSubobject<UStaticMeshComponent>(L"SM_FlashlightSolverPlane");
	SM_FlashlightSolverPlane->SetupAttachment(SM_Flashlight);
	SM_FlashlightSolverPlane->SetRenderCustomDepth(true);
	
	SLC_Flashlight = CreateDefaultSubobject<USpotLightComponent>(L"SLC_Flashlight");
	SLC_Flashlight->SetupAttachment(SM_Flashlight);
	
	PS_AC_Foot           = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Foot");
	PS_AC_Motors         = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Motors");
	PS_AC_Floor_Material = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Material");
	PS_AC_SolverGun      = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_SolverGun");
	PS_AC_SolverGunLoop  = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_SolverGunLoop");
	PS_AC_Fly            = CreateDefaultSubobject<UPS_AudioComponent>(L"PS_AC_Fly");

	CameraComponent->SetRelativeTransform(FTransform(FRotator(0, 0, 0), FVector(0, 0, 59), FVector(0.1)));
	CameraComponent->SetFieldOfView(100.f);
	CameraComponent->bUsePawnControlRotation = true;
	
	TriggerSphereComponent->SetRelativeLocation(FVector(0, 0, -36));
	TriggerSphereComponent->SetSphereRadius(35.f);
	
	SkM_SolverGun->SetAnimationMode(EAnimationMode::Type::AnimationBlueprint);
	SkM_SolverGun->SetRenderCustomDepth(true);
	SkM_SolverGun->SetCastShadow(false);
	SkM_SolverGun->SetLightingChannels(true, false, false);
	SkM_SolverGun->SetRelativeTransform(
		FTransform(
			FRotator(-3.850543f, -89.696782f, -2.406065f),
			FVector(87.372652f, 61.716178f, -48.628418f), 
			FVector(1.0f, 1.0f, 1.0f)
		)
	);
	SkM_SolverGun->SetCustomPrimitiveDataFloat(32, 1.f); // Absolute Solver hotfix
	
	FlashlightSpringArmComponent->SetRelativeTransform(FTransform(FRotator(-10, -180, 0), FVector(-3, 17, 13)));
	FlashlightSpringArmComponent->TargetArmLength = 80.f;
	FlashlightSpringArmComponent->bEnableCameraRotationLag = true;
	FlashlightSpringArmComponent->CameraRotationLagSpeed = 12.f;
	
	SM_FlashlightSolverPlane->SetRelativeTransform(FTransform(FRotator(-90, 0, 0), FVector(-27, 0, 0), FVector(1.7)));
	SM_FlashlightSolverPlane->SetCastShadow(false);
	
	SLC_Flashlight->SetVisibility(false);
	SLC_Flashlight->SetRelativeLocation(FVector(130, 0, 0));
	SLC_Flashlight->SetIntensityUnits(ELightUnits::Candelas);
	SLC_Flashlight->SetIntensity(3.f);
	SLC_Flashlight->SetAttenuationRadius(1200.f);
	SLC_Flashlight->SetInnerConeAngle(15.f);
	SLC_Flashlight->SetOuterConeAngle(30.f);
	SLC_Flashlight->SetSourceRadius(8.f);
	SLC_Flashlight->SetDiffuseScale(0.1f);
	SLC_Flashlight->SetUseInverseSquaredFalloff(false);
	SLC_Flashlight->SetLightFalloffExponent(16);
	
	SkM_SolverGun->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Weapons/SolverHand/SkM_SolverHand.SkM_SolverHand"));
	SkM_SolverGun->SetAnimInstanceClass(LoadObject<UClass>(nullptr, TEXT("AnimBlueprint'/Game/Objects/Weapons/SolverHand/ABP_SolverHand.ABP_SolverHand_C'")));
	
	MBC_BlackHole->AddElement(PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/BlackHole/M_BlackHole.M_BlackHole"), nullptr, false, .35f, .35f, nullptr);
	
	SM_Flashlight->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Flashlight/SM_Flashlight.SM_Flashlight"));
	
	SM_FlashlightSolverPlane->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	SM_FlashlightSolverPlane->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/AbsoluteSolver/Materials/M_AbsoluteSolver_Translate.M_AbsoluteSolver_Translate"));
	
	SLC_Flashlight->SetIESTexture(PortalSolverTemplates::LoadAsset<UTextureLightProfile>(L"/Engine/EngineLightProfiles/Complex_IES.Complex_IES"));
	
	GetCapsuleComponent()->SetCapsuleHalfHeight(SINGLEPLAYER_CHARACTER_CAPSULE_WALK_HALF_HEIGHT);
	GetCapsuleComponent()->SetCapsuleRadius(SINGLEPLAYER_CHARACTER_CAPSULE_RADIUS);
	
	GetCharacterMovement()->MaxAcceleration = 1500;
	GetCharacterMovement()->BrakingFriction = 5;
	GetCharacterMovement()->SetWalkableFloorAngle(45);
	GetCharacterMovement()->GroundFriction = 6;
	GetCharacterMovement()->MaxWalkSpeed = 12;
	GetCharacterMovement()->MaxWalkSpeed = 600;
	GetCharacterMovement()->AirControl = 0.2;
	GetCharacterMovement()->bImpartBaseVelocityX = false;
	GetCharacterMovement()->bImpartBaseVelocityY = false;
	GetCharacterMovement()->bImpartBaseVelocityZ = false;
	GetCharacterMovement()->bImpartBaseAngularVelocity = false;
	GetCharacterMovement()->bTouchForceScaledToMass = false;
	GetCharacterMovement()->bScalePushForceToVelocity = false;
	GetCharacterMovement()->StandingDownwardForceScale = 0;
	GetCharacterMovement()->PushForceFactor = 127500;
	GetCharacterMovement()->PushForcePointZOffsetFactor = 0;
	GetCharacterMovement()->TouchForceFactor = 0;
	GetCharacterMovement()->MinTouchForce = 0;
	GetCharacterMovement()->MaxTouchForce = 0;
	GetCharacterMovement()->RepulsionForce = 0;
	
	PortalSolverTemplates::LoadAssets<USoundWave>(SoundsMotorIdle, {
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_01.SW_FootIdle_01",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_02.SW_FootIdle_02",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_03.SW_FootIdle_03",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_04.SW_FootIdle_04",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_05.SW_FootIdle_05",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_06.SW_FootIdle_06",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_07.SW_FootIdle_07",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_08.SW_FootIdle_08",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_09.SW_FootIdle_09",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_10.SW_FootIdle_10",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_11.SW_FootIdle_11",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_12.SW_FootIdle_12",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_13.SW_FootIdle_13",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_14.SW_FootIdle_14",
		L"/Game/SFX/Krystel/SoundsFootIdle/SW_FootIdle_15.SW_FootIdle_15"
	});
	
	PortalSolverTemplates::LoadAssets<USoundWave>(SoundsFootL, {
		L"/Game/SFX/Krystel/SoundsFootL/SW_FootL_01.SW_FootL_01",
		L"/Game/SFX/Krystel/SoundsFootL/SW_FootL_02.SW_FootL_02",
		L"/Game/SFX/Krystel/SoundsFootL/SW_FootL_03.SW_FootL_03",
		L"/Game/SFX/Krystel/SoundsFootL/SW_FootL_04.SW_FootL_04"
	});
	PortalSolverTemplates::LoadAssets<USoundWave>(SoundsFootR, {
		L"/Game/SFX/Krystel/SoundsFootR/SW_FootR_01.SW_FootR_01",
		L"/Game/SFX/Krystel/SoundsFootR/SW_FootR_02.SW_FootR_02",
		L"/Game/SFX/Krystel/SoundsFootR/SW_FootR_03.SW_FootR_03",
		L"/Game/SFX/Krystel/SoundsFootR/SW_FootR_04.SW_FootR_04"
	});
	PortalSolverTemplates::LoadAssets<USoundWave>(SoundsFloorWhite, {
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_01.SW_FootWhite_01",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_02.SW_FootWhite_02",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_03.SW_FootWhite_03",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_04.SW_FootWhite_04",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_05.SW_FootWhite_05",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_06.SW_FootWhite_06",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_07.SW_FootWhite_07",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_08.SW_FootWhite_08",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_09.SW_FootWhite_09",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_10.SW_FootWhite_10",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_11.SW_FootWhite_11",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_12.SW_FootWhite_12",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_13.SW_FootWhite_13",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_14.SW_FootWhite_14",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_15.SW_FootWhite_15",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_16.SW_FootWhite_16",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_17.SW_FootWhite_17",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_18.SW_FootWhite_18",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_19.SW_FootWhite_19",
		L"/Game/SFX/Krystel/SoundsFootWhite/SW_FootWhite_20.SW_FootWhite_20"
	});
	PortalSolverTemplates::LoadAssets<USoundWave>(SoundsFloorBlack, {
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_01.SW_FootBlack_01",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_02.SW_FootBlack_02",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_03.SW_FootBlack_03",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_04.SW_FootBlack_04",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_05.SW_FootBlack_05",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_06.SW_FootBlack_06",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_07.SW_FootBlack_07",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_08.SW_FootBlack_08",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_09.SW_FootBlack_09",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_10.SW_FootBlack_10",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_11.SW_FootBlack_11",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_12.SW_FootBlack_12",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_13.SW_FootBlack_13",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_14.SW_FootBlack_14",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_15.SW_FootBlack_15",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_16.SW_FootBlack_16",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_17.SW_FootBlack_17",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_18.SW_FootBlack_18",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_19.SW_FootBlack_19",
		L"/Game/SFX/Krystel/SoundsFootBlack/SW_FootBlack_20.SW_FootBlack_20"
	});
	
	SoundFly = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Krystel/SW_Fly.SW_Fly");
	
	WhiteMaterialParent = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Materials/Wall/M_Universal_White.M_Universal_White");
	BlackMaterialParent = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Materials/Wall/M_Universal_Black.M_Universal_Black");
}

void ASingleplayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	do
	{
#if WITH_EDITOR
		if(APortalSolverWorldSettings::Get(GetWorld())->bIgnoreStartElevator) break;
#endif
		
		UPortalSolver::PlayerController->SetControlRotation(FRotator(0.f, GetActorRotation().Yaw, 0.f));
	}
	while(false);
	
	TriggerSphereComponent->SetCollisionProfileName(L"CP_CharacterTriggerSphere");
	SM_Flashlight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SM_FlashlightSolverPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	PS_AC_Foot->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Motors->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Floor_Material->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_SolverGun->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_SolverGunLoop->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AC_Fly->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	FSolverGunSpringArmStatics::Initialize(this);
	FFlashlightStatics::InitializeToWorld(this);
	FSolverGunStatics::InitializeToWorld(this);
	FSolverGunStatics::SetEnabled(APortalSolverWorldSettings::Get(GetWorld())->bSolverGunEnabled);
	
	UPortalSolver::PlayerController->SetInputMode(FInputModeGameOnly());
	UPortalSolver::PlayerController->SetShowMouseCursor(false);
	UPortalSolver::PlayerController->SetPause(false);
	
	// bJumpEnabled = true;
	LastFootLocation = GetActorLocation();
	
#if !UE_BUILD_SHIPPING
	bCheatsEnabled = true;
#endif
}

void ASingleplayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	FootSoundTick();
	CrouchTick();
	FlyTick();
	
	FSolverGunStatics::Tick(DeltaTime);
	FFlashlightStatics::Tick(DeltaTime);
	FSolverGunSpringArmStatics::Tick(this, DeltaTime);
	
#if SINGLEPLAYER_CHARACTER_DRAW_DEBUG_CAPSULE
	DrawDebugCapsule(GetWorld(), GetActorLocation(), FPS_CapsuleComponent->GetScaledCapsuleHalfHeight(), FPS_CapsuleComponent->GetScaledCapsuleRadius(), FPS_CapsuleComponent->GetComponentQuat(), FColor::White);
#endif

#if SINGLEPLAYER_CHARACTER_DRAW_DEBUG_CAMERA_DIR
	DrawDebugLine(GetWorld(), 
		FirstPersonCameraComponent->GetComponentLocation(),
		 FirstPersonCameraComponent->GetComponentLocation() + FirstPersonCameraComponent->GetForwardVector() * 100,
		FColor::Red);
#endif

#if SINGLEPLAYER_CHARACTER_DRAW_DEBUG_FLASHLIGHT_DIR
	DrawDebugLine(GetWorld(),
		PortalSolve->GetComponentLocation(),
		FlashlightArm->GetComponentLocation() - FlashlightArm->GetForwardVector() * FlashlightArm->TargetArmLength, FColor::Red);
#endif
	
	if(bCheatsEnabled)
	{
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::One))
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Spawn AWeightCubeElement");
		
			GetWorld()->SpawnActor<AWeightCubeElement>(CameraComponent->GetComponentTransform().TransformPosition(FVector(100, 0, 0)), FRotator::ZeroRotator);
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Two))
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Spawn ALaserCubeElement");
		
			GetWorld()->SpawnActor<ALaserCubeElement>(CameraComponent->GetComponentTransform().TransformPosition(FVector(100, 0, 0)), FRotator::ZeroRotator);
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Three))
		{
			if(bCheatsNoclip) return;
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Noclip: ON");
	
			GetCharacterMovement()->SetMovementMode(MOVE_Flying);
			SetActorEnableCollision(false);
			bCheatsNoclip = true;
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Four))
		{
			if(!bCheatsNoclip) return;
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Noclip: OFF");
		
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			SetActorEnableCollision(true);
			bCheatsNoclip = false;
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Five))
		{
			if(TActorIterator<AExitElevatorElement> It(GPortalSolver->GetWorld()); It)
			{
				if(AExitElevatorElement* ExitElevatorElement = *It)
				{
					ExitElevatorElement->SetState(1);
					SetActorLocation(ExitElevatorElement->GetActorLocation());
					Controller->SetControlRotation(ExitElevatorElement->GetActorRotation() + FRotator(0, 180, 0));
					FPortalSolverUtilities::SetActorVisibility(ExitElevatorElement, true);
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Teleport to End Elevator");
				}
			}
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Six))
		{
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			
			if(GetWorld()->LineTraceSingleByChannel(Hit, CameraComponent->GetComponentLocation(), CameraComponent->GetComponentLocation() + CameraComponent->GetForwardVector() * 500.f, ECC_WorldStatic, Params))
				if(ABaseElement* BaseElement = Cast<ABaseElement>(Hit.GetActor()))
				{
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Set Element: 0");
					BaseElement->SetState(0);
				}
		}
		
		if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Seven))
		{
			FHitResult Hit;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			
			if(GetWorld()->LineTraceSingleByChannel(Hit, CameraComponent->GetComponentLocation(), CameraComponent->GetComponentLocation() + CameraComponent->GetForwardVector() * 500.f, ECC_WorldStatic, Params))
				if(ABaseElement* BaseElement = Cast<ABaseElement>(Hit.GetActor()))
				{
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Set Element: 1");
					BaseElement->SetState(1);
				}
		}
	}
}

#pragma region Other Ticks

void ASingleplayerCharacter::FootSoundTick()
{
	if(bMovementBlocked) return;
	if(SoundsMotorIdle.IsEmpty() || SoundsFootL.IsEmpty() || SoundsFootR.IsEmpty() || SoundsFloorWhite.IsEmpty() || SoundsFloorBlack.IsEmpty()) return;

	FVector ActorLocation = GetActorLocation();
	FVector FootLocation = ActorLocation - FVector(0.f, 0.f, 1.02f);
	
	if(GetCharacterMovement()->IsFalling() && !bWasInAir)
	{
		FalledOnFloor(FootLocation);
		bWasInAir = true;
		return;
	}
    
	if(!GetCharacterMovement()->IsFalling() && bWasInAir)
	{
		bWasInAir = false;
		return;
	}
	
	if(GetCharacterMovement()->IsMovingOnGround())
	{
		DistanceWalked += FVector::Dist2D(ActorLocation, LastFootLocation);
		LastFootLocation = ActorLocation;
		
		if(DistanceWalked < SINGLEPLAYER_CHARACTER_FOOT_DISTANCE) return;

		PS_AC_Foot->SetAudioCoeff(SINGLEPLAYER_CHARACTER_FOOT_SOUND_VOLUME);
		PS_AC_Foot->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(bFootFlipLR ? SoundsFootL : SoundsFootR), FootLocation);
		
		LastFootLocation = ActorLocation;
		DistanceWalked = 0.f;
		bFootFlipLR = !bFootFlipLR;
		HitFloor(PS_AC_Floor_Material, FootLocation, SINGLEPLAYER_CHARACTER_FLOOR_SOUND_VOLUME);
	}
	else DistanceWalked = 0.f;
}

void ASingleplayerCharacter::CrouchTick()
{
	if(bMovementBlocked) return;
	if(!bCrouch && CrouchCapsuleHalfHeight < SINGLEPLAYER_CHARACTER_CAPSULE_WALK_HALF_HEIGHT - 1)
	{
		const FVector Point = GetActorLocation() + FVector(0, 0, -CrouchCapsuleHalfHeight + 2*SINGLEPLAYER_CHARACTER_CAPSULE_WALK_HALF_HEIGHT - SINGLEPLAYER_CHARACTER_CAPSULE_RADIUS);
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		if(GetWorld()->SweepSingleByChannel(Hit, Point, Point, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(SINGLEPLAYER_CHARACTER_CAPSULE_RADIUS), Params)) return;
	}
	
	CrouchCameraZ = FMath::Lerp(CrouchCameraZ, bCrouch ? SINGLEPLAYER_CHARACTER_CAMERA_CROUCH_Z : SINGLEPLAYER_CHARACTER_CAMERA_WALK_Z, bCrouch ? SINGLEPLAYER_CHARACTER_CROUCH_DOWN_ALPHA : SINGLEPLAYER_CHARACTER_CROUCH_UP_ALPHA);
	CrouchCapsuleHalfHeight = FMath::Lerp(CrouchCapsuleHalfHeight, bCrouch ? SINGLEPLAYER_CHARACTER_CAPSULE_CROUCH_HALF_HEIGHT : SINGLEPLAYER_CHARACTER_CAPSULE_WALK_HALF_HEIGHT, bCrouch ? SINGLEPLAYER_CHARACTER_CROUCH_DOWN_ALPHA : SINGLEPLAYER_CHARACTER_CROUCH_UP_ALPHA);
	CrouchSpeed = FMath::Lerp(CrouchSpeed, bCrouch ? SINGLEPLAYER_CHARACTER_CROUCH_SPEED : SINGLEPLAYER_CHARACTER_WALK_SPEED, bCrouch ? SINGLEPLAYER_CHARACTER_CROUCH_DOWN_ALPHA : SINGLEPLAYER_CHARACTER_CROUCH_UP_ALPHA);
	
	CameraComponent->SetRelativeLocation(FVector(0, 0, CrouchCameraZ));
	GetCapsuleComponent()->SetCapsuleHalfHeight(CrouchCapsuleHalfHeight);
	GetCharacterMovement()->MaxWalkSpeed = CrouchSpeed;
}

void ASingleplayerCharacter::FlyTick()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::SanitizeFloat(GetVelocity().Size()));

	/*
	float CurrentVelocity = GetVelocity().Size();
	if(bLastModeIsFly)
	{
		if(GetMovementComponent()->IsFalling())
		{
			float Coeff = FMath::Clamp((CurrentVelocity - SINGLEPLAYER_CHARACTER_MIN_FLY_SPEED_FOR_AUDIO) / SINGLEPLAYER_CHARACTER_MAX_FLY_SPEED_FOR_AUDIO, 0.f, 1.f) + 1;
			// float Coeff = FMath::GetMappedRangeValueClamped(FFloatRange(SINGLEPLAYER_CHARACTER_MIN_FLY_SPEED_FOR_AUDIO, SINGLEPLAYER_CHARACTER_MAX_FLY_SPEED_FOR_AUDIO), FFloatRange(1.f, 0.f), CurrentVelocity);

			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"Flying... %.2f", Coeff));
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Falled!");
			bLastModeIsFly = false;
		}
		return;
	}
	
	if(CurrentVelocity >= SINGLEPLAYER_CHARACTER_MIN_FLY_SPEED_FOR_AUDIO) bLastModeIsFly = true;
	*/

	if(bLastModeIsFly)
	{
		if(GetMovementComponent()->IsFalling())
		{
			float Coeff = FMath::Pow(GetVelocity().Size() / SINGLEPLAYER_CHARACTER_FLY_SPEED_FOR_AUDIO, SINGLEPLAYER_CHARACTER_FLY_AUDIO_POW);
			if(Coeff > SINGLEPLAYER_CHARACTER_FLY_MAX_AUDIO_COEFF) Coeff = SINGLEPLAYER_CHARACTER_FLY_MAX_AUDIO_COEFF;
			if(Coeff > MaxFlySoundCoeff) MaxFlySoundCoeff = Coeff;
			PS_AC_Fly->SetAudioCoeff(Coeff);
			PS_AC_Fly->PlaySound2D(SoundFly, true, false);
	
			// GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"Flying... %.2f", Coeff));
		}
		else
		{
			FVector ActorLocation = GetActorLocation();
			FalledOnFloor(ActorLocation);
			HitFloor(PS_AC_Fly, ActorLocation, MaxFlySoundCoeff * 6);
			
			// GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(L"Falled! %.2f", MaxFlySoundCoeff));
			
			bLastModeIsFly = false;
			MaxFlySoundCoeff = 0.f;
		}
		
		return;
	}
	
	if(GetMovementComponent()->IsFalling()) bLastModeIsFly = true;
}

void ASingleplayerCharacter::HitFloor(UPS_AudioComponent* PS_AudioComponent, FVector FootLocation, float AudioCoeff)
{
	if (UPrimitiveComponent* HitComp = GetCharacterMovement()->CurrentFloor.HitResult.GetComponent())
		if (UMaterialInterface* Material = HitComp->GetMaterial(0))
			if (UMaterialInstance* MaterialInstance = Cast<UMaterialInstance>(Material))
			{
				if(!MaterialInstance->Parent) return;
				PS_AudioComponent->SetAudioCoeff(AudioCoeff);
				
				if(MaterialInstance->Parent == WhiteMaterialParent) { PS_AudioComponent->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(SoundsFloorWhite), FootLocation); return; }
				if(MaterialInstance->Parent == BlackMaterialParent) { PS_AudioComponent->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(SoundsFloorBlack), FootLocation); return; }

				return;
			}
	
	PS_AudioComponent->Stop();
}

void ASingleplayerCharacter::FalledOnFloor(FVector FootLocation)
{
	// Делаем вид, будто заиграло 2 звука сразу
	PS_AC_Foot  ->SetAudioCoeff(SINGLEPLAYER_CHARACTER_JUMP_SOUND_VOLUME);
	PS_AC_Motors->SetAudioCoeff(SINGLEPLAYER_CHARACTER_JUMP_SOUND_VOLUME);
	PS_AC_Foot  ->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(SoundsFootL), FootLocation);
	PS_AC_Motors->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(SoundsFootR), FootLocation);
	
	// Да, я использую не тот аудио-компонент. Но почему бы и нет ? =] Зачем нам хранить еще 1 PS_AC_Idle
	PS_AC_Floor_Material->SetAudioCoeff(SINGLEPLAYER_CHARACTER_IDLE_SOUND_VOLUME);
	PS_AC_Floor_Material->PlaySound(PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(SoundsMotorIdle), GetActorLocation());
}

#pragma endregion

void ASingleplayerCharacter::SpawnPlayer()
{
	FSolverGunStatics::PowerOn();
	SetMovementEnabled(true);
	SetCursorVisible(true);
	CameraComponent->SetRelativeLocation(FVector(0, 0, SINGLEPLAYER_CHARACTER_CAMERA_WALK_Z));
}

void ASingleplayerCharacter::KillPlayer(bool bRestartLevel)
{
	FSolverGunStatics::Release(false);
	FSolverGunStatics::PowerOff();
	SetMovementEnabled(false);
	SetCursorVisible(false);
	CameraComponent->SetRelativeLocation(FVector(0, 0, -SINGLEPLAYER_CHARACTER_CAMERA_WALK_Z));
	if(bRestartLevel) FLevelLoaderStatics::RestartLevel();
}

void ASingleplayerCharacter::SetMovementEnabled(bool bEnable)
{
	bMovementBlocked = !bEnable;
	FUserInterfaceStatics::bAllowPauseMenu = bEnable;
	UPortalSolver::PlayerController->SetIgnoreMoveInput(bMovementBlocked);
	
	if(bEnable) GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	else
	{
		GetCharacterMovement()->StopMovementImmediately();
		FUserInterfaceStatics::HidePauseMenu();
	}
}
