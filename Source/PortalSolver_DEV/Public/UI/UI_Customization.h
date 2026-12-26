// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Customization.generated.h"

class UUMG_PS_Small_Button;
class UEditableTextBox;
class UUMG_PS_Button;
class UCheckBox;
class USlider;
class UButton;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Customization : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Back;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Cursor;
	
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Button* B_AS;
	
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Button* B_UI;
	
	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::TrimFromBottom(2); }
	
	UFUNCTION()
	void AS_Button_Click() { FUserInterfaceStatics::TrimFromBottom(3); FUserInterfaceStatics::PushMenu(EUserMenu::PS_Customization_AS, false); }
	
	UFUNCTION()
	void UI_Button_Click() { FUserInterfaceStatics::TrimFromBottom(3); FUserInterfaceStatics::PushMenu(EUserMenu::PS_Customization_UI, false); }
	
	virtual void NativeConstruct() override;
};
