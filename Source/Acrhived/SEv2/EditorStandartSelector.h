#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EditorStandartSelector.generated.h"

UCLASS()
class AEditorStandartSelector : public AActor
{
	GENERATED_BODY()
	
public:
	AEditorStandartSelector();
	
	UPROPERTY(EditAnywhere, Category = "EditorStandartSelector|General")
	UStaticMeshComponent* StaticMeshComponent;
	
};
