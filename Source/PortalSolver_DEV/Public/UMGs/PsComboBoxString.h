// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Components/ComboBoxString.h"
#include "PsComboBoxString.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UPsComboBoxString : public UComboBoxString
{
	GENERATED_BODY()
	
public:
	UPsComboBoxString();
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget TintColor = EColorThemeTarget::Background;
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget OutlineColor = EColorThemeTarget::Foreground;
};
