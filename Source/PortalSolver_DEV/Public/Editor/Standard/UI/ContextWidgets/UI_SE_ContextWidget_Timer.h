// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"
#include "UI_SE_ContextWidget_Timer.generated.h"

class UComboBoxString;
class USpinBox;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ContextWidget_Timer : public UUI_SE_ContextWidget_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UComboBoxString* CBS_Widget;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USpinBox* SB_Widget;
	
	virtual void InitializeBinding(uint8 InValueOffset, void* InValuePtr) override;

private:
	UFUNCTION()
	void CBS_Widget_Changed(FString SelectedItem, ESelectInfo::Type SelectionType);
	
	UFUNCTION()
	void SB_Widget_Changed(float InValue);
};
