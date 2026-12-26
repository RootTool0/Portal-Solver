// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Language_Disclaimer.h"

#include "Settings/PortalSolverSettings.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Misc/ConfigCacheIni.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Language_Disclaimer::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Russian)
	{
		B_Russian->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::B_Russian_Hover);
		B_Russian->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
	}
	if(B_English)
	{
		B_English->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::B_English_Hover);
		B_English->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
	}
//	if(B_German)
//	{
//		B_German->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::B_German_Hover);
//		B_German->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
//	}
//	if(B_Belorussian)
//	{
//		B_Belorussian->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::B_Belorussian_Hover);
//		B_Belorussian->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
//	}
//	if(B_Spanish)
//	{
//		B_Spanish->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::B_Spanish_Hover);
//		B_Spanish->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
//	}
	//if(B_Ukrainian)
	//{
	//	B_Ukrainian->OnHovered.AddDynamic(this, &UUI_Language_Disclaimer::Ukrainian_Button_Hover);
	//	B_Ukrainian->OnClicked.AddDynamic(this, &UUI_Language_Disclaimer::ClickAndSelfClose);
	//}
}

void UUI_Language_Disclaimer::B_Russian_Hover()     { FPortalSolverSettings::Choiced_Language = ELanguage::Russian,     DisclaimerText->SetText(FText::FromString(L"Русский Язык")); }
void UUI_Language_Disclaimer::B_English_Hover()     { FPortalSolverSettings::Choiced_Language = ELanguage::English,     DisclaimerText->SetText(FText::FromString(L"English")); }
// void UUI_Language_Disclaimer::B_German_Hover()      { FPortalSolverSettings::Choiced_Language = ELanguage::German,      DisclaimerText->SetText(FText::FromString(L"Deutsch [W.I.P]")); }
// void UUI_Language_Disclaimer::B_Belorussian_Hover() { FPortalSolverSettings::Choiced_Language = ELanguage::Belorussian, DisclaimerText->SetText(FText::FromString(L"Беларускі")); }
// void UUI_Language_Disclaimer::B_Spanish_Hover()     { FPortalSolverSettings::Choiced_Language = ELanguage::Spanish,     DisclaimerText->SetText(FText::FromString(L"Español")); }

void UUI_Language_Disclaimer::ClickAndSelfClose()
{
	FLocalizationStatics::LoadLocalization();
	FUserInterfaceStatics::SetRootMenu(EUserMenu::PS_Disclaimer);
}
