// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineUI.h"

#include "Blueprint/UserWidget.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/UI_SE_HUD.h"
#include "GameCore/PortalSolver.h"
#include "Statics/UserInterfaceStatics.h"

void FStandardEditorEngineUI::Initialize()
{
	UI_SE_HUD = CreateWidget<UUI_SE_HUD>(GPortalSolver->GetWorld(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_HUD));
	FUserInterfaceStatics::UpdateWidgetTreeColorTheme(UI_SE_HUD->WidgetTree);
	UI_SE_HUD->AddToViewport(-2);
}

void FStandardEditorEngineUI::InitializeContextMenu()
{
	// float MouseX, MouseY;
	// UPortalSolver::PlayerController->GetMousePosition(MouseX, MouseY);
	
	UI_SE_ContextMenu = CreateWidget<UUI_SE_ContextMenu>(GPortalSolver->GetWorld(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextMenu));
	UI_SE_ContextMenu->AddToViewport(-2);
	FUserInterfaceStatics::UpdateWidgetTreeColorTheme(UI_SE_ContextMenu->WidgetTree);
	
	UI_SE_ContextMenu->SetPositionInViewport(FStandardEditorEngineCore::GetMousePosition(), true);
}

/*
const TSubclassOf<UUserWidget>& FStandardEditorEngineUI::GetWidgetClass(EStandardEditorDataProperty Type)
{
	switch(Type)
	{
	default:
	case EStandardEditorDataProperty::Bool:     return FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextWidget_Bool);
	case EStandardEditorDataProperty::Int8:     return FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextWidget_Int8);
	case EStandardEditorDataProperty::Color:    return FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextWidget_Color);
	case EStandardEditorDataProperty::Offset2D: return FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextWidget_Offset2D);
	}
}
*/
