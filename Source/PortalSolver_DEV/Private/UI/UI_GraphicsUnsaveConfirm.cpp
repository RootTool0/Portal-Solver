// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_GraphicsUnsaveConfirm.h"

#include "UI/UI_Graphics_Settings.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_GraphicsUnsaveConfirm::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_GraphicsUnsaveConfirm::B_Back_Clicked);
	if(B_Unsave) B_Unsave->OnClicked.AddDynamic(this, &UUI_GraphicsUnsaveConfirm::B_Unsave_Clicked);
}

void UUI_GraphicsUnsaveConfirm::B_Unsave_Clicked()
{
	FUserInterfaceStatics::GetMenuFromTop<UUI_Graphics_Settings>(1)->UnsaveSettings();
	FUserInterfaceStatics::PopMenu(2);
}
