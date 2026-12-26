// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Elements/TriggerElement.h"
#include "CullingTriggerElement.generated.h"

class ADoorElement;

UCLASS(HideCategories = (Trigger))
class PORTALSOLVER_DEV_API ACullingTriggerElement : public ATriggerElement
{
	GENERATED_BODY()

public:
	ACullingTriggerElement();
	
	UPROPERTY(EditAnywhere, Category="Culling Room Trigger Element|Settings")
	ADoorElement* DoorPrevious;
	
	UPROPERTY(EditAnywhere, Category="Culling Room Trigger Element|Settings")
	ADoorElement* DoorNext;
	
	virtual void BeginPlay() override;
	
	uint8 CullingRoomNumber = 0;

private:
	bool bBlocked = false;
	
	void OnElementChangedCallback(int8 InState);
};
