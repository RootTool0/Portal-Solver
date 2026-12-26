// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

enum class EStandardEditorClass : uint8
{
	Wall = 0,
	
	EntryElevatorElement,
	ExitElevatorElement,
	
	DoorElement,
	ButtonElement,
	
	LaserTXElement,
	LaserRXElement,
	LaserRelayElement,
	
	Count
};

enum class EStandardEditorAxis : uint8
{
	PositiveX = 0,
	NegativeX = 1,
	PositiveY = 2,
	NegativeY = 3,
	PositiveZ = 4,
	NegativeZ = 5
};

enum class EStandardEditorMaterial : uint8
{
	Wall_White_Small,
	Wall_White_Medium,
	Wall_White_Double,
	Wall_White_Big,
	Wall_White_AbsoluteScience,

	Wall_Black_Small,
	Wall_Black_Medium,
	Wall_Black_Big,

	Floor_White,
	Floor_Black,

	Count
};
