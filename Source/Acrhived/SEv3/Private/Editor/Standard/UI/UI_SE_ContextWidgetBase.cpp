#include "Editor/Standard/UI/UI_SE_ContextWidgetBase.h"

#include "Components/TextBlock.h"
#include "Editor/Standard/StandardEditorData.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidgetBase::SetupBinding(const FStandardEditorDataProperty& InDataProperty, uint32& InValue)
{
	Value = &InValue;
	
	TB_DisplayName->SetText(FText::FromName(InDataProperty.DisplayName));
	SetupBinding(InDataProperty);
}

void UUI_SE_ContextWidgetBase::OnElementChanged()
{
	FStandardEditorEngineCore::OnContextMenuElementChanged();
}
