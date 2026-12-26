// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Controls.h"

#include "Settings/PortalSolverSettings.h"
#include "UMG/UMG_PS_Button.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Statics/LocalizationStatics.h"
#include "UMG/UMG_PS_Small_Button.h"


void UUI_Controls::NativeConstruct()
{
    Super::NativeConstruct();

    if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Controls::Back_Button_Click);
    if(B_Key_Settings) B_Key_Settings->OnClicked.AddDynamic(this, &UUI_Controls::Key_Settings_Menu_Click);

    if(B_Inverse_X_1) B_Inverse_X_1->OnClicked.AddDynamic(this, &UUI_Controls::B_Inverse_X_Click);
    if(B_Inverse_X_2) B_Inverse_X_2->OnClicked.AddDynamic(this, &UUI_Controls::B_Inverse_X_Click);
    if(B_Inverse_Y_1) B_Inverse_Y_1->OnClicked.AddDynamic(this, &UUI_Controls::B_Inverse_Y_Click);
    if(B_Inverse_Y_2) B_Inverse_Y_2->OnClicked.AddDynamic(this, &UUI_Controls::B_Inverse_Y_Click);
    if(S_Sensitivity) S_Sensitivity->OnValueChanged.AddDynamic(this, &UUI_Controls::SensitivityChanged);
    if(S_AS_Speed) S_AS_Speed->OnValueChanged.AddDynamic(this, &UUI_Controls::AS_SpeedChanged);
    
    TextInverseOn  = FLocalizationStatics::GetLocalizedString("Controls_On");
    TextInverseOff = FLocalizationStatics::GetLocalizedString("Controls_Off");
    
    TB_Inverse_X->SetText(FText::FromString(FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_X ? TextInverseOn : TextInverseOff));
    TB_Inverse_Y->SetText(FText::FromString(FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_Y ? TextInverseOn : TextInverseOff));
    S_Sensitivity->SetValue(FPortalSolverSettings::Controls_Mouse_Sensitivity);
    S_AS_Speed->SetValue(FPortalSolverSettings::Controls_Mouse_SolverGun_Speed);
    
}

void UUI_Controls::B_Inverse_X_Click()
{
    FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_X = !FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_X;
    TB_Inverse_X->SetText(FText::FromString(FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_X ? TextInverseOn : TextInverseOff));
}

void UUI_Controls::B_Inverse_Y_Click()
{
    FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_Y = !FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_Y;
    TB_Inverse_Y->SetText(FText::FromString(FPortalSolverSettings::Controls_Mouse_SolverGun_Inverse_Y ? TextInverseOn : TextInverseOff));
}

void UUI_Controls::SensitivityChanged(float Value)
{
    FPortalSolverSettings::Controls_Mouse_Sensitivity = Value;
}

void UUI_Controls::AS_SpeedChanged(float Value)
{
    FPortalSolverSettings::Controls_Mouse_SolverGun_Speed = Value;
}
