// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_WallMaterial.h"

#include "Components/SpinBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_WallMaterial::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	SB_Widget->SetDelta(1.f);
	SB_Widget->SetMinValue(0);
	SB_Widget->SetMaxValue(static_cast<uint8>(EPortalSolverMaterial::Count) - 1);
	SB_Widget->SetValue(static_cast<uint8>(Value<EPortalSolverMaterial>()));
	SB_Widget->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_WallMaterial::SB_Widget_Changed);
}

void UUI_SE_ContextWidget_WallMaterial::SB_Widget_Changed(float InValue)
{
	FStandardEditorEngineCore::OnStaticContextMenuValueChanged(static_cast<EPortalSolverMaterial>(static_cast<uint8>(InValue)));
}
