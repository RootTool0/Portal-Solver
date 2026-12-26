// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_MainMenu.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UTextBlock;
class UButton;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_MainMenu : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Button* B_Singleplayer;
	
	// Зарезервировано на будущее - 01.03.2025
	//UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General|Buttons")
	//class UButton* Cooperative_Button;
    
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Button* B_General;
    
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Button* B_Extras;
    
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Button* B_Quit;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Button* B_StandardEditor;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Small_Button* B_Avatar;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UUMG_PS_Small_Button* B_ResetLanguage;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UImage* I_Avatar;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UImage* I_Button_Cursor;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UTextBlock* TB_GJ_Nickname;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Main Menu|General")
	UTextBlock* TB_GJ_Username;
	
	UPROPERTY(EditAnywhere, Category = "Main Menu|Settings")
	UTexture2D* DefaultAvatarTexture;
	
	UFUNCTION()
	void B_Singleplayer_Click();
	
	UFUNCTION()
	void B_General_Click();
	
	UFUNCTION()
	void B_Extras_Click();
	
	UFUNCTION()
	void B_Quit_Click();
	
	UFUNCTION()
	void B_StandardEditor_Click();
	
    UFUNCTION()
    void B_Avatar_Click();
	
	UFUNCTION()
	void B_ResetLanguage_Click();
	
	virtual void NativeConstruct() override;

private:
	static inline TWeakObjectPtr<UUI_MainMenu> WeakThis;
	static void OnGameJoltUserDataLoaded();
};
