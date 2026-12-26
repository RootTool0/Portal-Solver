// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Challenges.h"

#include "PortalSolverTemplates.h"
#include "Components/Border.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolver.h"
#include "Statics/GameJoltStatics.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/SpeedrunTimerStatics.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"

#define UI_CHALLENGES_INIT_BUTTON(ButtonName) \
if(ButtonName) \
{ \
	ButtonName->OnClicked.AddDynamic(this, &UUI_Challenges::ButtonName ## _Click); \
	ButtonName->InitButtonCursorImage(Button_Cursor_Image); \
}

#define UI_SINGLEPLAYER_ADD_LOCALIZATION(LevelName) \
LocalizedTitles      .Add(FLocalizationStatics::GetLocalizedString(TEXT(LevelName "_title"))); \
LocalizedDescriptions.Add(FLocalizationStatics::GetLocalizedString(TEXT(LevelName "_desc")));

void UUI_Challenges::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Challenges::Back_Button_Click);
	if(Play_Button) Play_Button->OnClicked.AddDynamic(this, &UUI_Challenges::Play_Button_Click);
	
	UI_CHALLENGES_INIT_BUTTON(Challenge_1_Button);
	UI_CHALLENGES_INIT_BUTTON(Challenge_2_Button);
	
	ShowChallenge(0);
	
	WeakThis = this;
	FGameJoltStatics::SpeedrunScoresLoadedCallback = &OnGameJoltSpeedrunScoresLoaded;
	FGameJoltStatics::LoadSpeedrunScores();
	OnGameJoltSpeedrunScoresLoaded();
}

void UUI_Challenges::OnGameJoltSpeedrunScoresLoaded()
{
	if(!WeakThis.IsValid()) return;
	
	FString LeftTextOut  = "";
	FString RightTextOut = "";
	
	for(int32 i = 0; i < FGameJoltStatics::SpeedrunScores.Num(); ++i)
	{
		const FGameJoltScoreData& SpeedrunScore = FGameJoltStatics::SpeedrunScores[i];
		
		LeftTextOut  += FString::Printf(TEXT("#%d | %s\n"), i+1, *SpeedrunScore.Username);
		RightTextOut += SpeedrunScore.ScoreText + "\n";
	}
	
	WeakThis->TB_LeaderBoard_Left ->SetText(FText::FromString(LeftTextOut));
	WeakThis->TB_LeaderBoard_Right->SetText(FText::FromString(RightTextOut));
}

void UUI_Challenges::ShowChallenge(const int8 Index)
{
	if(Index == CurrentIndex) return;
	CurrentIndex = Index;
	
	TB_LevelTitle      ->SetText(FLocalizationStatics::GetLocalizedText("csp_alp" + FString::FromInt(Index + 1) + "_title"));
	TB_LevelDescription->SetText(FLocalizationStatics::GetLocalizedText("csp_alp" + FString::FromInt(Index + 1) + "_desc" ));
	Image_Thumb        ->GetDynamicMaterial()->SetTextureParameterValue(L"Texture", PortalSolverTemplates::LoadAsset<UTexture2D>(*FString::Printf(L"/Game/UI/MainMenu/Previews/T_Level_%i.T_Level_%i", Index + 1, Index + 1)));
	
	B_LeaderBoard_Name  ->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	B_LeaderBoard       ->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TB_LeaderBoard_Name ->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TB_LeaderBoard      ->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TB_LeaderBoard_Left ->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TB_LeaderBoard_Right->SetVisibility(Index == 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UUI_Challenges::Play_Button_Click()
{
	switch(CurrentIndex)
	{
	case 0:
		{
			FSpeedrunTimerStatics::Reset();
			UPortalSolver::LevelType = ELevelType::Game | ELevelType::Speedrun;
			FLevelLoaderStatics::LoadLevel(ELevelName::Beta1);
			break;
		}
	case 1:
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "NothingToShow");
			break;
		}
	default: break;
	}
}

void UUI_Challenges::Back_Button_Click()
{
	FUserInterfaceStatics::PopMenu();
}
