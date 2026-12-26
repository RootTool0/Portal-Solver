// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/SolverGunPedestalElement.h"

#include "PortalSolverTemplates.h"

ASolverGunPedestalElement::ASolverGunPedestalElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SolverGunPedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SolverGunPedestal"));
	SetRootComponent(SolverGunPedestal);
	
	SolverGun = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SolverGun"));
	SolverGun->SetupAttachment(SolverGunPedestal);
	SolverGun->SetRelativeTransform(FTransform(FRotator::ZeroRotator, FVector(-0.159987f, 0.538133f, 90.275698f), FVector(0.27)));
	
	SolverGunPedestal->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/SolverGunPedestal/SM_SolverGunPedestal.SM_SolverGunPedestal"));
	SolverGun        ->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Weapons/SolverHand/SM_SolverHand.SM_SolverHand"));
}

void ASolverGunPedestalElement::GrabSolverGun()
{
	if(State == 0) return;
	
	SolverGun->SetVisibility(false);
	State = 0;
	OnElementChanged.Broadcast(1);
}

void ASolverGunPedestalElement::SetState(int8 InState)
{
	State = InState;
	SolverGun->SetVisibility(State != 0);
}
