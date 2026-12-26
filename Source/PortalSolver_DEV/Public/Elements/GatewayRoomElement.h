// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "GameFramework/Actor.h"
#include "GatewayRoomElement.generated.h"

class UBoxComponent;

UCLASS()
class PORTALSOLVER_DEV_API AGatewayRoomElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	AGatewayRoomElement();
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room|General")
	UChildActorComponent* DoorElementIn;
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room|General")
	UChildActorComponent* DoorElementOut;
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room|General")
	UChildActorComponent* AntiExpropriationFieldElement;
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room")
	bool bPassSolverGun = true;
	
	UPROPERTY(EditAnywhere, Category = "Gateway Room", meta=(ToolTip = "Culling Index between [Index] and [Index + 1]"))
	uint8 Index = 0;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	
	virtual void SetState(int8 InState) override;

private:
	void OnDoorElementInStateChanged(int8 InState);
	void OnDoorElementOutStateChanged(int8 InState);
};
