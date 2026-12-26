// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_SE_Load_Card.generated.h"

class UEditableTextBox;
class UTextBlock;
class UImage;
class UEditableText;
class UMultiLineEditableTextBox;
class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_Load_Card : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UEditableText* ET_FileName;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UMultiLineEditableTextBox* MLETB_Name;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UEditableTextBox* ETB_Author;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UMultiLineEditableTextBox* MLETB_Description;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Thumbnail;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Load;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Play;
	
	UFUNCTION()
	void Load_Click();
	
	UFUNCTION()
	void Play_Click();
	
	virtual void NativeConstruct() override;
};
