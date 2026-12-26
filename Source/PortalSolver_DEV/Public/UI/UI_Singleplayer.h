// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Base/UI_Base.h"
#include "UI_Singleplayer.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UTextBlock;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Singleplayer : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Image_Thumb;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelTitle;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelDescription;
	

	// SOMETHING //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Button_Cursor_Image;

	
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Alpha_1_Button;

	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Alpha_2_Button;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Alpha_3_Button;

	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Alpha_4_Button;
	
//	UPROPERTY(EditAnywhere, meta=(BindWidget))
//	UUMG_PS_Button* Alpha_5_Button;

//	UPROPERTY(EditAnywhere, meta=(BindWidget))
//	UUMG_PS_Button* Alpha_6_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Play_Button;

	// CLICKS //
	UFUNCTION()
	void Alpha_1_Button_Click()  { ShowLevel(ELevelName::Beta1); }
	UFUNCTION()  
	void Alpha_2_Button_Click()  { ShowLevel(ELevelName::Beta2); }
	UFUNCTION() 
	void Alpha_3_Button_Click()  { ShowLevel(ELevelName::Beta3); }
	UFUNCTION() 
	void Alpha_4_Button_Click()  { ShowLevel(ELevelName::Beta4); }
//	UFUNCTION() 
//	void Alpha_5_Button_Click()  { ShowLevel(ELevelName::Beta5); }
//	UFUNCTION() 
//	void Alpha_6_Button_Click()  { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Not implemented, Work in progress"); /*ShowLevel(ELevelName::Beta6);*/ }
	
	UFUNCTION()
	void Play_Button_Click();
	
	UFUNCTION()
	void Back_Button_Click();
	
	virtual void NativeConstruct() override;

private:
	ELevelName SelectedLevel = ELevelName::Beta1;
	
	void ShowLevel(ELevelName NewSelectedLevel);
	void UpdateLevel();
};
