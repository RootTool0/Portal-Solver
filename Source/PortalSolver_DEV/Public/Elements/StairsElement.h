// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "StairsElement.generated.h"

class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API AStairsElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	AStairsElement();
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element|General")
	USkeletalMeshComponent* Stairs;
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element|General")
	UStaticMeshComponent* UCX;
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element|General")
	UStaticMeshComponent* Box;
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element|General")
	UPS_AudioComponent* PS_AU_Stairs;
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Stairs Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	// TODO PSE: Choose Material as PseMaterial
	UPROPERTY(EditAnywhere, Category = "Stairs Element")
	UMaterialInterface* SurfaceMaterial;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	virtual void BeginPlay() override { Super::BeginPlay(); UpdateState(); }
	virtual void Tick(float DeltaTime) override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override { if(InState == State) return; State = InState; UpdateState(); }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	void UpdateState();
	
	UPROPERTY()
	USoundWave* SoundOpen;
	UPROPERTY()
	USoundWave* SoundClose;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
};
