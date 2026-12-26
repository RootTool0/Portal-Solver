// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "StandardEditorData.h"
#include "StandardEditorEnums.h"
#include "StandardEditorUtilities.h"

;
enum class EStandardEditorClass : uint8;
enum class EEditorType : uint8;

struct FStandardEditorCoreVersion
{
	
public:
	FStandardEditorCoreVersion() : Data(0) {}
	explicit FStandardEditorCoreVersion(uint32 InMajor, uint32 InMinor, uint32 InPatch) : Patch(InPatch), Minor(InMinor), Major(InMajor) {}
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreVersion& StandardEditorCoreVersion) { return Archive << StandardEditorCoreVersion.Data; }
	
	uint32 GetMajor() const { return Major; }
	uint32 GetMinor() const { return Minor; }
	uint32 GetPatch() const { return Patch; }
	
	FString ToString() const { return FString::Printf(TEXT("%u.%u.%u"), GetMajor(), GetMinor(), GetPatch()); }
	
	auto operator<=>(const FStandardEditorCoreVersion& Other) const { return Data <=> Other.Data; }
	
private:
	union
	{
		uint32 Data;
		
		struct
		{
			uint32 Patch : 12;
			uint32 Minor : 10;
			uint32 Major : 10;
		};
	};
};

// TODO: Общий заголовок для всех карт в ПС
struct FStandardEditorCoreHeader
{
	
public:
	FString Name = "MyMap";
	FString Description = "Hello, World!";
	FString Author = "Author";
	FStandardEditorCoreVersion Version = FStandardEditorCoreVersion(2, 0, 0);
	TArray<FColor> Thumbnail;
	
	FStandardEditorCoreHeader() { Thumbnail.SetNumUninitialized(1024 * 1024); /* ResetThumbnail(); */ }
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreHeader& StandardEditorCoreHeader)
	{
		Archive << StandardEditorCoreHeader.Name << StandardEditorCoreHeader.Description << StandardEditorCoreHeader.Author << StandardEditorCoreHeader.Version;
		Archive.Serialize(StandardEditorCoreHeader.Thumbnail.GetData(), StandardEditorCoreHeader.Thumbnail.Num() * sizeof(FColor));
		return Archive;
	}
	friend FArchive& operator<<(FArchive& Ar, const FStandardEditorCoreHeader& StandardEditorCoreHeader) { return Ar << const_cast<FStandardEditorCoreHeader&>(StandardEditorCoreHeader); }
	
	UTexture2D* GetThumbnail() const;
	void SetThumbnail(UTexture2D* InTexture);
	void ResetThumbnail();
	
	void Reset() { Name = ""; Description = ""; Author = ""; ResetThumbnail(); }
	
	FString ToString() const
	{
		return FString::Printf(TEXT("Name: %s | Description: %s | Author: %s | Thumbnail Elements: %d"), 
			*Name, 
			*Description, 
			*Author,
			Thumbnail.Num());
	}
};

struct FStandardEditorCoreGUID
{
	
public:
	uint64 Data;
	
	FStandardEditorCoreGUID() = default;
	explicit FStandardEditorCoreGUID(uint64 InData) : Data(InData) {}
	
	bool operator==(const FStandardEditorCoreGUID& Other) const { return Data == Other.Data; }
	friend uint32 GetTypeHash(const FStandardEditorCoreGUID& Key) { return GetTypeHash(Key.Data); }
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreGUID& StandardEditorCoreGUID) { return Archive << StandardEditorCoreGUID.Data; }
};

struct FStandardEditorCoreConnection
{
	
public:
	FStandardEditorCoreGUID From;
	FStandardEditorCoreGUID To;

	bool operator==(const FStandardEditorCoreConnection& Other) const { return From == Other.From && To == Other.To; }
	friend uint32 GetTypeHash(const FStandardEditorCoreConnection& Key) { return HashCombine(GetTypeHash(Key.From), GetTypeHash(Key.To)); }
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreConnection& StandardEditorConnection) { return Archive << StandardEditorConnection.From << StandardEditorConnection.To; }
};

