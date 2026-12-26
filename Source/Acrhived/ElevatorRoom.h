// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ElevatorRoom.generated.h"

class UBoxComponent;
class ATriggerElement;
class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API AElevatorRoom : public AActor
{
	GENERATED_BODY()
	
public:	
	AElevatorRoom();

	
	UPROPERTY(EditAnywhere, Category = "Elevator Room|General")
	UStaticMeshComponent* ElevatorRoomMesh;

	UPROPERTY(EditAnywhere, Category = "Elevator Room|General")
	USkeletalMeshComponent* ElevatorCabinMesh;

	UPROPERTY(EditAnywhere, Category = "Elevator Room|General")
	UStaticMeshComponent* ElevatorCabinUCX;

	UPROPERTY(EditAnywhere, Category = "Elevator Room|General")
	UBoxComponent* ElevatorBoxTrigger;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Room|General")
	UPS_AudioComponent* PS_AU_Elevator;

	
	UPROPERTY(EditAnywhere, Category = "Elevator Room|Settings")
	bool bElevatorIsStartOfLevel = true;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Room|Settings", meta=(EditCondition="!bElevatorIsStartOfLevel"))
	ATriggerElement* TriggerToCall;

	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	FVector GetElevatorStartPosition() const { return GetActorTransform().TransformPosition(FVector(0, 0, 1750)); };
	void RunElevator();
	
	UFUNCTION()
	void ElevatorBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);

	UFUNCTION()
	void ElevatorEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void OnTriggered(AActor* OtherActor);

	UFUNCTION()
	void CallElevator(bool State);

private:
	bool bTriggered = false;
	bool bInsideTriggered = false;
	bool bBlocked = false;

	void AttachFPSToElevator(bool Attach);
	
	UPROPERTY()
	UAnimationAsset* StartAnimation;
	UPROPERTY()
	UAnimationAsset* EndAnimation;
	UPROPERTY()
	USoundWave* SoundIntro;
	UPROPERTY()
	USoundWave* SoundOutro;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
};
