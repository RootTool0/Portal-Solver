// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CubeElementInterface.generated.h"

class ACubeDropperElement;
class UPS_AudioComponent;

UINTERFACE(MinimalAPI)
class UCubeElementInterface : public UInterface
{
	GENERATED_BODY()
};

class PORTALSOLVER_DEV_API ICubeElementInterface
{
	GENERATED_BODY()

public:
	virtual float GetMaxVelocity() = 0;
	virtual float GetAbsoluteSolverBaseScale() = 0;
	virtual float GetAbsoluteSolverRingScale() = 0;
	virtual bool GetIsMultiTake() = 0;
	
	virtual void Destroy() = 0;
	virtual UPS_AudioComponent* GetAudioComponent() = 0;
	
	TWeakObjectPtr<ACubeDropperElement> BindedCubeDropper = nullptr;
	
	bool bCubeDestroying = false;
};
