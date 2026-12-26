// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "Interfaces/HighlightableObjectInterface.h"
#include "FlashlightElement.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API AFlashlightElement : public ABaseElement, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:	
	AFlashlightElement();

	UPROPERTY(EditAnywhere, Category = "Flashlight Element|General")
	UStaticMeshComponent* Flashlight;
	
	virtual void BeginPlay() override;
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return true; }
	virtual void HighlightObject() override   { Flashlight->SetCustomDepthStencilValue(0b00001011); }
	virtual void UnhighlightObject() override { Flashlight->SetCustomDepthStencilValue(0b00000011); }
};
