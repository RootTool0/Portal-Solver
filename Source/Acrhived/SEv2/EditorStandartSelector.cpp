#include "EditorStandartSelector.h"

#include "PortalSolverUtilities.h"

AEditorStandartSelector::AEditorStandartSelector()
{
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	SetRootComponent(StaticMeshComponent);
	
	if(UStaticMesh* Plane = PortalSolverUtilities::LoadAsset<UStaticMesh>(L"/Engine/BasicShapes/Plane.Plane"))
		StaticMeshComponent->SetStaticMesh(Plane);
	
	if(UMaterial* Material = PortalSolverUtilities::LoadAsset<UMaterial>(L"/Game/M_123.M_123"))
		StaticMeshComponent->SetMaterial(0, Material);
	
	StaticMeshComponent->SetWorldScale3D(FVector(2));
	
}
