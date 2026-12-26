// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Components/EditableTextBox.h"
#include "Components/MultiLineEditableTextBox.h"
#include "UI_SE_New.generated.h"

class UMultiLineEditableText;
class UUMG_PS_Small_Button;
class UEditableText;
class UTextBlock;
class UImage;
class UUI_SE_Main;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_New : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UMultiLineEditableTextBox* MTB_Name;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UMultiLineEditableTextBox* MTB_Description;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UEditableTextBox* TB_Author;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Thumbnail;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UEditableText* ET_FileName;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Create;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_LoadThumbnail;

	UFUNCTION()
	void Create_Button_Click();
    
	UFUNCTION()
	void LoadThumbnail_Button_Click();
    
	UFUNCTION()
	void Name_Text_Changed(const FText& Text);
    
	virtual void NativeConstruct() override;
	virtual void OnPop() override { UpdateCache(); }

private:
	void UpdateThumbnail();
	void UpdateFileName();
	void UpdateCache();

	TWeakObjectPtr<UUI_SE_Main> UI_SE_Main;
};
