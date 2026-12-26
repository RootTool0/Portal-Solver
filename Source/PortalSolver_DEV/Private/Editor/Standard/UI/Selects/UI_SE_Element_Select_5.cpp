// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_5.h"

#include "Components/CanvasPanelSlot.h"

uint8 UUI_SE_Element_Select_5::ProcessResultData(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    const FVector2D Offset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition()) - FVector2D(100);
	
	if(Offset.SizeSquared() <= FMath::Square(75)) return 0;
	
	return FMath::Abs(Offset.X) > FMath::Abs(Offset.Y)
		? (Offset.X > 0 ? 1 : 2)
		: (Offset.Y > 0 ? 3 : 4);
}

void UUI_SE_Element_Select_5::UpdateResultData()
{
	if(UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(Widget->Slot))
		CanvasPanelSlot->SetPosition(DirectionsTable[ResultData] * (ResultData == 0 ? 0.f : 50.f));
}
