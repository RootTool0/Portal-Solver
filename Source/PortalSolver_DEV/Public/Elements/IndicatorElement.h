// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "IndicatorElement.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API AIndicatorElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	AIndicatorElement();
	
	UPROPERTY(EditAnywhere, Category = "Indicator Element|General")
	UStaticMeshComponent* Indicator;
	
	UPROPERTY(EditAnywhere, Category = "Indicator Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Indicator Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Indicator Element")
	bool bPlane = false;
	
	UPROPERTY(EditAnywhere, Category = "Indicator Element")
	bool bTimer = false;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Indicator) UpdateRegister(0b00000001); }
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
};
