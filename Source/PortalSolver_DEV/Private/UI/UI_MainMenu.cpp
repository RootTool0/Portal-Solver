// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_MainMenu.h"

#include "UMG/UMG_PS_Button.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "UMG/UMG_PS_Small_Button.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/GameJoltStatics.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_MainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Singleplayer)
	{
		B_Singleplayer->OnClicked.AddDynamic(this, &UUI_MainMenu::B_Singleplayer_Click);
		B_Singleplayer->InitButtonCursorImage(I_Button_Cursor);
	}
	if(B_General)
	{
		B_General->OnClicked.AddDynamic(this, &UUI_MainMenu::B_General_Click);
		B_General->InitButtonCursorImage(I_Button_Cursor);
	}
	if(B_Extras)
	{
		B_Extras->OnClicked.AddDynamic(this, &UUI_MainMenu::B_Extras_Click);
		B_Extras->InitButtonCursorImage(I_Button_Cursor);
	}
	if(B_Quit)
	{
		B_Quit->OnClicked.AddDynamic(this, &UUI_MainMenu::B_Quit_Click);
		B_Quit->InitButtonCursorImage(I_Button_Cursor);
	}
	if(B_StandardEditor)
	{
		B_StandardEditor->OnClicked.AddDynamic(this, &UUI_MainMenu::B_StandardEditor_Click);
		B_StandardEditor->InitButtonCursorImage(I_Button_Cursor);
	}
	
	if(B_Avatar) B_Avatar->OnClicked.AddDynamic(this, &UUI_MainMenu::B_Avatar_Click);
	if(B_ResetLanguage) B_ResetLanguage->OnClicked.AddDynamic(this, &UUI_MainMenu::B_ResetLanguage_Click);
	
	SetIsFocusable(true);
	
	WeakThis = this;
	FGameJoltStatics::UserDataLoadedCallback = &OnGameJoltUserDataLoaded;
	if(FGameJoltStatics::IsLogined()) OnGameJoltUserDataLoaded();
}

void UUI_MainMenu::OnGameJoltUserDataLoaded()
{
	UUI_MainMenu* UI_MainMenu = WeakThis.Get();
    if(!UI_MainMenu) return;
	
	UI_MainMenu->TB_GJ_Nickname->SetText(FText::FromString(FGameJoltStatics::Nickname));
	UI_MainMenu->TB_GJ_Username->SetText(FText::FromString("@" + FPortalSolverSettings::GameJolt_Username));
	UI_MainMenu->I_Avatar->GetDynamicMaterial()->SetTextureParameterValue("Texture", FGameJoltStatics::GetAvatarAsTexture());
}

void UUI_MainMenu::B_Singleplayer_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Play);
}

void UUI_MainMenu::B_General_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_General_Settings);
}

void UUI_MainMenu::B_Extras_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Extras);
}

void UUI_MainMenu::B_Quit_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Confirm);
}

void UUI_MainMenu::B_StandardEditor_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::SE_Main);
}

void UUI_MainMenu::B_Avatar_Click()
{
	FUserInterfaceStatics::PushMenu(FGameJoltStatics::IsLogined() ? EUserMenu::PS_GameJoltProfile : EUserMenu::PS_GameJoltLogin);
}

void UUI_MainMenu::B_ResetLanguage_Click()
{
	FUserInterfaceStatics::SetRootMenu(EUserMenu::PS_Language_Disclaimer);
}
