// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Disclaimer.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"


void UUI_Disclaimer::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Continue) B_Continue->OnClicked.AddDynamic(this, &UUI_Disclaimer::Continue_Click);
	
	TB_Disclaimer->SetText(FText::FromString(FLocalizationStatics::GetLocalizedString("Disclaimer_Text")));
}

void UUI_Disclaimer::Continue_Click()
{
	FUserInterfaceStatics::SetRootMenu(EUserMenu::PS_MainMenu);
}
