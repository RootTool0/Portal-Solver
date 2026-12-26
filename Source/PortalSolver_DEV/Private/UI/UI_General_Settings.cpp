// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_General_Settings.h"
#include "Components/Button.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_General_Settings::NativeConstruct()
{
    Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_General_Settings::Back_Button_Click);
	if(B_Control_Menu)
	{
		B_Control_Menu->InitButtonCursorImage(Button_Cursor_Image);
		B_Control_Menu->OnClicked.AddDynamic(this, &UUI_General_Settings::UI_Control_Menu_Button_Click);
	}
	if(B_Customization_Menu)
	{
		B_Customization_Menu->InitButtonCursorImage(Button_Cursor_Image);
		B_Customization_Menu->OnClicked.AddDynamic(this, &UUI_General_Settings::UI_Customization_Menu_Button_Click);
	}
	if(B_Audio_Menu)
	{
		B_Audio_Menu->InitButtonCursorImage(Button_Cursor_Image);
		B_Audio_Menu->OnClicked.AddDynamic(this, &UUI_General_Settings::UI_Audio_Menu_Button_Click);
	}
	if(B_Graphics_Menu)
	{
		B_Graphics_Menu->InitButtonCursorImage(Button_Cursor_Image);
		B_Graphics_Menu->OnClicked.AddDynamic(this, &UUI_General_Settings::UI_Graphics_Menu_Button_Click);
	}
	
	//ConnectMenus(this, BP_UI_Audio_Settings, UUI_Audio_Settings::StaticClass());
	//ConnectMenus(this, BP_UI_Graphics_Settings, UUI_Graphics_Settings::StaticClass());
	//ConnectMenus(this, BP_UI_Control_Settings, UUI_Controls::StaticClass());
	//ConnectMenus(this, BP_UI_UI_Customization, UUI_Customization::StaticClass());

	/*
	UI_Audio_Settings = CreateAndConnectMenu("/Game/UI/MainMenu/BP_UI_Audio_Settings.BP_UI_Audio_Settings_C");
	UI_Graphics_Settings = CreateAndConnectMenu("/Game/UI/MainMenu/BP_UI_Graphics_Settings.BP_UI_Graphics_Settings_C");
	UI_Control_Settings = CreateAndConnectMenu("/Game/UI/MainMenu/BP_UI_Controls.BP_UI_Controls_C");
	UI_UI_Customization = CreateAndConnectMenu("/Game/UI/MainMenu/BP_UI_Customization.BP_UI_Customization_C");
	*/
	
	/*
	UI_Audio_Settings = CreateAndConnectMenu(BP_UI_Audio_Settings);
	UI_Graphics_Settings = CreateAndConnectMenu(BP_UI_Graphics_Settings);
	UI_Control_Settings = CreateAndConnectMenu(BP_UI_Control_Settings);
	UI_Customization = CreateAndConnectMenu(BP_UI_Customization);*/
	
	SetIsFocusable(true);
}
