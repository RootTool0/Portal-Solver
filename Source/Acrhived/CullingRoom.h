// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CullingRoom.generated.h"

UCLASS(hideCategories=(Rendering, Physics, LOD, Collision, HLOD, Networking, Input, LevelInstance, DataLayers, WorldPartition, Cooking, Replication))
class PORTALSOLVER_DEV_API ACullingRoom : public AActor
{
	GENERATED_BODY()
	
public:
	ACullingRoom();
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Culling Zone")
	TArray<AActor*> ActorsInZone;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Culling Zone", meta=(ToolTip = "Tag: Room.0"))
	int CullingRoomNumber = 0;
	
#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(CallInEditor, Category = "Portal Solver Culling")
	void BakeZoneTag();
	
	UFUNCTION(CallInEditor, Category = "Portal Solver Culling")
	void TestZoneTag();
#endif
	
	bool bEnabled = true;
};
