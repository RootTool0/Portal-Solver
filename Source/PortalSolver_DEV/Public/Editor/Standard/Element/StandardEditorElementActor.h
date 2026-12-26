// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Editor/Standard/StandardEditorAliases.h"
#include "StandardEditorElementActor.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API AStandardEditorElementActor : public AActor
{
	GENERATED_BODY()
	
public:
	AStandardEditorElementActor();
	
	UPROPERTY(EditAnywhere)
	USceneComponent* Root;
	
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* StaticMeshComponent;
	
	FStandardEditorGUID GUID;
	// TODO SE: Попробовать добавить сюда Class и получать параметры напрямую из класса (статичный класс)
};
