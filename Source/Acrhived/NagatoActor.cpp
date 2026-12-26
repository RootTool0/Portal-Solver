// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Nagato/NagatoActor.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Nagato/NagatoStructures.h"

void ANagatoActor::Initialize()
{
	// Face = NagatoUtilities::GetStaticMesh(ENagatoStaticMesh::Face);
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor(101, 78, 94), "Work!");
}

UHierarchicalInstancedStaticMeshComponent* ANagatoActor::GetHISM(FNagatoMeshData NagatoMeshData)
{
}
