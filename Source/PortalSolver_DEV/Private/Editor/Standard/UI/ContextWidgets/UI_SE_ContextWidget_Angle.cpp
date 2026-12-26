// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Angle.h"

#include "Components/ComboBoxString.h"
#include "Components/SpinBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_Angle::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	SB_Widget->SetValue((Value<uint32>() & (255 << ValueOffset)) >> ValueOffset);
	SB_Widget->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_Angle::SB_Widget_Changed);
}

void UUI_SE_ContextWidget_Angle::SB_Widget_Changed(float InValue)
{
	Value<uint32>() &= ~(255 << ValueOffset);
	Value<uint32>() |= FMath::RoundToInt(InValue) << ValueOffset;
	
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
}
