// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Confirm.h"

#include "Components/Button.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Confirm::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Confirm::Back_Button_Click);
	if(B_Quit) B_Quit->OnClicked.AddDynamic(this, &UUI_Confirm::B_Quit_Click);
}
