// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "WireElement.generated.h"

UENUM()
enum class EWireElementDotType : uint8
{
	Closed UMETA(DisplayName = "Closed"),
	Opened UMETA(DisplayName = "Opened")
};

UCLASS()
class PORTALSOLVER_DEV_API AWireElement : public ABaseElement
{
	GENERATED_BODY()

public:	
	AWireElement();
	
	UPROPERTY(EditAnywhere, Category = "Wire Element|General")
	UInstancedStaticMeshComponent* Wire;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wire Element",  meta = (ExposeOnSpawn = "true", MakeEditWidget = true))
	TArray<FVector> CornerPoints;

	UPROPERTY(EditAnywhere, Category = "Wire Element")
	EWireElementDotType FirstDot;
	
	UPROPERTY(EditAnywhere, Category = "Wire Element")
	EWireElementDotType LastDot;

	UPROPERTY(EditAnywhere, Category = "Wire Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Wire Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable)
	void UpdateWireState(bool bState) { SetState(bState ? 1 : 0); }

	virtual void SetState(int8 InState) override;
};
