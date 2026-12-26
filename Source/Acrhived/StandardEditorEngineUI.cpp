#include "Editor/Standard/Engine/StandardEditorEngineUI.h"

#include "PortalSolverUtilities.h"
#include "Editor/Standard/StandardEditorEnums.h"
#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/UI_SE_HUD.h"
#include "Editor/Standard/UI/UI_SE_SpawnMenu.h"
#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"

void FStandardEditorEngineUI::Init(UStandardEditorEngineCore* InStandardEditorEngineCore)
{
	StandardEditorEngineCore = InStandardEditorEngineCore;

}

TSubclassOf<UUI_SE_SpawnWidget> FStandardEditorEngineUI::GetSpawnWidgetAsset()
{
	return SpawnWidgetAsset;
}

TSubclassOf<UUI_SE_ContextWidgetBase> FStandardEditorEngineUI::GetContextWidgetAsset(EStandardEditorDataProperty Type)
{
	uint8 Index = static_cast<uint8>(Type);
	return ContextWidgetAssets.IsValidIndex(Index) ? ContextWidgetAssets[Index] : nullptr;
}

void FStandardEditorEngineUI::CloseSpawnMenu()
{
	SpawnMenu->SetOpenState(false);
}
