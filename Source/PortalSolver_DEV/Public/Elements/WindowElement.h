// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "WindowElement.generated.h"

class UInstancedStaticMeshComponent;

UCLASS()
class PORTALSOLVER_DEV_API AWindowElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	AWindowElement();
	
	UPROPERTY(EditAnywhere, Category = "Window Element|General")
	UInstancedStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Window Element|General")
	UStaticMeshComponent* Center;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Window Element",  meta = (ExposeOnSpawn = "true", MakeEditWidget = true))
	FVector Corner = FVector(200, 0, 200);
	
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bPassLasers = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bPassSolverGun = true;
	
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bCenterVisible = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bUseCenterMaterial = false;
	// TODO PSE: Choose Material as PseMaterial
	UPROPERTY(EditAnywhere, Category = "Window Element", meta = (EditCondition = "bCenterVisible && bUseCenterMaterial"))
	UMaterialInterface* CenterMaterial;
	
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bSideU = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bSideD = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bSideL = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bSideR = true;
	
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bCornerUL = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bCornerUR = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bCornerDL = true;
	UPROPERTY(EditAnywhere, Category = "Window Element")
	bool bCornerDR = true;
	
	virtual void OnConstruction(const FTransform& Transform) override { Corner.Y = 0; Super::OnConstruction(Transform); if(Root && Center) UpdateRegister(0b00000011); }
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
};
