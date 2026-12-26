// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Editor/Standard/StandardEditorStructures.h"
#include "UI_SE_LoadWidget.generated.h"

class UImage;
class UTextBlock;
class UButton;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_LoadWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UImage* I_Thumbnail;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_Name;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_Author;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_Event;
	
	UFUNCTION()
	void B_Event_Click();
	
	virtual void NativeConstruct() override;
	
	int32 Index = 0;
	FStandardEditorHeader Header;
};
