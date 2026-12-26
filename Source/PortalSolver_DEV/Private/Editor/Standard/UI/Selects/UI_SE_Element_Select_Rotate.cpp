// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_Rotate.h"

#include "Editor/Standard/Element/StandardEditorElementStructures.h"

uint8 UUI_SE_Element_Select_Rotate::ProcessResultData(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    const FVector2D Offset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition()) - FVector2D(100);
	
    return FMath::Abs(Offset.X) > FMath::Abs(Offset.Y)
        ? (Offset.X > 0 ? 0 : 1)
        : (Offset.Y > 0 ? 2 : 3);
}

void UUI_SE_Element_Select_Rotate::UpdateResultData()
{
	Widget->SetRenderTransformAngle(FStandardEditorElement::ElementRotationsTable[ResultData & 0x03]);
	
    /*
    if(UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(Widget->Slot))
    	CanvasPanelSlot->SetPosition(DirectionsTable[ResultData & 0x03] * 50.f);
    */
}
