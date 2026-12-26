#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidgetBool.h"

#include "Components/CheckBox.h"
#include "Editor/Standard/StandardEditorUtilities.h"

void UUI_SE_ContextWidgetBool::SetupBinding(const FStandardEditorDataProperty& InInfo)
{
	Super::SetupBinding(InInfo);
	
	CheckBox->SetIsChecked(StandardEditorUtilities::Unpack<bool>(GetValue()));
	CheckBox->OnCheckStateChanged.AddDynamic(this, &UUI_SE_ContextWidgetBool::CheckBox_State);
}

void UUI_SE_ContextWidgetBool::CheckBox_State(bool bNewState)
{
	SetValue(StandardEditorUtilities::Pack(bNewState));
	OnElementChanged();
}
