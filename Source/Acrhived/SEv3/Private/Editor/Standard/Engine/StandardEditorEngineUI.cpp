// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineUI.h"

#include "Blueprint/UserWidget.h"
#include "Editor/Standard/StandardEditorData.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/UI_SE_HUD.h"
#include "GameCore/PortalSolverStorage.h"
#include "Statics/UserInterfaceStatics.h"

void FStandardEditorEngineUI::Initialize()
{
	UI_SE_HUD = CreateWidget<UUI_SE_HUD>(UPortalSolverStorage::World.Get(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_HUD));
	UI_SE_HUD->AddToViewport(1);
	
	UI_SE_ContextMenu = CreateWidget<UUI_SE_ContextMenu>(UPortalSolverStorage::World.Get(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextMenu));
	UI_SE_ContextMenu->AddToViewport();
	UI_SE_ContextMenu->SetVisibility(ESlateVisibility::Hidden);
}

void FStandardEditorEngineUI::ShowContextMenu(FStandardEditorCoreElement* InStandardEditorElement)
{
	float MouseX, MouseY;
	UPortalSolverStorage::PlayerController->GetMousePosition(MouseX, MouseY);
	
	UI_SE_ContextMenu->SetPositionInViewport(FVector2D(MouseX, MouseY), true);
	UI_SE_ContextMenu->SetupElement(InStandardEditorElement);
	UI_SE_ContextMenu->SetVisibility(ESlateVisibility::Visible);
}

void FStandardEditorEngineUI::HideContextMenu()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "DestroyContextMenu");
	UI_SE_ContextMenu->SetVisibility(ESlateVisibility::Hidden);
}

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
