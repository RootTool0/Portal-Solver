// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "ScreenBoardElement.generated.h"

class UTextRenderComponent;

UCLASS()
class PORTALSOLVER_DEV_API AScreenBoardElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	AScreenBoardElement();

	UPROPERTY(EditAnywhere, Category = "Screen Board|General")
	UStaticMeshComponent* Root;
	UPROPERTY(EditAnywhere, Category = "Screen Board|General")
	UStaticMeshComponent* Plane;
	
	UPROPERTY(EditAnywhere, Category = "Screen Board|General")
	UTextRenderComponent* TRC_Title;
	UPROPERTY(EditAnywhere, Category = "Screen Board|General")
	UTextRenderComponent* TRC_Up;
	UPROPERTY(EditAnywhere, Category = "Screen Board|General")
	UTextRenderComponent* TRC_Down;
	
	UPROPERTY(EditAnywhere, Category = "Screen Board|Settings", meta=(ToolTip = "Hides text render if this text is empty"))
	FString TextTitle = "TextTitle";
	UPROPERTY(EditAnywhere, Category = "Screen Board|Settings", meta=(ToolTip = "Hides text render if this text is empty"))
	FString TextUp = "TextUp";
	UPROPERTY(EditAnywhere, Category = "Screen Board|Settings", meta=(ToolTip = "Hides text render if this text is empty"))
	FString TextDown = "TextDown";
	UPROPERTY(EditAnywhere, Category = "Screen Board|Settings", meta=(ClampMin=0, ClampMax=99))
	int ScreenNumber = 1;
	
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

};
