// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"
#include "UI_SE_ContextWidgetBool.generated.h"

class UCheckBox;

UCLASS()
class UUI_SE_ContextWidgetBool : public UUI_SE_ContextWidgetBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UCheckBox* CheckBox;

	UFUNCTION()
	void CheckBox_State(bool bNewState);

	virtual void SetupBinding(const FStandardEditorDataProperty& InInfo) override;
};
