// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_ContextMenu.generated.h"

class UUMG_PS_Small_Button;
struct FStandardEditorCoreElement;

;
class UVerticalBox;

UCLASS()
class UUI_SE_ContextMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UVerticalBox* WidgetVerticalBox;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Connect;

	UFUNCTION()
	void Connect_Clicked();
	
	virtual void NativeConstruct() override;
	
	void SetupElement(FStandardEditorCoreElement* InStandardEditorElement);
	bool IsCursorInside();
};
