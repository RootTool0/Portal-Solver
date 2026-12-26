// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "SolverGunPedestalElement.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API ASolverGunPedestalElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	ASolverGunPedestalElement();
	
	UPROPERTY(EditAnywhere, Blueprintable, Category = "Solver Gun Pedestal Element|General")
	UStaticMeshComponent* SolverGunPedestal;
	
	UPROPERTY(EditAnywhere, Blueprintable, Category = "Solver Gun Pedestal Element|General")
	UStaticMeshComponent* SolverGun;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(SolverGun) SolverGun->SetVisibility(State != 0); }
	
	void GrabSolverGun();
	
	virtual void SetState(int8 InState) override;
};
