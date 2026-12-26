// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Timer.h"

#include "Components/ComboBoxString.h"
#include "Components/SpinBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_Timer::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	CBS_Widget->SetSelectedIndex(Value<uint32>() & 3);
	
	CBS_Widget->OnSelectionChanged.AddDynamic(this, &UUI_SE_ContextWidget_Timer::CBS_Widget_Changed);
	
	SB_Widget->SetValue((Value<uint32>() & 508) >> 2); // 111111100
	SB_Widget->SetEnableSlider((Value<uint32>() & 3) == 2);
	SB_Widget->SetIsEnabled((Value<uint32>() & 3) == 2);
	SB_Widget->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_Timer::SB_Widget_Changed);
}

void UUI_SE_ContextWidget_Timer::CBS_Widget_Changed(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	Value<uint32>() &= ~3;
	Value<uint32>() |= CBS_Widget->GetSelectedIndex() & 3;
	SB_Widget->SetEnableSlider((Value<uint32>() & 3) == 2);
	SB_Widget->SetIsEnabled((Value<uint32>() & 3) == 2);
	
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
}

void UUI_SE_ContextWidget_Timer::SB_Widget_Changed(float InValue)
{
	Value<uint32>() &= ~508;
	Value<uint32>() |= FMath::Clamp(FMath::RoundToInt(InValue), 0, 127) << 2;
	
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
}
