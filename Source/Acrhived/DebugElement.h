// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "DebugElement.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API ADebugElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	ADebugElement();

	UPROPERTY(EditAnywhere, Category = "Debug Element")
	bool State = false;

	UFUNCTION(CallInEditor)
	void Call() { OnElementChangedDeprecated.Broadcast(State); };
};
