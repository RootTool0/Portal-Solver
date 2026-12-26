#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidgetColor.h"

#include "Components/Image.h"
#include "Editor/Standard/StandardEditorUtilities.h"

void UUI_SE_ContextWidgetColor::SetupBinding(const FStandardEditorDataProperty& InInfo)
{
	Super::SetupBinding(InInfo);
	I_Result->SetBrushTintColor(FSlateColor(StandardEditorUtilities::Unpack<FColor>(GetValue())));
}
