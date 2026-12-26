// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverTypes.h"
#include "StandardEditorEnums.h"

namespace StandardEditorUtilities
{
	template<typename T>
	static uint32 Pack(T InValue);
	
	template<> inline uint32 Pack<bool      >(bool      InValue) { return InValue ? 1 : 0; }
	template<> inline uint32 Pack<int8      >(int8      InValue) { return static_cast<uint32>(InValue); }
	template<> inline uint32 Pack<uint8     >(uint8     InValue) { return static_cast<uint32>(InValue); }
	template<> inline uint32 Pack<int32     >(int32     InValue) { return static_cast<uint32>(InValue); }
	template<> inline uint32 Pack<FColor    >(FColor    InValue) { return InValue.DWColor(); }
	template<> inline uint32 Pack<FOffset2D >(FOffset2D InValue) { return FOffset2D::Pack(InValue); }
	
	template<typename T>
	static T Unpack(uint32 InValue);
	
	template<> inline bool      Unpack<bool     >(uint32 InValue) { return (InValue != 0); }
	template<> inline int8      Unpack<int8     >(uint32 InValue) { return static_cast<int8>(InValue & 0xFF); }
	template<> inline uint8     Unpack<uint8    >(uint32 InValue) { return static_cast<uint8>(InValue & 0xFF); }
	template<> inline int32     Unpack<int32    >(uint32 InValue) { return static_cast<int32>(InValue); }
	template<> inline FColor    Unpack<FColor   >(uint32 InValue) { return FColor(InValue); }
	template<> inline FOffset2D Unpack<FOffset2D>(uint32 InValue) { return FOffset2D::Unpack(InValue); }

	static FIntVector AxisToDirectionTable[6] =
	{
		FIntVector( 1,  0,  0),
		FIntVector(-1,  0,  0),
		FIntVector( 0,  1,  0),
		FIntVector( 0, -1,  0),
		FIntVector( 0,  0,  1),
		FIntVector( 0,  0, -1)
	};

	// inline FIntVector IndexToDirection(uint8 Index) { return IndexToDirectionTable[Index]; }
	inline FIntVector AxisToDirection(EStandardEditorAxis Axis) { return AxisToDirectionTable[static_cast<uint8>(Axis)]; }
	
	static EStandardEditorAxis AxisToAdjacentTable[6][4] =
	{
		{EStandardEditorAxis::PositiveY, EStandardEditorAxis::NegativeY, EStandardEditorAxis::PositiveZ, EStandardEditorAxis::NegativeZ}, // +X
		{EStandardEditorAxis::PositiveY, EStandardEditorAxis::NegativeY, EStandardEditorAxis::PositiveZ, EStandardEditorAxis::NegativeZ}, // -X
		{EStandardEditorAxis::PositiveX, EStandardEditorAxis::NegativeX, EStandardEditorAxis::PositiveZ, EStandardEditorAxis::NegativeZ}, // +Y
		{EStandardEditorAxis::PositiveX, EStandardEditorAxis::NegativeX, EStandardEditorAxis::PositiveZ, EStandardEditorAxis::NegativeZ}, // -Y
		{EStandardEditorAxis::PositiveY, EStandardEditorAxis::NegativeY, EStandardEditorAxis::PositiveX, EStandardEditorAxis::NegativeX}, // +Z
		{EStandardEditorAxis::PositiveY, EStandardEditorAxis::NegativeY, EStandardEditorAxis::PositiveX, EStandardEditorAxis::NegativeX}  // -Z
	};
	
	inline TArrayView<EStandardEditorAxis> AxisToAdjacent(EStandardEditorAxis Axis) { return TArrayView<EStandardEditorAxis>(AxisToAdjacentTable[static_cast<uint8>(Axis)], 4); }
	
	static EStandardEditorAxis AxisToInvertedTable[6] =
	{
		EStandardEditorAxis::NegativeX, // +X
		EStandardEditorAxis::PositiveX, // -X
		EStandardEditorAxis::NegativeY, // +Y
		EStandardEditorAxis::PositiveY, // -Y
		EStandardEditorAxis::NegativeZ, // +Z
		EStandardEditorAxis::PositiveZ  // -Z
	};

	inline EStandardEditorAxis AxisToInverted(EStandardEditorAxis Axis) { return AxisToInvertedTable[static_cast<uint8>(Axis)]; }
}
