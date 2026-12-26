// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/SolverButtonElement.h"

#include "PortalSolverMacros.h"
#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"

ASolverButtonElement::ASolverButtonElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	PS_AU_SolverButton = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_SolverButton"));
	PS_AU_SolverButton->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Indicator/SM_Indicator.SM_Indicator"));
	Root->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/SolverButton/M_SolverButton.M_SolverButton"));
	
	SoundPress       = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverButton/SW_SolverButton_Press.SW_SolverButton_Press");
	SoundRelease     = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverButton/SW_SolverButton_Release.SW_SolverButton_Release");
	SoundTick        = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/SolverButton/SW_SolverButton_Tick.SW_SolverButton_Tick");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/SolverButton/SA_SolverButton.SA_SolverButton");
	
	Root->SetRenderCustomDepth(true);
	UnhighlightObject();
	
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR));
	Root->SetDefaultCustomPrimitiveDataFloat(3, 0.f);
	Root->SetDefaultCustomPrimitiveDataVector3(4, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
	Root->SetDefaultCustomPrimitiveDataFloat(7, 0.f);
	Root->SetDefaultCustomPrimitiveDataFloat(8, -10.f);
	Root->SetDefaultCustomPrimitiveDataFloat(9, 1.f);
	
	// Material & Custom Data from: AIndicatorElement
}

void ASolverButtonElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		Root->SetCustomPrimitiveDataFloat(7, RegisterUtilities::GetBitsAs<ESolverButtonElementType, 2>(Registers[0], 0) == ESolverButtonElementType::Timer ? 1.f : 0.f);
		Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(RegisterUtilities::GetBit(Registers[0], 9) ? L"/Game/Objects/Elements/Indicator/SM_Indicator_Plane.SM_Indicator_Plane" : L"/Game/Objects/Elements/Indicator/SM_Indicator.SM_Indicator"));
		// Root->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/SolverButton/M_SolverButton.M_SolverButton"));
	}
	if((InIndexAsBit & 0b00000010) != 0) Root->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[1], 0))));
	if((InIndexAsBit & 0b00000100) != 0) Root->SetCustomPrimitiveDataVector3(4, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[2], 0))));
}

void ASolverButtonElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(bToRegisters)
		TimerSeconds = FMath::Min<uint8>(TimerSeconds, 127);
	
	RegisterUtilities::Bit                                (bToRegisters, Registers[0], 10, bCallbackPingGreen);
	RegisterUtilities::Bit                                (bToRegisters, Registers[0],  9, bPlane);
	RegisterUtilities::BitsAs<uint8, 7>                   (bToRegisters, Registers[0],  2, TimerSeconds);
	RegisterUtilities::BitsAs<ESolverButtonElementType, 2>(bToRegisters, Registers[0],  0, Type);
	RegisterUtilities::FLinearColor                       (bToRegisters, Registers[1],  0, ColorActivated  );
	RegisterUtilities::FLinearColor                       (bToRegisters, Registers[2],  0, ColorDeactivated);
}

void ASolverButtonElement::HighlightObject()
{
	Root->SetCustomDepthStencilValue(RegisterUtilities::GetBit(Registers[0], 10) ? 0b00001010 : 0b00001011);
}

void ASolverButtonElement::UnhighlightObject()
{
	Root->SetCustomDepthStencilValue(RegisterUtilities::GetBit(Registers[0], 10) ? 0b00000010 : 0b00000011);
}

void ASolverButtonElement::Click()
{
	if(bBlocked) return;
	
	switch(RegisterUtilities::GetBitsAs<ESolverButtonElementType, 2>(Registers[0], 0))
	{
	default:
	case ESolverButtonElementType::Switch:
		State = State == 0 ? 1 : 0;
		break;
	
	case ESolverButtonElementType::Click:
		{
			State = 1;
			FTimerHandle TimerHandleTemp;
			TWeakObjectPtr<ASolverButtonElement> WeakThis = this;
			GetWorld()->GetTimerManager().SetTimer(TimerHandleTemp, FTimerDelegate::CreateLambda([WeakThis]()
			{
				WeakThis->State = 0;
				WeakThis->OnElementChanged.Broadcast(0);
				WeakThis->Root->SetCustomPrimitiveDataFloat(3, 0.f);
			}), SOLVER_BUTTON_ELEMENT_CLICK_DELAY, false);
		}
		break;
	
	case ESolverButtonElementType::Timer:
		if(State > 0) GetWorldTimerManager().ClearTimer(TimerHandle);
		State = RegisterUtilities::GetBitsAs<uint8, 7>(Registers[0], 2);
		GetWorldTimerManager().SetTimer(TimerHandle, this, &ASolverButtonElement::OnTimer, 1.f, true);
		Root->SetCustomPrimitiveDataFloat(8, GetWorld()->GetTimeSeconds());
		Root->SetCustomPrimitiveDataFloat(9, 6.f / static_cast<float>(State));
		break;
	
	case ESolverButtonElementType::Once:
		State = 1;
		bBlocked = true;
		break;
	}
	
	UpdateState();
}

void ASolverButtonElement::OnTimer()
{
	--State;
	
	if(State > 0)
	{
		PS_AU_SolverButton->PlaySound(SoundTick, GetActorLocation(), false, SoundAttenuation);
		return;
	}
	
	State = 0;
	UpdateState();
	GetWorldTimerManager().ClearTimer(TimerHandle);
}

void ASolverButtonElement::UpdateState()
{
	PS_AU_SolverButton->PlaySound(State != 0 ? SoundPress : SoundRelease, GetActorLocation(), false, SoundAttenuation);
	Root->SetCustomPrimitiveDataFloat(3, State != 0 ? 1.f : 0.f);
	OnElementChanged.Broadcast(State);
}
