// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI/UI_Controls.h"
#include "UI_General_Settings.generated.h"

class UButton;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_General_Settings : public UUI_Base
{
	GENERATED_BODY()
	
public:
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Control_Menu;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Customization_Menu;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Audio_Menu;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Graphics_Menu;
	
	// CLICKS //
	UFUNCTION()
	void UI_Control_Menu_Button_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_Controls); }

	UFUNCTION()
	void UI_Customization_Menu_Button_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_Customization); }

	UFUNCTION()
	void UI_Audio_Menu_Button_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_Audio_Settings); }
	
	UFUNCTION()
	void UI_Graphics_Menu_Button_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_Graphics_Settings); }
	
	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); };
	
	// SOMETHING //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Button_Cursor_Image;
	
	virtual void NativeConstruct() override;

};