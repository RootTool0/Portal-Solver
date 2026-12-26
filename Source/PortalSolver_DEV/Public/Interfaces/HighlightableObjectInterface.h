// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HighlightableObjectInterface.generated.h"

UINTERFACE(MinimalAPI)
class UHighlightableObjectInterface : public UInterface
{
	GENERATED_BODY()
};

class PORTALSOLVER_DEV_API IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const { return false; };
	
	// Turn On - x | 8 (8 = 0b00001000)
	// Turn Off - x & 247 (247 = 0b11110111)
	virtual void HighlightObject() = 0;
	virtual void UnhighlightObject() = 0;
};
