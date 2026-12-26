// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "ButtonElement.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API AButtonElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	AButtonElement();
	
	UPROPERTY(EditAnywhere, Category = "Button Element|General")
	UStaticMeshComponent* Button;
	
	UPROPERTY(EditAnywhere, Category = "Button Element|General")
	UBoxComponent* Trigger;
	
	UPROPERTY(EditAnywhere, Category = "Button Element|General")
	UPS_AudioComponent* PS_AU_Button;
	
	UPROPERTY(EditAnywhere, Category = "Button Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Button Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Button Element")
	UMaterialInterface* FloorMaterial;
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Button) Button->SetMaterial(6, FloorMaterial); }
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual int8 GetState() override { return State; }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	void UpdateStateColor();
	
	TArray<TWeakObjectPtr<AActor>> OtherActors;
	
	UPROPERTY()
	USoundWave* SoundPress;
	UPROPERTY()
	USoundWave* SoundRelease;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
	
	float CalcZ();
};
