// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "BlackHoleActor.h"

#include "PortalSolverTemplates.h"
#include "Components/MaterialBillboardComponent.h"

ABlackHoleActor::ABlackHoleActor()
{
	MBC_BlackHole = CreateDefaultSubobject<UMaterialBillboardComponent>(L"MBC_BlackHole");
	SetRootComponent(MBC_BlackHole);
	MBC_BlackHole->AddElement(PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/BlackHole/M_BlackHole.M_BlackHole"), nullptr, false, 1.f, 1.f, nullptr);
}
