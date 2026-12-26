// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LampElement.h"

#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"

ALampElement::ALampElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Lamp/SM_Lamp.SM_Lamp"));
	Root->SetCustomPrimitiveDataVector3(0, FVector(ColorDeactivated));
}

void ALampElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void ALampElement::Update()
{
	Root->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
}
