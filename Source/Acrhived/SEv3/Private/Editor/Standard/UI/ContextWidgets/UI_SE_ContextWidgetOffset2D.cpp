#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidgetOffset2D.h"

#include "PortalSolverTypes.h"
#include "Components/SpinBox.h"
#include "Editor/Standard/StandardEditorUtilities.h"

void UUI_SE_ContextWidgetOffset2D::SetupBinding(const FStandardEditorDataProperty& InInfo)
{
	Super::SetupBinding(InInfo);

	FOffset2D Offset2D = StandardEditorUtilities::Unpack<FOffset2D>(GetValue());
	
	SB_X->SetValue(Offset2D.X);
	SB_X->OnValueCommitted.AddDynamic(this, &UUI_SE_ContextWidgetOffset2D::SB_X_Changed);
	
	SB_Y->SetValue(Offset2D.Y);
	SB_Y->OnValueCommitted.AddDynamic(this, &UUI_SE_ContextWidgetOffset2D::SB_Y_Changed);
}

void UUI_SE_ContextWidgetOffset2D::SB_X_Changed(float NewValue, ETextCommit::Type CommitMethod)
{
	FOffset2D Offset2D = StandardEditorUtilities::Unpack<FOffset2D>(GetValue());
	Offset2D.X = static_cast<int>(NewValue);
	SetValue(StandardEditorUtilities::Pack(Offset2D));
	OnElementChanged();
}

void UUI_SE_ContextWidgetOffset2D::SB_Y_Changed(float NewValue, ETextCommit::Type CommitMethod)
{
	FOffset2D Offset2D = StandardEditorUtilities::Unpack<FOffset2D>(GetValue());
	Offset2D.Y = static_cast<int>(NewValue);
	SetValue(StandardEditorUtilities::Pack(Offset2D));
	OnElementChanged();
}
