// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Bool.h"

#include "RegisterUtilities.h"
#include "Components/CheckBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_Bool::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	CB_Widget->SetIsChecked(RegisterUtilities::GetBit(Value<uint32>(), InValueOffset));
	CB_Widget->OnCheckStateChanged.AddDynamic(this, &UUI_SE_ContextWidget_Bool::CB_Widget_Changed);
}

void UUI_SE_ContextWidget_Bool::CB_Widget_Changed(bool bInValue)
{
	RegisterUtilities::SetBit(Value<uint32>(), ValueOffset, CB_Widget->GetCheckedState() == ECheckBoxState::Checked);
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
}
