// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_ContextWidgetBase.generated.h"

struct FStandardEditorDataProperty;

;
class UTextBlock;

UCLASS()
class UUI_SE_ContextWidgetBase : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_DisplayName;
	
	void SetupBinding(const FStandardEditorDataProperty& InDataProperty, uint32& InValue);
	
protected:
	virtual void SetupBinding(const FStandardEditorDataProperty& InInfo) {}
	void OnElementChanged();
	
	FORCEINLINE void SetValue(const uint32& InValue) const { *Value = InValue; }
	FORCEINLINE const uint32 GetValue() const { return *Value; }

private:
	uint32* Value;
};
