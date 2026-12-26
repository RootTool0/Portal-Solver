// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PortalSolverGameMode.generated.h"

enum class ELevelName : uint8;

UCLASS()
class PORTALSOLVER_DEV_API APortalSolverGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	APortalSolverGameMode();
	
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
	
    virtual void Tick(float DeltaTime) override;
	
	static void OnInitializeWorld();
	static void OnDeinitializeWorld(ELevelName OldLevelName, ELevelName NewLevelName);
};
