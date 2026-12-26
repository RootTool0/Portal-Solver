// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_Main.h"

#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_Main::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_SE_Main::B_Back_Click);
	if(B_Load) B_Load->OnClicked.AddDynamic(this, &UUI_SE_Main::B_Load_Click);
	if(B_New) B_New->OnClicked.AddDynamic(this, &UUI_SE_Main::B_New_Click);

	CachedFileName = "";
	CachedHeader.Empty();
}

void UUI_SE_Main::B_Load_Click()
{
	FUserInterfaceStatics::TrimFromBottom(2);
	FUserInterfaceStatics::PushMenu(EUserMenu::SE_Load, false);
}

void UUI_SE_Main::B_New_Click()
{
	FUserInterfaceStatics::TrimFromBottom(2);
	FUserInterfaceStatics::PushMenu(EUserMenu::SE_New, false);
}

void UUI_SE_Main::B_Back_Click()
{
	FUserInterfaceStatics::TrimFromBottom(1);
}
