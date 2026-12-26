// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlackHoleActor.generated.h"

class UMaterialBillboardComponent;

UCLASS()
class PORTALSOLVER_DEV_API ABlackHoleActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ABlackHoleActor();
	
	UPROPERTY(EditAnywhere, Category = "Black Hole Actor")
	UMaterialBillboardComponent* MBC_BlackHole;
};
