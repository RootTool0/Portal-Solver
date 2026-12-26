// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NagatoStructures.h"
#include "NagatoActor.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
struct FNagatoMeshData;

UCLASS()
class PORTALSOLVER_DEV_API ANagatoActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ANagatoActor() { PrimaryActorTick.bCanEverTick = false; }
	
	void Initialize();
	
private:
};
