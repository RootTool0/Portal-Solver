// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Key_Settings.h"

#include "Settings/PortalSolverSettings.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_Key_Settings::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_Key_Settings::B_Back_Click);
	
	if(B_Movement)
	{
		B_Movement->OnClicked.AddDynamic(this, &UUI_Key_Settings::B_Movement_Click);
		B_Movement->InitButtonCursorImage(I_Cursor);
	}
	if(B_SolverGun)
	{
		B_SolverGun->OnClicked.AddDynamic(this, &UUI_Key_Settings::B_SolverGun_Click);
		B_SolverGun->InitButtonCursorImage(I_Cursor);
	}
	if(B_Another)
	{
		B_Another->OnClicked.AddDynamic(this, &UUI_Key_Settings::B_Another_Click);
		B_Another->InitButtonCursorImage(I_Cursor);
	}
}

void UUI_Key_Settings::B_Movement_Click()
{
	FUserInterfaceStatics::TrimFromBottom(4);
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Key_Settings_Movement, false);
}

void UUI_Key_Settings::B_SolverGun_Click()
{
	FUserInterfaceStatics::TrimFromBottom(4);
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Key_Settings_SolverGun, false);
}

void UUI_Key_Settings::B_Another_Click()
{
	FUserInterfaceStatics::TrimFromBottom(4);
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Key_Settings_Another, false);
}

void UUI_Key_Settings::B_Back_Click()
{
	FUserInterfaceStatics::TrimFromBottom(3);
}

void UUI_Key_Settings::OnPop()
{
	FPortalSolverSettings::ApplyControlsToUnreal();
	FPortalSolverSettings::Save();
}
