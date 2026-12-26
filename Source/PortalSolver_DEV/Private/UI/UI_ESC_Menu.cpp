// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_ESC_Menu.h"

#include "GameCore/PortalSolver.h"
#include "Components/Button.h"
#include "Statics/LevelLoaderStatics.h"
#include "UI/UI_Fade.h"
#include "UMG/UMG_PS_Button.h"

void UUI_ESC_Menu::NativeConstruct()
{
    Super::NativeConstruct();
    
    if(Contiune_Game_Button)
    {
        Contiune_Game_Button->InitButtonCursorImage(Button_Cursor_Image);
        Contiune_Game_Button->OnClicked.AddDynamic(this, &UUI_ESC_Menu::Contiune_Game_Button_Click);
    }
    
    if(Options_Button)
    {
        Options_Button->InitButtonCursorImage(Button_Cursor_Image);
        Options_Button->OnClicked.AddDynamic(this, &UUI_ESC_Menu::Options_Button_Click);
    }
    
    if(Quit_To_Menu_Button)
    {
        Quit_To_Menu_Button->InitButtonCursorImage(Button_Cursor_Image);
        Quit_To_Menu_Button->OnClicked.AddDynamic(this, &UUI_ESC_Menu::Quit_To_Menu_Button_Click);
    }
    
    SetIsFocusable(true);
}

void UUI_ESC_Menu::Contiune_Game_Button_Click()
{
    FUserInterfaceStatics::HidePauseMenu();
}

void UUI_ESC_Menu::Options_Button_Click()
{
    FUserInterfaceStatics::PushMenu(EUserMenu::PS_General_Settings);
}

void UUI_ESC_Menu::Quit_To_Menu_Button_Click()
{
    UPortalSolver::LevelType = ELevelType::MainMenu;
    FLevelLoaderStatics::LoadLevelShort(ELevelName::MainMenu);
}
