// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "BaseElevatorElement.h"
#include "EntryElevatorElement.generated.h"

class UChildActorComponent;

UCLASS()
class PORTALSOLVER_DEV_API AEntryElevatorElement : public ABaseElevatorElement
{
	GENERATED_BODY()
	
public:
	AEntryElevatorElement();
	
	UFUNCTION()
	void OnElevatorTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UFUNCTION()
	void OnHallTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	virtual void BeginPlay() override;
	
	void Run();
	FTransform GetStartTransform();
};