struct FStandardEditorCoreLocation
{
	
public:
	FStandardEditorCoreLocation() = default;
	// static FStandardEditorCoreLocation FromWorldLocation(FVector InLocation) { return FStandardEditorCoreLocation(FIntVector(InLocation / 200)); }
	
	static FStandardEditorCoreLocation FromIntLocation(FIntVector InLocation) { return FStandardEditorCoreLocation(InLocation); }
	
	FIntVector ToIntLocation() const { return Data; }
	FVector ToWorldLocation() const { return FVector(Data) * 200.f; }
	FVector ToWorldLocation(EStandardEditorAxis Axis) const { return (FVector(Data) * 200.f) + (FVector(StandardEditorUtilities::AxisToDirection(Axis) * 100)); }
	// FVector ToWorldLocation(EStandardEditorAxis Axis) const { return ToWorldLocation() + FVector(StandardEditorUtilities::IndexToDirection(Axis)) * 100; }
	
	FStandardEditorCoreLocation operator+(const FStandardEditorCoreLocation& Other) const { return FStandardEditorCoreLocation(Data + Other.Data); }
	FStandardEditorCoreLocation operator-(const FStandardEditorCoreLocation& Other) const { return FStandardEditorCoreLocation(Data - Other.Data); }
	FStandardEditorCoreLocation& operator*=(const FStandardEditorCoreLocation& Other) { Data *= Other.Data; return *this; }
	
	bool operator==(const FStandardEditorCoreLocation& Other) const { return Data == Other.Data; }
	friend FArchive& operator<<(FArchive& Ar, FStandardEditorCoreLocation& Location) { Ar << Location.Data; return Ar; }
	
	friend uint32 GetTypeHash(const FStandardEditorCoreLocation& Key) {return GetTypeHash(Key.Data); }
	FString ToString() const { return Data.ToString(); }
	
private:
    explicit FStandardEditorCoreLocation(FIntVector InData) : Data(InData) {}
	FIntVector Data;
};

struct FStandardEditorCoreElement
{
	
public:
	TWeakObjectPtr<UStaticMeshComponent> Front = nullptr;
	TWeakObjectPtr<UStaticMeshComponent> Back = nullptr;
	FTransform FaceTransform = FTransform::Identity;
	
	bool bCachedVisible = true;
	FTransform CachedFrontTransform = FTransform::Identity;
	FTransform CachedBackTransform = FTransform::Identity;
	
	EStandardEditorClass Class;
	FStandardEditorCoreGUID GUID;
	EStandardEditorMaterial WallMaterial = EStandardEditorMaterial::Wall_White_Small;
	TStaticArray<uint32, STANDARD_EDITOR_DATA_PROPETIES_NUM> Properties;
	
	FStandardEditorCoreElement() = default;
	~FStandardEditorCoreElement() { VisualDestroy(); }
	
	explicit FStandardEditorCoreElement
	(
		int64 InID,
		EStandardEditorClass InClass,
		EStandardEditorMaterial InWallMaterial,
		TStaticArray<uint32, STANDARD_EDITOR_DATA_PROPETIES_NUM> InProperties
	) :
		Class(InClass),
		GUID(InID),
		WallMaterial(InWallMaterial),
		Properties(InProperties)
	{}
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreElement& StandardEditorElement) { return Archive << StandardEditorElement.Class << StandardEditorElement.GUID << StandardEditorElement.WallMaterial << StandardEditorElement.Properties; }
	
	static void Swap(FStandardEditorCoreElement* InA, FStandardEditorCoreElement* InB)
	{
		::Swap(InA->Class       , InB->Class);
		::Swap(InA->GUID        , InB->GUID);
		::Swap(InA->WallMaterial, InB->WallMaterial);
		::Swap(InA->Properties  , InB->Properties);
	}
	
	void SetClass(EStandardEditorClass InClass);
	
	void VisualSetup(UStaticMeshComponent* InFront, UStaticMeshComponent* InBack, const FTransform& InFaceTransform);
	void VisualUpdate();
	void VisualDestroy();
	void VisualUpdateVisibility(bool bNewVisibility);
	void VisualSetSelected(bool bSelected) { Back->SetCustomPrimitiveDataFloat(35, bSelected ? 1.f : 0.f); }
	
	bool IsClass(EStandardEditorClass InClass) const { return bCachedVisible && InClass == Class; }
	bool IsElevatorClass() const { return IsClass(EStandardEditorClass::EntryElevatorElement) || IsClass(EStandardEditorClass::ExitElevatorElement); }
	
	void Cleanup() { VisualDestroy(); Properties = {}; }
	bool IsValidElement() const { return bCachedVisible && Class != EStandardEditorClass::Wall; }
};

