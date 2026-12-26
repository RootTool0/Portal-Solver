// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"

void UUI_SE_ContextWidget_Base::InitializeBinding(uint8 InValueOffset, void* InValuePtr)
{
	ValueOffset = InValueOffset;
	ValuePtr = InValuePtr;
}
