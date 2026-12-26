// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Base/BaseElement.h"

ABaseElement::ABaseElement()
{
 	
}

void ABaseElement::BeginPlay()
{
	Super::BeginPlay();
    OnElementChanged.AddWeakLambda(this, [this](int8 InState) { if(K2_OnElementChanged.IsBound()) K2_OnElementChanged.Broadcast(static_cast<uint8>(InState)); });
	// SynchronizePropertiesAndRegisters(true);
	UpdateRegister(0b11111111);
}
