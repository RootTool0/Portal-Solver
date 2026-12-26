// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Singleplayer.h"

#include "PortalSolverTemplates.h"
#include "Settings/PortalSolverSettings.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/LocalizationStatics.h"
#include "GameCore/PortalSolver.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"

#define UI_SINGLEPLAYER_INIT_BUTTON(ButtonName) \
if(ButtonName) \
{ \
	ButtonName->OnClicked.AddDynamic(this, &UUI_Singleplayer::ButtonName ## _Click); \
	ButtonName->InitButtonCursorImage(Button_Cursor_Image); \
}

void UUI_Singleplayer::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Singleplayer::Back_Button_Click);
	if(Play_Button) Play_Button->OnClicked.AddDynamic(this, &UUI_Singleplayer::Play_Button_Click);
	//if(SpeedrunMode_CheckBox) SpeedrunMode_CheckBox->OnCheckStateChanged.AddDynamic(this, &UUI_Singleplayer::SpeedrunMode_CheckBox_State);
	
	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_1_Button);
	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_2_Button);
	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_3_Button);
	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_4_Button);
//	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_5_Button);
//	UI_SINGLEPLAYER_INIT_BUTTON(Alpha_6_Button);
	
	Alpha_1_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 1); // 1
	Alpha_2_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 2); // 2
	Alpha_3_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 3); // 3
	Alpha_4_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 4); // 4
//	Alpha_5_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 5); // 5
//	Alpha_6_Button->SetIsEnabled(FPortalSolverSettings::Available_Chapters >= 5); // 6
	
	UpdateLevel();
}

void UUI_Singleplayer::ShowLevel(ELevelName NewSelectedLevel)
{
	if(NewSelectedLevel == SelectedLevel) return;
	SelectedLevel = NewSelectedLevel;
	UpdateLevel();
}

void UUI_Singleplayer::UpdateLevel()
{
	const FString StringLevelName = FLevelLoaderStatics::LevelNameToString(SelectedLevel);
	TB_LevelTitle      ->SetText(FLocalizationStatics::GetLocalizedText(StringLevelName + "_title"));
	TB_LevelDescription->SetText(FLocalizationStatics::GetLocalizedText(StringLevelName + "_desc" ));
	Image_Thumb        ->GetDynamicMaterial()->SetTextureParameterValue(L"Texture", PortalSolverTemplates::LoadAsset<UTexture2D>(*FString::Printf(L"/Game/UI/MainMenu/Previews/T_Level_%i.T_Level_%i", SelectedLevel, SelectedLevel)));
}

void UUI_Singleplayer::Play_Button_Click()
{
	UPortalSolver::LevelType = ELevelType::Game;
	FLevelLoaderStatics::LoadLevel(SelectedLevel);
}

void UUI_Singleplayer::Back_Button_Click()
{
	FUserInterfaceStatics::PopMenu();
}
