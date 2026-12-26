// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "DoorElement.generated.h"

class UBoxComponent;
class ATriggerElement;
class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API ADoorElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	ADoorElement();
	
	UPROPERTY(EditAnywhere, Category = "Door Element|General")
	USkeletalMeshComponent* Door;
	
	UPROPERTY(EditAnywhere, Category = "Door Element|General")
	UBoxComponent* CollisionBox;
	
	UPROPERTY(EditAnywhere, Category = "Door Element|General")
	UPS_AudioComponent* PS_AU_Door;
	
	UPROPERTY(EditAnywhere, Category = "Door Element|General")
	UStaticMeshComponent* Shape;
	
	UPROPERTY(EditAnywhere, Category = "Door Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Door Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Door Element")
	bool bCallbackPingExitDoor = false;
	
	UPROPERTY(EditAnywhere, Category = "Door Element")
	bool bAutoClose = false;
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) { HandleOverlap(true, OtherActor); }
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) { HandleOverlap(false, OtherActor); }
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Door) UpdateRegister(0b00000111); }
	
	virtual void BeginPlay() override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override { if(InState == State) return; State = InState; UpdateState(); }
	virtual int8 GetState() override { return State; }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
    int8 LastOverlapDotSign = 0.f;
	
	void HandleOverlap(bool bOverlapIn, AActor* OtherActor);
	
	void UpdateState();
	void UpdateStateColor();
	
	UPROPERTY()
	USoundWave* SoundOpen;
	UPROPERTY()
	USoundWave* SoundClose;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
};
