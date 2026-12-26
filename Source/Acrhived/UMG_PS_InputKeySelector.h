// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Components/InputKeySelector.h"
#include "Settings/PortalSolverSettings.h"
#include "UMG_PS_InputKeySelector.generated.h"

class UTextBlock;

UCLASS()
class PORTALSOLVER_DEV_API UUMG_PS_InputKeySelector : public UInputKeySelector
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal Solver Input Key Selector")
	EnumPSKeyType KeyType;
	
	FKey SavedSelectedKey = EKeys::Invalid;
	
	virtual void SynchronizeProperties() override;
	void InitKeySelector(UTextBlock* TextBlock, TArray<UUMG_PS_InputKeySelector*> KeySelectors);
	
	UFUNCTION()
	void PS_IKS_Selected(FInputChord InputChord);
	
	void SetLocalizedSelectedKey(const FKey Key);
	void SetKeyVisible(bool Visible);
	void AppendKeyToConfig();

private:
	UPROPERTY()
	UTextBlock* TB_Binded;
	
	UPROPERTY()
	TArray<UUMG_PS_InputKeySelector*> AllKeySelectors;
};