struct FStandardEditorCoreBlock
{
	
public:
	FStandardEditorCoreElement Elements[6] = {}; // +X, -X, +Y, -Y, +Z, -Z
	
	FStandardEditorCoreBlock() = default;
	
	FStandardEditorCoreBlock
	(
		FStandardEditorCoreElement InPositiveX, FStandardEditorCoreElement InNegativeX,
		FStandardEditorCoreElement InPositiveY, FStandardEditorCoreElement InNegativeY,
		FStandardEditorCoreElement InPositiveZ, FStandardEditorCoreElement InNegativeZ
	)
	{
		Elements[0] = InPositiveX; Elements[1] = InNegativeX;
		Elements[2] = InPositiveY; Elements[3] = InNegativeY;
		Elements[4] = InPositiveZ; Elements[5] = InNegativeZ;
	}
	
	      FStandardEditorCoreElement& operator[](EStandardEditorAxis Axis)       { return Elements[static_cast<uint8>(Axis)]; }
	const FStandardEditorCoreElement& operator[](EStandardEditorAxis Axis) const { return Elements[static_cast<uint8>(Axis)]; }
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreBlock& StandardEditorBlock)
	{
		for(FStandardEditorCoreElement& Element : StandardEditorBlock.Elements) Archive << Element;
		return Archive;
	}
	
	EStandardEditorAxis GetAxisByDirection(const FVector& Direction)
	{
		float AbsX = FMath::Abs(Direction.X);
		float AbsY = FMath::Abs(Direction.Y);
		float AbsZ = FMath::Abs(Direction.Z);

		if(AbsX >= AbsY && AbsX >= AbsZ) return (Direction.X >= 0) ? EStandardEditorAxis::PositiveX : EStandardEditorAxis::NegativeX;
		if(AbsY >= AbsX && AbsY >= AbsZ) return (Direction.Y >= 0) ? EStandardEditorAxis::PositiveY : EStandardEditorAxis::NegativeY;
		/*                            */ return (Direction.Z >= 0) ? EStandardEditorAxis::PositiveZ : EStandardEditorAxis::NegativeZ;
	}

	bool HasClass(EStandardEditorClass Class)
	{
		for(const FStandardEditorCoreElement& Element : Elements)
			if(Element.IsClass(Class))
				return true;
		return false;
	}
	
	bool HasElevatorClass() { return HasClass(EStandardEditorClass::EntryElevatorElement) || HasClass(EStandardEditorClass::ExitElevatorElement); }

	void Cleanup() { for(FStandardEditorCoreElement& Element : Elements) Element.Cleanup(); }
};

struct FStandardEditorIteratorContext
{
	const FStandardEditorCoreLocation& Location;
	FStandardEditorCoreBlock& Block;
	EStandardEditorAxis Axis;
	FStandardEditorCoreElement& Element;
};

struct FStandardEditorConstIteratorContext
{
	const FStandardEditorCoreLocation& Location;
	const FStandardEditorCoreBlock& Block;
	EStandardEditorAxis Axis;
	const FStandardEditorCoreElement& Element;
};

struct FStandardEditorIterator
{
	TMap<FStandardEditorCoreLocation, FStandardEditorCoreBlock>::TIterator MapIt;
	uint8 AxisIndex = 0;

