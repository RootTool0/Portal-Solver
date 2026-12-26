// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_8.h"

#include "Components/CanvasPanelSlot.h"

uint8 UUI_SE_Element_Select_8::ProcessResultData(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    const FVector2D Offset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition()) - FVector2D(100);
    
    return FMath::Abs(Offset.X) > FMath::Abs(Offset.Y)
        ? (Offset.X > 0 ? 0 : 1) | (FMath::Abs(Offset.X) > 75 ? 1 << 2 : 0 << 2)
        : (Offset.Y > 0 ? 2 : 3) | (FMath::Abs(Offset.Y) > 75 ? 1 << 2 : 0 << 2);
}

void UUI_SE_Element_Select_8::UpdateResultData()
{
    if(UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(Widget->Slot))
        CanvasPanelSlot->SetPosition(DirectionsTable[ResultData & 0x03] * ((ResultData & 0x04) != 0 ? 100.f : 50.f));
}
