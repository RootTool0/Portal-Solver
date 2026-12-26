// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/CullingTriggerElement.h"

#include "Components/BoxComponent.h"
#include "Elements/DoorElement.h"

ACullingTriggerElement::ACullingTriggerElement()
{
	Target    = static_cast<uint8>(ETriggerElementTarget::Player);
	Condition = static_cast<uint8>(ETriggerElementCondition::OnOverlapIn | ETriggerElementCondition::OnOverlapOut);
	Action    = static_cast<uint8>(ETriggerElementAction::Call);
	Trigger->SetBoxExtent(FVector(75, 100, 100));
}

void ACullingTriggerElement::BeginPlay()
{
	Super::BeginPlay();
	
	OnElementChanged.AddUObject(this, &ACullingTriggerElement::OnElementChangedCallback);
}

void ACullingTriggerElement::OnElementChangedCallback(int8 InState)
{
	if(bBlocked) return;
	
	if(InState != 0)
	{
		if(DoorPrevious) DoorPrevious->SetState(false);
		if(DoorNext) DoorNext->SetState(true);
	}
	else
	{
		if(DoorNext) DoorNext->SetState(false);
		bBlocked = true;
	}
}
