// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "StandardEditorEnums.h"

struct FStandardEditorCoreLocation;
enum class EStandardEditorClass : uint8;
;

#define STANDARD_EDITOR_DATA_PROPETIES_NUM 4

// -Data - статичные данные о элементах (информация о них)

enum class EStandardEditorDataProperty  : uint8 { None = 0, Bool, Int8, Color, Offset2D, Count };
enum class EStandardEditorDataDirection : uint8 { None, Input, Output };

struct FStandardEditorDataProperty
{
	
public:
	EStandardEditorDataProperty Type;
	uint32 DefaultValue;
	FName DisplayName;
};

struct FStandardEditorDataSizeBox
{
	
public:
	// bool bHasSelfCollision = true;
	FIntVector PointA;
	FIntVector PointB;
	
	FIntVector GetMin() const { return FIntVector(FMath::Min(PointA.X, PointB.X), FMath::Min(PointA.Y, PointB.Y), FMath::Min(PointA.Z, PointB.Z)); }
	FIntVector GetMax() const { return FIntVector(FMath::Max(PointA.X, PointB.X), FMath::Max(PointA.Y, PointB.Y), FMath::Max(PointA.Z, PointB.Z)); }
	bool IsZero() { return PointA.IsZero() && PointB.IsZero(); } 

	FVector GetCenter() const { return FVector((PointA.X + PointB.X) * 0.5f, (PointA.Y + PointB.Y) * 0.5f, (PointA.Z + PointB.Z) * 0.5f); }
	FVector GetSize() const { return FVector(FMath::Abs(PointA.X - PointB.X), FMath::Abs(PointA.Y - PointB.Y), FMath::Abs(PointA.Z - PointB.Z)); }
	FVector GetExtents() const { return GetSize() * 0.5f; }
	
	void Transform(EStandardEditorAxis Axis) { RotatePoint(Axis, PointA); RotatePoint(Axis, PointB); }
	
	static bool Intersects(
		const FStandardEditorCoreLocation& LocationA, EStandardEditorAxis AxisA, FStandardEditorDataSizeBox SizeBoxA,
		const FStandardEditorCoreLocation& LocationB, EStandardEditorAxis AxisB, FStandardEditorDataSizeBox SizeBoxB);
	
	static void DrawDebugSizeBox(UWorld* World, const FStandardEditorCoreLocation& Location, EStandardEditorAxis Axis, FStandardEditorDataSizeBox SizeBox, FColor Color, bool bPersistentLines = true);
	
private:
	static void RotatePoint(EStandardEditorAxis Axis, FIntVector& Vector)
	{
		switch(Axis)
		{
		case EStandardEditorAxis::PositiveX: Vector = FIntVector(-Vector.X, -Vector.Y,  Vector.Z); break;
		case EStandardEditorAxis::NegativeX: Vector = FIntVector( Vector.X,  Vector.Y,  Vector.Z); break;
		case EStandardEditorAxis::PositiveY: Vector = FIntVector( Vector.Y, -Vector.X,  Vector.Z); break;
		case EStandardEditorAxis::NegativeY: Vector = FIntVector(-Vector.Y,  Vector.X,  Vector.Z); break;
		case EStandardEditorAxis::PositiveZ: Vector = FIntVector( Vector.Y, -Vector.Z, -Vector.X); break;
		case EStandardEditorAxis::NegativeZ: Vector = FIntVector(-Vector.Y,  Vector.Z,  Vector.X); break;
		}
	}
};

struct FStandardEditorData
{
	
public:
	FStandardEditorData() = default;
	
	explicit FStandardEditorData
	(
		FSoftClassPath InClass,
		FString InFrontPath, FTransform InFrontTransformOffset,
		FString InBackPath, FTransform InBackTransformOffset,
		TStaticArray<FStandardEditorDataProperty, STANDARD_EDITOR_DATA_PROPETIES_NUM> InProperties, FStandardEditorDataSizeBox InSizeBox,
		FString InIconPath, FName InDisplayName,
		EStandardEditorDataDirection InDirection, int8 InDefaultState
	) :
		Class(InClass),
		Front(FSoftObjectPath(InFrontPath)),
		Back(FSoftObjectPath(InBackPath)),
		Icon(FSoftObjectPath(InIconPath)),
		FrontTransformOffset(InFrontTransformOffset),
		BackTransformOffset(InBackTransformOffset),
		SizeBox(InSizeBox),
		Properties(InProperties),
		DisplayName(InDisplayName),
		Direction(InDirection),
		DefaultState(InDefaultState)
	{}

	TSoftClassPtr<AActor> Class;
	TSoftObjectPtr<UStaticMesh> Front;
	TSoftObjectPtr<UStaticMesh> Back;
	TSoftObjectPtr<UTexture2D> Icon;
	
	FTransform FrontTransformOffset;
	FTransform BackTransformOffset;
	FStandardEditorDataSizeBox SizeBox;
	
	TStaticArray<FStandardEditorDataProperty, STANDARD_EDITOR_DATA_PROPETIES_NUM> Properties;
	FName DisplayName;
	
	EStandardEditorDataDirection Direction;
	int8 DefaultState;
};
