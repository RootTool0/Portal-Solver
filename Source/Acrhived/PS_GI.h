// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
//#include "Engine/GameInstance.h"
//#include "Components/TextBlock.h"
#include "PS_GI.generated.h"

class UNiagaraSystem;
class AWeightCubeElement;
class ALaserCubeElement;
class USoundCue;
class UTextBlock;
class UWidgetTree;

UCLASS()
class PORTALSOLVER_DEV_API UPS_GI : public UGameInstance
{
	GENERATED_BODY()
	
public:
	static UPS_GI* Get(const UObject* WorldContext);
};
