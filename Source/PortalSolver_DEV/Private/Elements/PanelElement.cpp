// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/PanelElement.h"

#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"

APanelElement::APanelElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Panel = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Panel"));
	SetRootComponent(Panel);
	Panel->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/Panel/SkM_Panel.SkM_Panel"));
	Panel->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	Panel->SetDefaultCustomPrimitiveDataVector3(0, FVector(FLinearColor(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR)));
	
	PS_AU_Panel = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Panel"));
	PS_AU_Panel->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	PanelCollision = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PanelCollision"));
	PanelCollision->SetupAttachment(Panel, L"Bone_Panel");
	PanelCollision->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	PanelCollision->SetRelativeTransform(FTransform(FRotator(0, 0, 215), FVector(0.f, -0.45f, 0.f), FVector(.01f)));
	PanelCollision->SetVisibility(false);
	
	SoundOpen        = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Panel/SW_Panel_Open.SW_Panel_Open");
	SoundClose       = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Panel/SW_Panel_Close.SW_Panel_Close");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Panel/SA_Panel.SA_Panel");
}

void APanelElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if(Panel)
		Panel->SetMaterial(2, SurfaceMaterial ? SurfaceMaterial : PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Props/Panel/Materials/PL_SurfaceInvisible.PL_SurfaceInvisible"));
}

void APanelElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		switch(RegisterUtilities::GetBitsAs<EPanelElementAnimation, 8>(Registers[0], 0))
		{
		default: CachedAnimation = nullptr; break;
			
		case EPanelElementAnimation::Front:      CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Front.A_Panel_Front"); break;
		case EPanelElementAnimation::FrontFront: CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Front_Front.A_Panel_Front_Front"); break;
		case EPanelElementAnimation::FrontBack:  CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Front_Back.A_Panel_Front_Back"); break;
			
		case EPanelElementAnimation::Up:      CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Up.A_Panel_Up"); break;
		case EPanelElementAnimation::UpFront: CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Up_Front.A_Panel_Up_Front"); break;
		case EPanelElementAnimation::UpBack:  CachedAnimation = PortalSolverTemplates::LoadAsset<UAnimSequence>(L"/Game/Objects/Elements/Panel/A_Panel_Up_Back.A_Panel_Up_Back"); break;
		}

		UpdateState();
	}
	if((InIndexAsBit & 0b00000110) != 0) UpdateStateColor();
}

void APanelElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::BitsAs<EPanelElementAnimation, 8>(bToRegisters, Registers[0], 0, Animation);
	RegisterUtilities::FLinearColor                     (bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor                     (bToRegisters, Registers[2], 0, ColorDeactivated);
}

void APanelElement::UpdateState()
{
	UpdateStateColor();
	
	if(!CachedAnimation)
	{
		Panel->SetAnimation(nullptr);
		return;
	}
	
	PS_AU_Panel->PlaySound(State != 0 ? SoundOpen : SoundClose, GetActorLocation(), false, SoundAttenuation);
	float LastPosition = Panel->GetPosition();
	Panel->SetAnimation(CachedAnimation);
	Panel->SetPlayRate(State != 0 ? PANEL_ELEMENT_SPEED : -PANEL_ELEMENT_SPEED);
	Panel->SetPosition(LastPosition);
	Panel->Play(false);
}

void APanelElement::UpdateStateColor()
{
	Panel->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}
