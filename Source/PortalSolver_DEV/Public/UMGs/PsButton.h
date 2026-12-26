// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Components/Button.h"
#include "PsButton.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UPsButton : public UButton
{
	GENERATED_BODY()
	
public:
	UPsButton();
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget TintColor = EColorThemeTarget::Background;
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget OutlineColor = EColorThemeTarget::Foreground;
	
	virtual void SynchronizeProperties() override;

private:
	bool bHovered = false;
	
	UFUNCTION()
	void Hovered();
	UFUNCTION()
	void Unhovered();
	UFUNCTION()
	void Clicked();
};
