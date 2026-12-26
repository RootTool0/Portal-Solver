// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/StairsElement.h"

#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"

#define STAIRS_ELEMENT_ANIMATION_DURATION 4.166667f

AStairsElement::AStairsElement()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Stairs = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Stairs"));
	SetRootComponent(Stairs);
	
	UCX = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("UCX"));
	UCX->SetupAttachment(Stairs);
	
	Box = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Box"));
	Box->SetupAttachment(Stairs);

	PS_AU_Stairs = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Stairs"));
	PS_AU_Stairs->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	Stairs->SetRenderCustomDepth(true);
	Stairs->SetCustomDepthStencilValue(0b00000011);
	Stairs->SetAnimationMode(EAnimationMode::Type::AnimationSingleNode);
	Stairs->AnimationData.bSavedPlaying = false;
	Stairs->AnimationData.bSavedLooping = false;
	
	Stairs->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/Stairs/SkM_PanelStairs.SkM_PanelStairs"));
	UCX->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Props/Stairs/UCX_Stairs.UCX_Stairs"));
	Box->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Stairs/SM_Stairs_Box.SM_Stairs_Box"));
	
	Stairs->AnimationData.AnimToPlay = PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Objects/Elements/Stairs/AS_Open.AS_Open");
	
	SoundOpen        = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Stairs/SW_Stairs_Open.SW_Stairs_Open");
	SoundClose       = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Stairs/SW_Stairs_Close.SW_Stairs_Close");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Stairs/SA_Stairs.SA_Stairs");
	
	UCX->SetVisibility(false);
	Box->SetRelativeRotation(FRotator(0, 180, 0));
	UCX->SetRelativeTransform(FTransform(FRotator(0, 180, 0), FVector(0, 100, 0)));
}

void AStairsElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000011) != 0)
		Stairs->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}

void AStairsElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void AStairsElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if(!Stairs) return;
	UpdateRegister(0b00000011);
	Stairs->SetMaterial(0, SurfaceMaterial ? SurfaceMaterial : PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/Panel/Materials/Surfaces/White/PL_Surface_Wall_Small.PL_Surface_Wall_Small"));
}

void AStairsElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if(!Stairs->IsPlaying())
		SetActorTickEnabled(false);
	
	UCX->SetRelativeScale3D(FVector(1, 1, Stairs->GetPosition() / STAIRS_ELEMENT_ANIMATION_DURATION));
}

void AStairsElement::UpdateState()
{
	UpdateRegister(0b00000011);
	PS_AU_Stairs->PlaySound(State != 0 ? SoundOpen : SoundClose, GetActorLocation(), false, SoundAttenuation);
	Stairs->SetPlayRate(State != 0 ? 1.f : -1.f);
	Stairs->Play(false);
	SetActorTickEnabled(true);
}
