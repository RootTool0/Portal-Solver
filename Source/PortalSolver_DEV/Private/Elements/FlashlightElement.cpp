// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/FlashlightElement.h"

#include "PortalSolverTemplates.h"

AFlashlightElement::AFlashlightElement()
{
 	PrimaryActorTick.bCanEverTick = false;
	
	Flashlight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Flashlight"));
	SetRootComponent(Flashlight);

	Flashlight->SetWorldScale3D(FVector(.12f));
	Flashlight->SetRenderCustomDepth(true);
	Flashlight->SetCustomDepthStencilValue(0b00000011);
	
	Flashlight->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Flashlight/SM_Flashlight.SM_Flashlight"));
}

void AFlashlightElement::BeginPlay()
{
	Super::BeginPlay();
	
	Flashlight->SetSimulatePhysics(true);
	Flashlight->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Flashlight->SetMassOverrideInKg(NAME_None, 100.f);
	Flashlight->SetCollisionProfileName(TEXT("GrabbingObjects"));
}
