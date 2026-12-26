// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "BaseElevatorElement.h"
#include "ExitElevatorElement.generated.h"

class AAntiExpropriationFieldElement;

UCLASS()
class PORTALSOLVER_DEV_API AExitElevatorElement : public ABaseElevatorElement
{
	GENERATED_BODY()
	
public:
	AExitElevatorElement();
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Elements")
	UCapsuleComponent* EndTrigger;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Elements")
	UChildActorComponent* AntiExpropriationFieldElement;
	
	UFUNCTION()
	void OnElevatorTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void OnHallTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void OnEndTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	
	AAntiExpropriationFieldElement* GetAntiExpropriationFieldElement() const;
};
