// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_LoadingScreen.h"

#include "PortalSolverTemplates.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolver.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/LocalizationStatics.h"

#define UI_LOADING_SCREEN_MAX_HINTS 18

void UUI_LoadingScreen::NativeConstruct()
{
	Super::NativeConstruct();
	
	LoadingTextLocalized = FLocalizationStatics::GetLocalizedString("LS_Loading");
	
	const FString StringLevelName = FLevelLoaderStatics::LevelNameToString(UPortalSolver::LevelName);
	const uint8 LevelIndex = static_cast<uint8>(UPortalSolver::LevelName);
	const uint8 HintIndex = FMath::RandRange(1, UI_LOADING_SCREEN_MAX_HINTS);
	
	TB_LevelName  ->SetText(FText::FromString(FLocalizationStatics::GetLocalizedString(StringLevelName)));
	TB_Description->SetText(FText::FromString(FLocalizationStatics::GetLocalizedString(FString::Printf(TEXT("%s_desc"), *StringLevelName))));
	TB_LevelNumber->SetText(FText::FromString(                                         FString::Printf(TEXT("%02d"),         LevelIndex)));
	TB_Chapter    ->SetText(FText::FromString(FLocalizationStatics::GetLocalizedString(FString::Printf(TEXT("LS_Chapter%d"), LevelIndex))));
	TB_Hint       ->SetText(FText::FromString(FLocalizationStatics::GetLocalizedString(FString::Printf(TEXT("LS_Hint%d"), HintIndex))));
	
	I_Background->SetBrushFromTexture(PortalSolverTemplates::LoadAsset<UTexture2D>(*FString::Printf(L"/Game/UI/LoadingScreen/Previews/T_level_%i.T_level_%i", LevelIndex, LevelIndex)));
}

#define UI_LOADING_SCREEN_MAX_DOTS 3
void UUI_LoadingScreen::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	uint8 CurrentDotsNum = static_cast<int32>(GetWorld()->GetTimeSeconds()) % UI_LOADING_SCREEN_MAX_DOTS + 1;
	if(PrevDotsNum == CurrentDotsNum) return;
	PrevDotsNum = CurrentDotsNum;
	TB_Loading->SetText(FText::FromString(LoadingTextLocalized + FString::ChrN(CurrentDotsNum, L'.')));
}
