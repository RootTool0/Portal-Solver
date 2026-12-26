// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"
#include "UI_SE_ContextWidgetOffset2D.generated.h"

class USpinBox;

UCLASS()
class UUI_SE_ContextWidgetOffset2D : public UUI_SE_ContextWidgetBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	USpinBox* SB_X;
	
	UPROPERTY(meta = (BindWidget))
	USpinBox* SB_Y;
	
	UFUNCTION()
	void SB_X_Changed(float NewValue, ETextCommit::Type CommitMethod);

	UFUNCTION()
	void SB_Y_Changed(float NewValue, ETextCommit::Type CommitMethod);
	
	virtual void SetupBinding(const FStandardEditorDataProperty& InInfo) override;
};
