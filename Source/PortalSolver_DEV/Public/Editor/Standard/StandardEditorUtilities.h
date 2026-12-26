// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "StandardEditorEnums.h"
#include "StandardEditorAliases.h"

namespace StandardEditorUtilities
{
	inline uint8 AxisToIndex(EStandardEditorAxis Axis)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: return 0;
		case EStandardEditorAxis::NegativeX: return 1;
		case EStandardEditorAxis::PositiveY: return 2;
		case EStandardEditorAxis::NegativeY: return 3;
		case EStandardEditorAxis::PositiveZ: return 4;
		case EStandardEditorAxis::NegativeZ: return 5;
		}
	}
	
	inline EStandardEditorAxis AxisToInvertedAxis(EStandardEditorAxis Axis)
	{
		switch (Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: return EStandardEditorAxis::NegativeX;
		case EStandardEditorAxis::NegativeX: return EStandardEditorAxis::PositiveX;
		case EStandardEditorAxis::PositiveY: return EStandardEditorAxis::NegativeY;
		case EStandardEditorAxis::NegativeY: return EStandardEditorAxis::PositiveY;
		case EStandardEditorAxis::PositiveZ: return EStandardEditorAxis::NegativeZ;
		case EStandardEditorAxis::NegativeZ: return EStandardEditorAxis::PositiveZ;
		}
	}
	
	inline EStandardEditorAxis AxisToAdjacentAxis(EStandardEditorAxis Axis, uint8 Index)
	{
		switch(Axis)
		{
		case EStandardEditorAxis::PositiveX:
		case EStandardEditorAxis::NegativeX:
			if(Index == 0) return EStandardEditorAxis::PositiveY;
			if(Index == 1) return EStandardEditorAxis::NegativeY;
			if(Index == 2) return EStandardEditorAxis::PositiveZ;
			if(Index == 3) return EStandardEditorAxis::NegativeZ;
			break;
		case EStandardEditorAxis::PositiveY:
		case EStandardEditorAxis::NegativeY:
			if(Index == 0) return EStandardEditorAxis::PositiveX;
			if(Index == 1) return EStandardEditorAxis::NegativeX;
			if(Index == 2) return EStandardEditorAxis::PositiveZ;
			if(Index == 3) return EStandardEditorAxis::NegativeZ;
			break;
		case EStandardEditorAxis::PositiveZ:
		case EStandardEditorAxis::NegativeZ:
			if(Index == 0) return EStandardEditorAxis::PositiveY;
			if(Index == 1) return EStandardEditorAxis::NegativeY;
			if(Index == 2) return EStandardEditorAxis::PositiveX;
			if(Index == 3) return EStandardEditorAxis::NegativeX;
			break;
		}
		
		return EStandardEditorAxis::PositiveX;
	}
	
	inline FStandardEditorLocation AxisToDirection(EStandardEditorAxis Axis)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: return FStandardEditorLocation( 1,  0,  0);
		case EStandardEditorAxis::NegativeX: return FStandardEditorLocation(-1,  0,  0);
		case EStandardEditorAxis::PositiveY: return FStandardEditorLocation( 0,  1,  0);
		case EStandardEditorAxis::NegativeY: return FStandardEditorLocation( 0, -1,  0);
		case EStandardEditorAxis::PositiveZ: return FStandardEditorLocation( 0,  0,  1);
		case EStandardEditorAxis::NegativeZ: return FStandardEditorLocation( 0,  0, -1);
		}
	}
	
	inline FTransform AxisToDefaultTransform(EStandardEditorAxis Axis)
	{
		switch (Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: return FTransform(FRotator(180,    0, 180), FVector( 100,    0,    0));
		case EStandardEditorAxis::NegativeX: return FTransform(FRotator(180, -180, 180), FVector(-100,    0,    0));
		case EStandardEditorAxis::PositiveY: return FTransform(FRotator(  0,  -90,   0), FVector(   0,  100,    0));
		case EStandardEditorAxis::NegativeY: return FTransform(FRotator(  0,   90,   0), FVector(   0, -100,    0));
		case EStandardEditorAxis::PositiveZ: return FTransform(FRotator(-90,  -90,   0), FVector(   0,    0,  100));
		case EStandardEditorAxis::NegativeZ: return FTransform(FRotator( 90,  -90,   0), FVector(   0,    0, -100));
		}
	}
	
	// +X - Up (Local)
	// +Z - Forward (Local)
	inline FTransform AxisToTransform(EStandardEditorAxis Axis, FStandardEditorLocation Location, int64 Offset)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: return FTransform(FRotator( 90,    0,    0), FVector(Location + FStandardEditorLocation( Offset,       0,       0)));
		case EStandardEditorAxis::NegativeX: return FTransform(FRotator( 90,   90,  -90), FVector(Location + FStandardEditorLocation(-Offset,       0,       0)));
		case EStandardEditorAxis::PositiveY: return FTransform(FRotator( 90,    0,  -90), FVector(Location + FStandardEditorLocation(      0,  Offset,       0)));
		case EStandardEditorAxis::NegativeY: return FTransform(FRotator( 90,    0,   90), FVector(Location + FStandardEditorLocation(      0, -Offset,       0)));
		case EStandardEditorAxis::PositiveZ: return FTransform(FRotator(180,  180,    0), FVector(Location + FStandardEditorLocation(      0,       0,  Offset)));
		case EStandardEditorAxis::NegativeZ: return FTransform(FRotator(  0,    0,    0), FVector(Location + FStandardEditorLocation(      0,       0, -Offset)));
		}
	}
	
	inline int64 AxisToDirectComponent(EStandardEditorAxis Axis, FStandardEditorLocation Location)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: case EStandardEditorAxis::NegativeX: return Location.X;
		case EStandardEditorAxis::PositiveY: case EStandardEditorAxis::NegativeY: return Location.Y;
		case EStandardEditorAxis::PositiveZ: case EStandardEditorAxis::NegativeZ: return Location.Z;
		}
	}
	
	inline FStandardEditorSize AxisToAdjacentComponents(EStandardEditorAxis Axis, FStandardEditorLocation Location)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: case EStandardEditorAxis::NegativeX: return FStandardEditorSize(Location.Y, Location.Z);
		case EStandardEditorAxis::PositiveY: case EStandardEditorAxis::NegativeY: return FStandardEditorSize(Location.X, Location.Z);
		case EStandardEditorAxis::PositiveZ: case EStandardEditorAxis::NegativeZ: return FStandardEditorSize(Location.Y, Location.X);
		}
	}
	
	/*
	inline FStandardEditorLocation AxisToPlane(EStandardEditorAxis Axis, FStandardEditorLocation Location)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: case EStandardEditorAxis::NegativeX: return FStandardEditorLocation(0, Location.Y, Location.Z);
		case EStandardEditorAxis::PositiveY: case EStandardEditorAxis::NegativeY: return FStandardEditorLocation(Location.X, 0, Location.Z);
		case EStandardEditorAxis::PositiveZ: case EStandardEditorAxis::NegativeZ: return FStandardEditorLocation(Location.X, Location.Y, 0);
		}
	}
	*/
	
	/*
	inline FStandardEditorLocation UnprojectFromAdjacentPlane(EStandardEditorAxis Axis, FStandardEditorSize Size)
	{
		switch(Axis)
		{
		default:
		case EStandardEditorAxis::PositiveX: case EStandardEditorAxis::NegativeX: return FStandardEditorLocation(0, Size.X, Size.Y);
		case EStandardEditorAxis::PositiveY: case EStandardEditorAxis::NegativeY: return FStandardEditorLocation(Size.X, 0, Size.Y);
		case EStandardEditorAxis::PositiveZ: case EStandardEditorAxis::NegativeZ: return FStandardEditorLocation(Size.Y, Size.X, 0);
		}
	}
	*/
	
}
