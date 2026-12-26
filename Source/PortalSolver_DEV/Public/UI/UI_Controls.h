// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Controls.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UTextBlock;
class UButton;
class USlider;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Controls : public UUI_Base
{
    GENERATED_BODY()

public:    
    // SLIDERS //
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    USlider* S_Sensitivity;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    USlider* S_AS_Speed;

    
    // BUTTONS //
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UUMG_PS_Small_Button* Back_Button;

    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UUMG_PS_Button* B_Key_Settings;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UButton* B_Inverse_X_1;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UButton* B_Inverse_X_2;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UButton* B_Inverse_Y_1;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UButton* B_Inverse_Y_2;

    
    // TEXT BLOCKS //
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UTextBlock* TB_Inverse_X;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UTextBlock* TB_Inverse_Y;
    
    // CLICKS //
    UFUNCTION()
    void B_Inverse_X_Click();
    
    UFUNCTION()
    void B_Inverse_Y_Click();

    UFUNCTION()
    void SensitivityChanged(float Value);
    
    UFUNCTION()
    void AS_SpeedChanged(float Value);
    
    UFUNCTION()
    void Key_Settings_Menu_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_Key_Settings); }

    UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); }
    
    virtual void NativeConstruct() override;

private:
    FString TextInverseOn, TextInverseOff;
};
