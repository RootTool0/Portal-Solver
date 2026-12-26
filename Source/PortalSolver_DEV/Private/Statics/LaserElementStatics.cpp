// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/LaserElementStatics.h"

#include "Elements/LaserTxElement.h"
#include "Elements/LaserRxElement.h"
#include "Elements/LaserCubeElement.h"
#include "Elements/LaserRelayElement.h"
#include "Elements/LaserPanelElement.h"

#define LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(Array, DeltaTime) \
    for(auto It = Array.CreateIterator(); It; ++It) \
        if(auto* Element = It->Get()) Element->TickLaser(DeltaTime); \
        else It.RemoveCurrent(); \

void FLaserElementStatics::Initialize()
{
	TickHandle = FWorldDelegates::OnWorldTickStart.AddStatic(&FLaserElementStatics::Tick);
}

void FLaserElementStatics::Deinitialize()
{
	FWorldDelegates::OnWorldTickStart.Remove(TickHandle);
}

void FLaserElementStatics::Tick(UWorld* World, ELevelTick TickType, float DeltaTime)
{
	if(!World || TickType == LEVELTICK_ViewportsOnly) return;
	
	LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(LaserPanelElements, DeltaTime);
    LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(LaserTxElements   , DeltaTime);
    LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(LaserRxElements   , DeltaTime);
    LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(LaserCubeElements , DeltaTime);
    LASER_SUBSYSTEM_CLEAN_AND_TICK_ARRAY(LaserRelayElements, DeltaTime);
}

void FLaserElementStatics::RegisterLaserElement(ALaserTxElement*    Element) { if(Element) LaserTxElements   .Add(Element); }
void FLaserElementStatics::RegisterLaserElement(ALaserRxElement*    Element) { if(Element) LaserRxElements   .Add(Element); }
void FLaserElementStatics::RegisterLaserElement(ALaserCubeElement*  Element) { if(Element) LaserCubeElements .Add(Element); }
void FLaserElementStatics::RegisterLaserElement(ALaserRelayElement* Element) { if(Element) LaserRelayElements.Add(Element); }
void FLaserElementStatics::RegisterLaserElement(ALaserPanelElement* Element) { if(Element) LaserPanelElements.Add(Element); }

FLinearColor FLaserElementStatics::ToLinearColor(const ELaserColor& InLaserColor)
{
	return FLinearColor
	(
		FColor
		(
			static_cast<uint8>((static_cast<uint32>(InLaserColor) >> 16) & 0xFF),
			static_cast<uint8>((static_cast<uint32>(InLaserColor) >>  8) & 0xFF),
			static_cast<uint8>((static_cast<uint32>(InLaserColor) >>  0) & 0xFF),
			255
		)
	);
}

ELaserColor FLaserElementStatics::ToLaserColor(const ELaserColorEditor& InLaserColorEditor)
{
	return
		(EnumHasAnyFlags(InLaserColorEditor, ELaserColorEditor::Red  ) ? ELaserColor::Red   : ELaserColor::Black) |
		(EnumHasAnyFlags(InLaserColorEditor, ELaserColorEditor::Green) ? ELaserColor::Green : ELaserColor::Black) |
		(EnumHasAnyFlags(InLaserColorEditor, ELaserColorEditor::Blue ) ? ELaserColor::Blue  : ELaserColor::Black)
	;
}

ELaserColorEditor FLaserElementStatics::ToLaserColorEditor(const ELaserColor& InLaserColor)
{
	return
		(EnumHasAnyFlags(InLaserColor, ELaserColor::Red  ) ? ELaserColorEditor::Red   : ELaserColorEditor::Black) |
		(EnumHasAnyFlags(InLaserColor, ELaserColor::Green) ? ELaserColorEditor::Green : ELaserColorEditor::Black) |
		(EnumHasAnyFlags(InLaserColor, ELaserColor::Blue ) ? ELaserColorEditor::Blue  : ELaserColorEditor::Black)
	;
}
