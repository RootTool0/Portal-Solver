// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/DoorElement.h"

#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"
#include "Base/BaseCharacter.h"
#include "Elements/TriggerElement.h"
#include "Components/BoxComponent.h"

#define DOOR_ELEMENT_ANIMATION_SPEED 1.5f

ADoorElement::ADoorElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Door = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Door"));
	SetRootComponent(Door);
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetRelativeLocation(FVector(0, 0, 100));
	CollisionBox->SetBoxExtent(FVector(6.f, 100.f, 100.f));
	
	PS_AU_Door = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Door"));
	PS_AU_Door->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_Door->SetAudioCoeff(2.f);
	
	Shape = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shape"));
	Shape->SetupAttachment(RootComponent);
	
	Door->SetRenderCustomDepth(true);
	Door->SetCustomPrimitiveDataVector3(0,  FVector(ColorDeactivated));
	Door->SetAnimationMode(EAnimationMode::Type::AnimationSingleNode);
	Door->AnimationData.bSavedPlaying = false;
	Door->AnimationData.bSavedLooping = false;
	
	Shape->SetRelativeLocation(FVector(0, 0, 85));
	Shape->SetRelativeRotation(FRotator(-90, 0, 0));
	Shape->SetRelativeScale3D(FVector(1.7, 1.6, 0.5));
	Shape->SetVisibility(false);
	
	Door->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/Door/SkM_Door.SkM_Door"));
	Shape->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_O_Inner.SM_O_Inner"));
	
	Door->AnimationData.AnimToPlay = PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Objects/Elements/Door/AS_Door.AS_Door");
	
	SoundOpen = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Doors/SW_Door_Open.SW_Door_Open");
	SoundClose = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Doors/SW_Door_Close.SW_Door_Close");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Doors/SA_Door.SA_Door");
	
	Door->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
}

void ADoorElement::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADoorElement::BeginOverlap);
	CollisionBox->OnComponentEndOverlap  .AddDynamic(this, &ADoorElement::EndOverlap  );
	
	UpdateState();
}

void ADoorElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0) Door->SetCustomDepthStencilValue(RegisterUtilities::GetBit(Registers[0], 0) ? 0b00000010 : 0b00000011);
	if((InIndexAsBit & 0b00000110) != 0) UpdateStateColor();
}

void ADoorElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 0, bCallbackPingExitDoor);
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 1, bAutoClose);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void ADoorElement::HandleOverlap(bool bOverlapIn, AActor* OtherActor)
{
	bAutoClose = RegisterUtilities::GetBit(Registers[0], 1);
	if(!bAutoClose || !OtherActor || !OtherActor->IsA<ABaseCharacter>()) return;
	
	float Dot = FVector::DotProduct(GetActorForwardVector(), (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal());
	
	if(bOverlapIn)
		LastOverlapDotSign = (Dot >= 0.f) ? 1 : -1;
	else
	{
		int8 OverlapDotSign = (Dot >= 0.f) ? 1 : -1;
		if(OverlapDotSign != LastOverlapDotSign)
		{
			State = 0;
			UpdateState();
			OnElementChanged.Broadcast(0);
		}
        
		LastOverlapDotSign = 0;
	}
}

void ADoorElement::UpdateState()
{
	UpdateStateColor();
	CollisionBox->SetCollisionProfileName(State != 0 ? L"CP_Trigger" : L"BlockAllDynamic");
	// CollisionBox->SetCollisionEnabled(State != 0 ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
	PS_AU_Door->PlaySound(State != 0 ? SoundOpen : SoundClose, GetActorLocation(), false, SoundAttenuation);
	Door->SetPlayRate(State != 0 ? DOOR_ELEMENT_ANIMATION_SPEED : -DOOR_ELEMENT_ANIMATION_SPEED);
	Door->Play(false);
}

void ADoorElement::UpdateStateColor()
{
	Door->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}
