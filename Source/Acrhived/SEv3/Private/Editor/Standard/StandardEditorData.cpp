// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/StandardEditorData.h"

#include "Editor/Standard/StandardEditorStructures.h"

bool FStandardEditorDataSizeBox::Intersects(
	const FStandardEditorCoreLocation& LocationA, EStandardEditorAxis AxisA, FStandardEditorDataSizeBox SizeBoxA,
	const FStandardEditorCoreLocation& LocationB, EStandardEditorAxis AxisB, FStandardEditorDataSizeBox SizeBoxB)
{
	if(SizeBoxA.IsZero() || SizeBoxB.IsZero()) return false;
	
	SizeBoxA.Transform(AxisA);
	SizeBoxB.Transform(AxisB);
	
	FIntVector MinA = SizeBoxA.GetMin() + LocationA.ToIntLocation();
	FIntVector MaxA = SizeBoxA.GetMax() + LocationA.ToIntLocation();
	FIntVector MinB = SizeBoxB.GetMin() + LocationB.ToIntLocation();
	FIntVector MaxB = SizeBoxB.GetMax() + LocationB.ToIntLocation();
	
	return 
		(MinA.X <= MaxB.X && MaxA.X >= MinB.X) &&
		(MinA.Y <= MaxB.Y && MaxA.Y >= MinB.Y) &&
		(MinA.Z <= MaxB.Z && MaxA.Z >= MinB.Z);
}

void FStandardEditorDataSizeBox::DrawDebugSizeBox(UWorld* World, const FStandardEditorCoreLocation& Location, EStandardEditorAxis Axis, FStandardEditorDataSizeBox SizeBox, FColor Color, bool bPersistentLines)
{
	if(SizeBox.IsZero()) return;
	SizeBox.Transform(Axis);
	DrawDebugBox(World, Location.ToWorldLocation() + SizeBox.GetCenter() * 200, (SizeBox.GetExtents() * 200) + 100, Color, bPersistentLines);
};
