// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Components/CheckBox.h"
#include "PsCheckBox.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UPsCheckBox : public UCheckBox
{
	GENERATED_BODY()
	
public:
	UPsCheckBox();
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget TintColor = EColorThemeTarget::Background;
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget OutlineColor = EColorThemeTarget::Foreground;
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	bool bIgnoreTintOnChecked = false;
};
