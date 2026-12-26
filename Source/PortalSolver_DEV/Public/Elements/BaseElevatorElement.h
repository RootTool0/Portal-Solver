// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "BaseElevatorElement.generated.h"

class URectLightComponent;
class ADoorElement;
class UBoxComponent;
class UCapsuleComponent;

UCLASS()
class PORTALSOLVER_DEV_API ABaseElevatorElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	ABaseElevatorElement();

	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	USceneComponent* EmptyRoot;

	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	USceneComponent* ElevatorRoot;
	
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	USkeletalMeshComponent* SkeletalMesh;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* Room;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* Cabin;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* DoorLeft;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* DoorRight;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* TubeDoor;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* Stairs;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* Hall;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* WallLampLeft;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Mesh")
	UStaticMeshComponent* WallLampRight;
	
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_Room;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_Cabin;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_DoorLeft;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_DoorRight;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_TubeDoor;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|UCX")
	UStaticMeshComponent* UCX_Stairs;
	
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Light")
	URectLightComponent* WallLampLightLeft;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Light")
	URectLightComponent* WallLampLightRight;
	
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Elements")
	UChildActorComponent* DoorElement;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Elements")
	UCapsuleComponent* ElevatorTrigger;
	
	UPROPERTY(EditAnywhere, Category = "Elevator Element|General|Elements")
	UBoxComponent* HallTrigger;

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override;
	virtual int8 GetState() override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
	
	ADoorElement* GetDoorElement() const;

protected:
	enum class EStage : uint8 { Top, Middle, Bottom };
	EStage Stage = EStage::Top;
	
	UPROPERTY()
	UAnimationAsset* EntryAnimation;
	UPROPERTY()
	UAnimationAsset* ExitAnimation;

private:
	void OnDoorElementChanged(int8 InState);
};
