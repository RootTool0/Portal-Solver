// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UI_General_Settings.h"
#include "UI_ESC_Menu.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API UUI_ESC_Menu : public UUI_Base
{
    GENERATED_BODY()

public:
    // BUTTONS //
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UUMG_PS_Button* Contiune_Game_Button;
    
    //UPROPERTY(EditAnywhere, meta = (BindWidget))
    //UUMG_PS_Button* Save_Button;
    
    //UPROPERTY(EditAnywhere, meta = (BindWidget))
    //UUMG_PS_Button* Load_Button;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UUMG_PS_Button* Options_Button;
    
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UUMG_PS_Button* Quit_To_Menu_Button;

    
    // SOMETHING //
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    UImage* Button_Cursor_Image;

    
    // CLICKS //
    UFUNCTION()
    void Contiune_Game_Button_Click();
    
    UFUNCTION()
    void Options_Button_Click();
    
    UFUNCTION()
    void Quit_To_Menu_Button_Click();

    virtual void NativeConstruct() override;
};