	FStandardEditorIterator(TMap<FStandardEditorCoreLocation, FStandardEditorCoreBlock>::TIterator InMapIt) 
		: MapIt(InMapIt), AxisIndex(0) {}

	FStandardEditorIteratorContext operator*() const 
	{ 
		return { MapIt.Key(), MapIt.Value(), (EStandardEditorAxis)AxisIndex, MapIt.Value().Elements[AxisIndex] }; 
	}
    
	bool operator!=(const FStandardEditorIterator& Other) const { return (bool)MapIt; }
	FStandardEditorIterator& operator++() { if(++AxisIndex >= 6) { AxisIndex = 0; ++MapIt; } return *this; }
};

struct FStandardEditorConstIterator
{
	TMap<FStandardEditorCoreLocation, FStandardEditorCoreBlock>::TConstIterator MapIt;
	uint8 AxisIndex = 0;

	FStandardEditorConstIterator(TMap<FStandardEditorCoreLocation, FStandardEditorCoreBlock>::TConstIterator InMapIt) 
		: MapIt(InMapIt), AxisIndex(0) {}

	FStandardEditorConstIteratorContext operator*() const 
	{ 
		return { MapIt.Key(), MapIt.Value(), (EStandardEditorAxis)AxisIndex, MapIt.Value().Elements[AxisIndex] }; 
	}

	bool operator!=(const FStandardEditorConstIterator& Other) const { return (bool)MapIt; }
	FStandardEditorConstIterator& operator++() { if(++AxisIndex >= 6) { AxisIndex = 0; ++MapIt; } return *this; }
};

struct FStandardEditorCoreMap
{
	
public:
	FStandardEditorCoreGUID MaxUsedGUID;
	TMap<FStandardEditorCoreLocation, FStandardEditorCoreBlock> Blocks;
	TSet<FStandardEditorCoreConnection> Connections;
	
	FStandardEditorCoreBlock& operator[](const FStandardEditorCoreLocation& Location)       { return Blocks[Location]; }
	const FStandardEditorCoreBlock& operator[](const FStandardEditorCoreLocation& Location) const { return Blocks[Location]; }
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorCoreMap& StandardEditorMap) { return Archive << StandardEditorMap.MaxUsedGUID << StandardEditorMap.Blocks << StandardEditorMap.Connections; }
	friend FArchive& operator<<(FArchive& Archive, const FStandardEditorCoreMap& StandardEditorMap) { return Archive << const_cast<FStandardEditorCoreMap&>(StandardEditorMap); }
	
	FStandardEditorIterator begin() { return FStandardEditorIterator(Blocks.CreateIterator()); }
	FStandardEditorIterator end()   { return FStandardEditorIterator(Blocks.CreateIterator()); }
	
	FStandardEditorConstIterator begin() const { return FStandardEditorConstIterator(Blocks.CreateConstIterator()); }
	FStandardEditorConstIterator end()   const { return FStandardEditorConstIterator(Blocks.CreateConstIterator()); }
	
	bool FindByID(const FStandardEditorCoreGUID& InGUID, FStandardEditorCoreLocation& OutLocation, EStandardEditorAxis& OutAxis)
	{
		for(auto [Location, _, Axis, Element] : *this)
			if(Element.Class != EStandardEditorClass::Wall && Element.GUID == InGUID)
			{
				OutLocation = Location;
				OutAxis = Axis;
				return true;
			}
		return false;
	}
	
	EStandardEditorClass GetClassByID(const FStandardEditorCoreGUID& InGUID)
	{
		for(auto [Location, _, Axis, Element] : *this)
			if(Element.GUID == InGUID) return Element.Class;
		
		return EStandardEditorClass::Wall;
	}
	
	FStandardEditorCoreGUID GetUniqueGUID()
	{
		return FStandardEditorCoreGUID(++MaxUsedGUID.Data);
	}
	
	void Cleanup()
	{
		for(auto& [Location, StandardEditorBlock] : Blocks) StandardEditorBlock.Cleanup();		
		Blocks.Empty();      
		Connections.Empty();
	}
	
	static FStandardEditorCoreMap GetDefault();
};
