// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"
#include "UI_SE_ContextWidget_Bool.generated.h"

class UCheckBox;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ContextWidget_Bool : public UUI_SE_ContextWidget_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UCheckBox* CB_Widget;
	
	virtual void InitializeBinding(uint8 InValueOffset, void* InValuePtr) override;
	
	UFUNCTION()
	void CB_Widget_Changed(bool bInValue);
};
