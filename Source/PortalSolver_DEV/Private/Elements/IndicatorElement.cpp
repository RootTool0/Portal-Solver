// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/IndicatorElement.h"

#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"

AIndicatorElement::AIndicatorElement()
{
 	PrimaryActorTick.bCanEverTick = false;
	
	Indicator = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Indicator"));
	SetRootComponent(Indicator);
	
	Indicator->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Indicator/SM_Indicator.SM_Indicator"));
	
	Indicator->SetDefaultCustomPrimitiveDataVector3(0, FVector(ColorActivated));
	Indicator->SetDefaultCustomPrimitiveDataFloat(3, 0.f);
	Indicator->SetDefaultCustomPrimitiveDataVector3(4, FVector(ColorDeactivated));
	Indicator->SetDefaultCustomPrimitiveDataFloat(7, 0.f);
	Indicator->SetDefaultCustomPrimitiveDataFloat(8, -10.f);
	Indicator->SetDefaultCustomPrimitiveDataFloat(9, 1.f);
	
	// 0-2 - Color Activated
	//   3 - State
	// 4-6 - Color Deactivated
	//   7 - Timer Mode
	//   8 - Timer Start
	//   9 - Timer Speed
}

void AIndicatorElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		Indicator->SetCustomPrimitiveDataFloat(7, RegisterUtilities::GetBit(Registers[0], 0) ? 1.f : 0.f);
#if WITH_EDITOR
		Indicator->SetDefaultCustomPrimitiveDataFloat(7, RegisterUtilities::GetBit(Registers[0], 0) ? 1.f : 0.f);
#endif
		Indicator->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(RegisterUtilities::GetBit(Registers[0], 1) ? L"/Game/Objects/Elements/Indicator/SM_Indicator_Plane.SM_Indicator_Plane" : L"/Game/Objects/Elements/Indicator/SM_Indicator.SM_Indicator"));
	}
	
	if((InIndexAsBit & 0b00000010) != 0) Indicator->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[1], 0))));
	if((InIndexAsBit & 0b00000100) != 0) Indicator->SetCustomPrimitiveDataVector3(4, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[2], 0))));
}

void AIndicatorElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 0, bTimer);
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 1, bPlane);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void AIndicatorElement::SetState(int8 InState)
{
	State = InState;
	
	if(bTimer)
	{
		Indicator->SetCustomPrimitiveDataFloat(8, GetWorld()->GetTimeSeconds());
		Indicator->SetCustomPrimitiveDataFloat(9, 8.f / State);
	}
	else
		Indicator->SetCustomPrimitiveDataFloat(3, State ? 1.f : 0.f);
}
