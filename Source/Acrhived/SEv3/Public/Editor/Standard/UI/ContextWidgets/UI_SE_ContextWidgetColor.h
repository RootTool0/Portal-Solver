// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"
#include "UI_SE_ContextWidgetColor.generated.h"

class UImage;

UCLASS()
class UUI_SE_ContextWidgetColor : public UUI_SE_ContextWidgetBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UImage* I_Result;
	
	virtual void SetupBinding(const FStandardEditorDataProperty& InInfo) override;
};
