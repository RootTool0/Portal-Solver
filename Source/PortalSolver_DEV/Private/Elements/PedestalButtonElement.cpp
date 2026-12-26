// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/PedestalButtonElement.h"

#include "PortalSolverTemplates.h"
#include "Elements/IndicatorElement.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"

APedestalButtonElement::APedestalButtonElement()
{
 	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	PS_AU_Pedestal_Button = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Pedestal_Button"));
	
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/PedestalButton/SM_PedestalButton.SM_PedestalButton"));
	
	PS_AU_Pedestal_Button->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_Pedestal_Button->SetAudioCoeff(.7f);
	
	SoundPress = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/PedestalButton/SW_PedestalButton_Press.SW_PedestalButton_Press");
	SoundRelease = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/PedestalButton/SW_PedestalButton_Release.SW_PedestalButton_Release");
	SoundTick = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/PedestalButton/SW_PedestalButton_Tick.SW_PedestalButton_Tick");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/PedestalButton/SA_PedestalButton.SA_PedestalButton");
	
	Root->SetRenderCustomDepth(true);
	Root->SetCustomDepthStencilValue(0b00000011);
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
	Root->SetDefaultCustomPrimitiveDataFloat(5, 0.f);
	Root->SetDefaultCustomPrimitiveDataFloat(6, 0.f);
}

void APedestalButtonElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0) Root->SetCustomPrimitiveDataFloat(7, RegisterUtilities::GetBitsAs<EPedestalButtonElementType, 2>(Registers[0],  0) == EPedestalButtonElementType::Timer ? 1.f : 0.f);
	if((InIndexAsBit & 0b00000110) != 0) UpdateStateColor();
}

void APedestalButtonElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(bToRegisters)
		TimerSeconds = FMath::Min<uint8>(TimerSeconds, 127);
	
	RegisterUtilities::BitsAs<uint8, 7>                     (bToRegisters, Registers[0],  2, TimerSeconds);
	RegisterUtilities::BitsAs<EPedestalButtonElementType, 2>(bToRegisters, Registers[0],  0, Type);
	RegisterUtilities::FLinearColor                         (bToRegisters, Registers[1],  0, ColorActivated  );
	RegisterUtilities::FLinearColor                         (bToRegisters, Registers[2],  0, ColorDeactivated);
}

void APedestalButtonElement::Click()
{
	Type = RegisterUtilities::GetBitsAs<EPedestalButtonElementType, 2>(Registers[0], 0);
	if(bBlocked || (Type != EPedestalButtonElementType::Switch && State != 0)) return;
	
	switch(Type)
	{
	default:
	case EPedestalButtonElementType::Switch:
		State = State == 0 ? 1 : 0;
		UpdateState();
		break;
	
	case EPedestalButtonElementType::Click:
		{
			if(State == 0)
			{
				State = 1;
				UpdateState();
			}
			
			FTimerHandle TimerHandleTemp;
			TWeakObjectPtr<APedestalButtonElement> WeakThis = this;
			GetWorldTimerManager().SetTimer(TimerHandleTemp, [WeakThis]()
			{
				WeakThis->State = 0;
			}, PEDESTAL_BUTTON_ELEMENT_DELAY_TO_AVAILABLE, false);
			
			GetWorld()->GetTimerManager().SetTimer(TimerHandleTemp, [WeakThis]()
			{
				WeakThis->State = 0;
				WeakThis->UpdateState();
			}, PEDESTAL_BUTTON_ELEMENT_DELAY_CLICK, false);
		}
		break;
	
	case EPedestalButtonElementType::Timer:
		if(State > 0) GetWorldTimerManager().ClearTimer(TimerHandle);
		State = RegisterUtilities::GetBitsAs<uint8, 7>(Registers[0], 2);
		UpdateState();
		GetWorldTimerManager().SetTimer(TimerHandle, this, &APedestalButtonElement::OnTimer, 1.f, true);
		break;
	
	case EPedestalButtonElementType::Once:
		State = 1;
		UpdateState();
		bBlocked = true;
		break;
	}
}

void APedestalButtonElement::OnTimer()
{
	--State;
	
	if(State <= 0)
	{
		State = 0;
		UpdateState();
		GetWorldTimerManager().ClearTimer(TimerHandle);
		return;
	}
	
	PS_AU_Pedestal_Button->PlaySound(SoundTick, GetActorLocation(), false, SoundAttenuation);
}

void APedestalButtonElement::UpdateState()
{
	UpdateStateColor();
	Root->SetCustomPrimitiveDataFloat(5, GetWorld()->GetTimeSeconds());
	Root->SetCustomPrimitiveDataFloat(6, State ? 1.f : 0.f);
	
	PS_AU_Pedestal_Button->PlaySound(State != 0 ? SoundPress : SoundRelease, GetActorLocation(), false, SoundAttenuation);
	OnElementChanged.Broadcast(State);
}

void APedestalButtonElement::UpdateStateColor()
{
	Root->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}
