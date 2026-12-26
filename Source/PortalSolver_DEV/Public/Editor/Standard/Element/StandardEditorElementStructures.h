// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "Editor/Standard/StandardEditorAliases.h"
#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_Base.h"

class UUI_SE_SpawnWidget;
enum class EPortalSolverClass : uint8;
enum class EStandardEditorAxis : uint8;
enum class EStandardEditorConnectionDirection : uint8;

class AStandardEditorElementActor;

// Коллизия UE - нужна только для мышки, ЛКМ, чисто Trace Ray
// Коллизия SE - для расчета коллизии м/д элементами в Standard Editor
struct FStandardEditorElement
{
	
public:
	static TPair<FStandardEditorGUID, FStandardEditorElement*> CreateDefault(EPortalSolverClass InClass);
	void ResetRegistersToDefault(EPortalSolverClass InClass);
	
	void InitializeToWorld(FStandardEditorGUID InGUID);
	
	void UpdateLocation();
	void UpdateRegisters();
	bool GetSelectWidget(TSubclassOf<UUI_SE_Element_Select_Base>& OutSelectWidget);
	void InitializeContextMenu();
	
	static bool IsValidAxis(EPortalSolverClass InClass, EStandardEditorAxis InAxis);
	bool IsValidAxis(EStandardEditorAxis InAxis) const { return IsValidAxis(Class, InAxis); }
	
	static FBox GetCollisionBoxAt(uint8 InIndex, EPortalSolverClass InClass, FStandardEditorLocation InLocation, EStandardEditorAxis InAxis, uint8 InMagicNumber);
	FBox GetCollisionBox(uint8 InIndex) const { return GetCollisionBoxAt(InIndex, Class, Location, Axis, MagicNumber); }
	
	bool IsRemovable() const;
	EStandardEditorConnectionDirection GetConnectionDirection() const;
	void SetErrorMaterial(bool bError);
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorElement& StandardEditorElement)
	{
		for(uint8 i = 0; i < 8; ++i) Archive << StandardEditorElement.Registers[i];
		return Archive << StandardEditorElement.Class << StandardEditorElement.Location << StandardEditorElement.Axis << StandardEditorElement.MagicNumber << StandardEditorElement.State;
	}
	
	EPortalSolverClass Class;
	FStandardEditorLocation Location;
	EStandardEditorAxis Axis;
	uint8 MagicNumber = 0;
	int8 State = 0;
	uint32 Registers[8] = {};
	
	TWeakObjectPtr<AStandardEditorElementActor> CachedActor;
	FTransform CachedTransform;
	
	static inline const float ElementRotationsTable[] = { 90, -90, 180, 0 }; // +X, -X, +Y, -Y
};

inline FArchive& operator<<(FArchive& Ar, TUniquePtr<FStandardEditorElement>& ElementPtr)
{
	if(Ar.IsSaving() && ElementPtr.IsValid()) Ar << *ElementPtr;
	if(Ar.IsLoading()) ElementPtr = MakeUnique<FStandardEditorElement>();
	return Ar << *ElementPtr;
}

struct FStandardEditorElementMap
{
	
public:
	TMap<FStandardEditorGUID, FStandardEditorElement> Elements;
	
	/* */ FStandardEditorElement* operator[](const FStandardEditorGUID& StandardEditorGUID)       { return Elements.Find(StandardEditorGUID); }
	const FStandardEditorElement* operator[](const FStandardEditorGUID& StandardEditorGUID) const { return Elements.Find(StandardEditorGUID); }
	
	friend FArchive& operator<<(FArchive& Archive, /* */ FStandardEditorElementMap& StandardEditorElementMap) { return Archive << StandardEditorElementMap.Elements; }
	friend FArchive& operator<<(FArchive& Archive, const FStandardEditorElementMap& StandardEditorElementMap) { return Archive << const_cast<FStandardEditorElementMap&>(StandardEditorElementMap); }
};
