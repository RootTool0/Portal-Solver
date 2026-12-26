#include "Editor/Standard/UI/UI_SE_ContextMenu.h"

#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"
#include "Components/VerticalBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"
#include "Editor/Standard/Engine/StandardEditorEngineUI.h"
#include "GameCore/PortalSolverStorage.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_ContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Connect) B_Connect->OnClicked.AddDynamic(this, &UUI_SE_ContextMenu::Connect_Clicked);
}

void UUI_SE_ContextMenu::Connect_Clicked()
{
	FStandardEditorEngineCore::OnContextMenuConnectTo();
}

void UUI_SE_ContextMenu::SetupElement(FStandardEditorCoreElement* InStandardEditorElement)
{
	WidgetVerticalBox->ClearChildren();
	
	const auto DataProperties = FStandardEditorEngineData::GetElementData(InStandardEditorElement->Class).Properties;
	for(uint8 i = 0; i < STANDARD_EDITOR_DATA_PROPETIES_NUM; ++i)
	{
		if(TSubclassOf<UUserWidget> ContextWidgetBaseAsset = FStandardEditorEngineUI::GetWidgetClass(DataProperties[i].Type))
		{			
			UUI_SE_ContextWidgetBase* ContextWidgetBase = CreateWidget<UUI_SE_ContextWidgetBase>(UPortalSolverStorage::World.Get(), ContextWidgetBaseAsset);
			ContextWidgetBase->SetupBinding(DataProperties[i], InStandardEditorElement->Properties[i]);
			WidgetVerticalBox->AddChild(ContextWidgetBase);
		}
	}
}

bool UUI_SE_ContextMenu::IsCursorInside()
{
	return GetCachedGeometry().IsUnderLocation(FSlateApplication::Get().GetCursorPos());
}
