// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_LaserColor.h"

#include "Components/ComboBoxString.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_LaserColor::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	switch(Value<ELaserColor>())
	{
	default: break;
	case ELaserColor::Red   : CBS_Widget->SetSelectedIndex(0); break;
	case ELaserColor::Green : CBS_Widget->SetSelectedIndex(1); break;
	case ELaserColor::Blue  : CBS_Widget->SetSelectedIndex(2); break;
	case ELaserColor::Yellow: CBS_Widget->SetSelectedIndex(3); break;
	case ELaserColor::Purple: CBS_Widget->SetSelectedIndex(4); break;
	case ELaserColor::Cyan  : CBS_Widget->SetSelectedIndex(5); break;
	case ELaserColor::White : CBS_Widget->SetSelectedIndex(6); break;
	}
	
	CBS_Widget->OnSelectionChanged.AddDynamic(this, &UUI_SE_ContextWidget_LaserColor::CBS_Widget_Changed);
}

void UUI_SE_ContextWidget_LaserColor::CBS_Widget_Changed(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	switch(CBS_Widget->GetSelectedIndex())
	{
	default: break;
		
	case 0: Value<ELaserColor>() = ELaserColor::Red  ; break;
	case 1: Value<ELaserColor>() = ELaserColor::Green; break;
	case 2: Value<ELaserColor>() = ELaserColor::Blue ; break;
	case 3: Value<ELaserColor>() = ELaserColor::Yellow; break;
	case 4: Value<ELaserColor>() = ELaserColor::Purple; break;
	case 5: Value<ELaserColor>() = ELaserColor::Cyan  ; break;
	case 6: Value<ELaserColor>() = ELaserColor::White; break;
	}
	
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
}
