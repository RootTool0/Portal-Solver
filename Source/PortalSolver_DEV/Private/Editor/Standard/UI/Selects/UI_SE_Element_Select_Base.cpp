// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_Base.h"

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

FReply UUI_SE_Element_Select_Base::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (InMouseEvent.GetEffectingButton() != EKeys::LeftMouseButton) return FReply::Unhandled();
    
    bIsDragging = true;
    return FReply::Handled().CaptureMouse(TakeWidget());
}

FReply UUI_SE_Element_Select_Base::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if(InMouseEvent.GetEffectingButton() != EKeys::LeftMouseButton) return FReply::Unhandled();
    
    bIsDragging = false;
    return FReply::Handled().ReleaseMouseCapture();
}

FReply UUI_SE_Element_Select_Base::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if(!bIsDragging) return FReply::Unhandled();
    
    uint8 NewResultData = ProcessResultData(InGeometry, InMouseEvent);
    if(NewResultData == ResultData) return FReply::Unhandled();
    
    ResultData = NewResultData;
    UpdateResultData();
    FStandardEditorEngineCore::OnElementSelectMagicNumberChanged(ResultData);
    
    return FReply::Handled();
}
