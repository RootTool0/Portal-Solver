#include "Editor/Standard/UI/UI_SE_ESC_Menu_Play.h"

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/PortalSolver.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_ESC_Menu_Play::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Continue)
	{
		B_Continue->InitButtonCursorImage(I_Cursor);
		B_Continue->OnClicked.AddDynamic(this, &UUI_SE_ESC_Menu_Play::Continue_Click);
	}
	
	if(B_Restart)
	{
		B_Restart->InitButtonCursorImage(I_Cursor);
		B_Restart->OnClicked.AddDynamic(this, &UUI_SE_ESC_Menu_Play::Restart_Click);
	}
	
	if(B_Options)
	{
		B_Options->InitButtonCursorImage(I_Cursor);
		B_Options->OnClicked.AddDynamic(this, &UUI_SE_ESC_Menu_Play::Options_Click);
	}
	
	if(B_Back)
	{
		B_Back->InitButtonCursorImage(I_Cursor);
		B_Back->OnClicked.AddDynamic(this, &UUI_SE_ESC_Menu_Play::Back_Click);
	}
}

void UUI_SE_ESC_Menu_Play::Continue_Click()
{
    FUserInterfaceStatics::HidePauseMenu();
}

void UUI_SE_ESC_Menu_Play::Restart_Click()
{
	FStandardEditorEngineCore::Build();
}

void UUI_SE_ESC_Menu_Play::Options_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_General_Settings);
}

void UUI_SE_ESC_Menu_Play::Back_Click()
{
	FStandardEditorEngineCore::TravelBack();
}
