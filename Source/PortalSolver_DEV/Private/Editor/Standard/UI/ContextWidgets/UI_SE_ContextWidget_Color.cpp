// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Color.h"

#include "Components/Border.h"
#include "Components/SpinBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_ContextWidget_Color::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	Super::InitializeBinding(InValueOffset, InValuePtr);
	
	SB_R->SetValue(FColor(Value<uint32>()).R);
	SB_R->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_Color::SB_R_Changed);
	
	SB_G->SetValue(FColor(Value<uint32>()).G);
	SB_G->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_Color::SB_G_Changed);
	
	SB_B->SetValue(FColor(Value<uint32>()).B);
	SB_B->OnValueChanged.AddDynamic(this, &UUI_SE_ContextWidget_Color::SB_B_Changed);
	UpdateColor();
}

void UUI_SE_ContextWidget_Color::SB_R_Changed(float InValue)
{
	FColor Color = FColor(Value<uint32>());
	Color.R = InValue;
	Value<uint32>() = Color.DWColor();
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
	UpdateColor();
}

void UUI_SE_ContextWidget_Color::SB_G_Changed(float InValue)
{
	FColor Color = FColor(Value<uint32>());
	Color.G = InValue;
	Value<uint32>() = Color.DWColor();
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
	UpdateColor();
}

void UUI_SE_ContextWidget_Color::SB_B_Changed(float InValue)
{
	FColor Color = FColor(Value<uint32>());
	Color.B = InValue;
	Value<uint32>() = Color.DWColor();
	FStandardEditorEngineCore::OnElementContextMenuValueChanged();
	UpdateColor();
}

void UUI_SE_ContextWidget_Color::UpdateColor()
{
	FColor Color = FColor(Value<uint32>());
	Color.A = 255;
	B_Result->SetBrushColor(Color);
}
