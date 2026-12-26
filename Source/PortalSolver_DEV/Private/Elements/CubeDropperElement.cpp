// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/CubeDropperElement.h"

#include "PortalSolverTemplates.h"
#include "Elements/WeightCubeElement.h"
#include "PS_AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Elements/LaserCubeElement.h"

#define CUBE_DROPPPER_ELEMENT_DOOR_DURATION 1.3f

ACubeDropperElement::ACubeDropperElement()
{
 	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<USkeletalMeshComponent>("Root");
	SetRootComponent(Root);
	
	CollisionRoot = CreateDefaultSubobject<UStaticMeshComponent>("CollisionRoot");
	CollisionRoot->SetupAttachment(Root);
	
	CollisionUp = CreateDefaultSubobject<UStaticMeshComponent>("CollisionUp");
	CollisionUp->SetupAttachment(Root);
	
	CollisionDown = CreateDefaultSubobject<UStaticMeshComponent>("CollisionDown");
	CollisionDown->SetupAttachment(Root);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>("Trigger");
	Trigger->SetupAttachment(Root);
	
	PS_AU_CubeDropper = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_CubeDropper"));
	
	Root->SetAnimationMode(EAnimationMode::Type::AnimationSingleNode);
	Root->AnimationData.bSavedLooping = false;
	Root->AnimationData.bSavedPlaying = false;
	Root->SetRenderCustomDepth(true);
	Root->SetCustomDepthStencilValue(0b00000011);
	
	CollisionRoot->SetVisibility(false);
	
	CollisionUp->SetVisibility(false);
	CollisionUp->SetRelativeLocation(FVector(0, 0, -100));
	
	CollisionDown->SetVisibility(false);
	CollisionDown->SetRelativeLocation(FVector(0, 0, -190));
	
	Trigger->SetBoxExtent(FVector(50, 50, 40));
	Trigger->SetRelativeLocation(FVector(0, 0, -150));
	
	PS_AU_CubeDropper->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	SoundOpen        = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/CubeDropper/SW_CubeDroppper_Open.SW_CubeDroppper_Open");
	SoundClose       = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/CubeDropper/SW_CubeDroppper_Close.SW_CubeDroppper_Close");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/CubeDropper/SA_CubeDropper.SA_CubeDropper");
	
	Root->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/CubeDropper/SkM_CubeDropper.SkM_CubeDropper"));
	CollisionRoot->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/CubeDropper/SM_UCX_CubeDropper.SM_UCX_CubeDropper"));
	CollisionUp->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	CollisionDown->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	
	Root->AnimationData.AnimToPlay = PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Objects/Elements/CubeDropper/AS_CubeDropper.AS_CubeDropper");
	
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
}

void ACubeDropperElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000110) != 0)
		Root->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}

void ACubeDropperElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::BitsAs<ECubeDropperElementType, 4>(bToRegisters, Registers[0], 0, CubeType);
	RegisterUtilities::Bit                               (bToRegisters, Registers[0], 4, bRespawnCube);
////RegisterUtilities::Bit                               (bToRegisters, Registers[0], 5, bDropCubeOnStart); - Editor only, I think
	RegisterUtilities::FLinearColor                      (bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor                      (bToRegisters, Registers[2], 0, ColorDeactivated);
}

void ACubeDropperElement::OnBindedCubeDestroyed()
{
	if(RegisterUtilities::GetBit(Registers[0], 4))
		SetState(1);
}

void ACubeDropperElement::BeginPlay()
{
	Super::BeginPlay();
	
	CubeInDroppper = SpawnCube();
	CollisionUp  ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CollisionDown->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	
	if(BindedActorCube) BindedCube = PortalSolverTemplates::GetInterfaceFromActor<ICubeElementInterface>(BindedActorCube);
	if(bDropCubeOnStart) BindedCube = SpawnCube(-200);
	if(BindedCube) BindedCube->BindedCubeDropper = this;
	
	Trigger->OnComponentEndOverlap.AddDynamic(this, &ACubeDropperElement::EndOverlap);
}

void ACubeDropperElement::SetState(int8 InState)
{
	if(InState == 0) return;
	if(State != 0) { bNeedRespawn = true; return; }
	
	State = 1;
	UpdateRegister(0b00000110);
	PS_AU_CubeDropper->PlaySound(SoundOpen, GetActorLocation(), false, SoundAttenuation);
	
	if(BindedCube)
	{
		BindedCube->BindedCubeDropper = nullptr;
		BindedCube->Destroy();
	}
	
	BindedCube = CubeInDroppper;
	
	BindedCube->BindedCubeDropper = this;
	TWeakObjectPtr<ACubeDropperElement> WeakThis = this;
	SetCubeDropperDoorState(true, [WeakThis]
	{
		if(!WeakThis.IsValid()) return;
		WeakThis->CollisionUp  ->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		WeakThis->CollisionDown->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		WeakThis->bTriggered = false;
	});
}

void ACubeDropperElement::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(bTriggered) return;
	if(!OtherActor || OtherActor == this || OtherActor != CubeInDroppper.GetObject()) return; // 122

	bTriggered = true;
	CubeInDroppper = nullptr;
	CollisionUp  ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CollisionDown->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PS_AU_CubeDropper->PlaySound(SoundClose, GetActorLocation(), false, SoundAttenuation);

	TWeakObjectPtr<ThisClass> WeakThis = this;
	SetCubeDropperDoorState(false, [WeakThis]
	{
		if(!WeakThis.IsValid()) return;
		WeakThis->State = 0;
		WeakThis->UpdateRegister(0b00000110);
		WeakThis->CubeInDroppper = WeakThis->SpawnCube();
		if(WeakThis->bNeedRespawn) { WeakThis->SetState(1); WeakThis->bNeedRespawn = false; }
	});
}

AActor* ACubeDropperElement::SpawnCube(int32 ZOffset)
{
	AActor* SpawnedCube;
	
	switch(RegisterUtilities::GetBitsAs<ECubeDropperElementType, 4>(Registers[0], 0))
	{
	default:
	case ECubeDropperElementType::WeightCube:
		SpawnedCube = GetWorld()->SpawnActor<AWeightCubeElement>(GetActorTransform().TransformPosition(FVector(0, 0, ZOffset)), GetActorRotation());
		break;

	case ECubeDropperElementType::LaserCube:
		SpawnedCube = GetWorld()->SpawnActor<ALaserCubeElement>(GetActorTransform().TransformPosition(FVector(0, 0, ZOffset)), GetActorRotation());
		break;
	}
	
	SpawnedCube->Tags = Tags;
	
	/*
	if(Tags.IsValidIndex(0))
		if(APortalSolverWorldSettings* PortalSolverWorldSettings = APortalSolverWorldSettings::Get(this))
			PortalSolverWorldSettings->AddActorToCullingRoom(APortalSolverWorldSettings::GetRoomIndexFromTag(Tags[0].ToString()), SpawnedCube);
			*/
	
	return SpawnedCube;
}

void ACubeDropperElement::SetCubeDropperDoorState(bool bToOpen, TFunction<void()> Callback)
{
	Root->SetPlayRate(bToOpen ? 1.f / CUBE_DROPPPER_ELEMENT_DOOR_DURATION : -1.f / CUBE_DROPPPER_ELEMENT_DOOR_DURATION);
	Root->Play(false);
	
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [Callback]()
	{
		Callback();
	}, CUBE_DROPPPER_ELEMENT_DOOR_DURATION, false);
}
