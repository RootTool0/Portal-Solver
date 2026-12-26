// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Components/InputKeySelector.h"
#include "PsInputKeySelector.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UPsInputKeySelector : public UInputKeySelector
{
	GENERATED_BODY()
	
public:
	UPsInputKeySelector();
	
	void InitInputKeySelector(FKey& InBindedKey);
	void UpdateInputKeySelector();
	
	UFUNCTION()
	void Selected(FInputChord InputChord);

private:
	FKey* KeyPtr;
};
