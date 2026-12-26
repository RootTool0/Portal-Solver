// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PortalSolverEnums.h"
#include "LaserElementInterface.generated.h"

#define LASER_ELEMENT_INTERFACE_MAX_LASER_DISTANCE 8000

UINTERFACE(MinimalAPI)
class ULaserElementInterface : public UInterface
{
	GENERATED_BODY()
};

class PORTALSOLVER_DEV_API ILaserElementInterface
{
	GENERATED_BODY()

public:
	virtual void OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection) {};
};
