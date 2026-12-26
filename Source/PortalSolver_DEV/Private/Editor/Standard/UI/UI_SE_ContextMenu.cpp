#include "Editor/Standard/UI/UI_SE_ContextMenu.h"

#include "PortalSolverTemplates.h"
#include "Components/VerticalBox.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineUI.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_WallMaterial.h"
#include "GameCore/PortalSolver.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_ContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Connect) B_Connect->OnClicked.AddDynamic(this, &UUI_SE_ContextMenu::B_Connect_Clicked);
}

FReply UUI_SE_ContextMenu::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if(!InGeometry.IsUnderLocation(InMouseEvent.GetScreenSpacePosition()))
		RemoveFromParent();
	
	return FReply::Handled();
}

void UUI_SE_ContextMenu::B_Connect_Clicked()
{
	FStandardEditorEngineCore::OnContextMenuConnect();
}

UUI_SE_ContextWidget_Base* UUI_SE_ContextMenu::CreateContextWidget(EUserWidget InUserWidget)
{	
	UUI_SE_ContextWidget_Base* ContextWidgetBase = CreateWidget<UUI_SE_ContextWidget_Base>(GPortalSolver->GetWorld(), FUserInterfaceStatics::GetWidgetClass(InUserWidget));
	
	ContextWidgetBase->SetDesiredSizeInViewport(ContextWidgetSize);
	ContextWidgetBase->SetPadding(ContextWidgetPadding);
	VB_Widgets->AddChild(ContextWidgetBase);
	FUserInterfaceStatics::UpdateWidgetTreeColorTheme(ContextWidgetBase->WidgetTree);
	
	return ContextWidgetBase;
}

void UUI_SE_ContextMenu::InitializeFromStaticFace(FStandardEditorStaticFace& InStandardEditorStaticFace)
{
	B_Connect->SetVisibility(ESlateVisibility::Hidden);
	
	UUI_SE_ContextWidget_WallMaterial* ContextWidgetMaterial = CreateWidget<UUI_SE_ContextWidget_WallMaterial>(GPortalSolver->GetWorld(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_ContextWidget_WallMaterial));
	ContextWidgetMaterial->InitializeBinding(0, &InStandardEditorStaticFace.Material);
	
	VB_Widgets->AddChild(ContextWidgetMaterial);
	FUserInterfaceStatics::UpdateWidgetTreeColorTheme(ContextWidgetMaterial->WidgetTree);
}
