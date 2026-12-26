#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidgetInt8.h"

#include "Components/SpinBox.h"
#include "Editor/Standard/StandardEditorUtilities.h"

void UUI_SE_ContextWidgetInt8::SetupBinding(const FStandardEditorDataProperty& InInfo)
{
	Super::SetupBinding(InInfo);
	
	SpinBox->SetValue(StandardEditorUtilities::Unpack<uint8>(GetValue()));
	SpinBox->OnValueCommitted.AddDynamic(this, &UUI_SE_ContextWidgetInt8::SpinBox_Changed);
}

void UUI_SE_ContextWidgetInt8::SpinBox_Changed(float NewValue, ETextCommit::Type CommitMethod)
{
	SetValue(StandardEditorUtilities::Pack(static_cast<int>(NewValue)));
	OnElementChanged();
}
