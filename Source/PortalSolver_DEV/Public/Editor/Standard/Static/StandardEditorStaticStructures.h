// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverEnums.h"
#include "Editor/Standard/StandardEditorAliases.h"
#include "Editor/Standard/StandardEditorEnums.h"

struct FStandardEditorStaticFace
{
	
public:
	EPortalSolverMaterial Material = EPortalSolverMaterial::Wall_White_Small;
	EPortalSolverMesh Mesh = EPortalSolverMesh::Face;
	
	bool bCachedVisibility = false;
	FTransform CachedTransform;
	TWeakObjectPtr<UStaticMeshComponent> CachedStaticMeshComponent = nullptr;
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorStaticFace& StandardEditorStaticFace) { return Archive << StandardEditorStaticFace.Material << StandardEditorStaticFace.Mesh; ; }
	
	void Create(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis);
	void Destroy();
	
	void SetVisibility(FStandardEditorLocation Location, EStandardEditorAxis Axis, bool bVisibility) { bCachedVisibility = bVisibility; bCachedVisibility ? Create(Location, Axis) : Destroy(); }
	
	void SetMaterial(EPortalSolverMaterial InMaterial) { Material = InMaterial; UpdateMaterial(); }
	void SetMesh(EPortalSolverMesh InMesh) { Mesh = InMesh; UpdateMesh(); }
	void SetTransform(const FTransform& InTransform) { CachedTransform = InTransform; UpdateTransform(); }
	
	void SetRotatedTransform(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis, float InAngle);
	
	void UpdateMaterial();
	void UpdateMesh();
	void UpdateTransform();
	
	void ResetMeshAndTransform(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis);
};

struct FStandardEditorStaticBlock
{
	
public:
	FStandardEditorStaticFace StaticFaces[6] = {};
	UStaticMeshComponent* OutlineStaticMeshComponents[6] = {};
	
	/* */ FStandardEditorStaticFace& operator[](const EStandardEditorAxis& Axis)       { return StaticFaces[static_cast<uint8>(Axis)]; }
	const FStandardEditorStaticFace& operator[](const EStandardEditorAxis& Axis) const { return StaticFaces[static_cast<uint8>(Axis)]; }
	
	friend FArchive& operator<<(FArchive& Archive, FStandardEditorStaticBlock& StandardEditorStatic) { for(int32 i = 0; i < 6; ++i) Archive << StandardEditorStatic.StaticFaces[i]; return Archive; }
	
	// void SetVisibility(FStandardEditorLocation Location, EStandardEditorAxis Axis, bool bVisibility) { bVisibility ? Faces[static_cast<uint8>(Axis)].Create(Location, Axis) : Faces[static_cast<uint8>(Axis)].Destroy(); }
	// void Reset(FStandardEditorLocation Location, EStandardEditorAxis Axis);
	void SpawnOutline(FStandardEditorLocation InLocation);
	void Destroy();

/*
private:
	static UStaticMeshComponent* CreateStaticMeshComponent(FStandardEditorLocation Location, EStandardEditorAxis Axis, FTransform& Transform);
	*/
	
};

struct FStandardEditorStaticMap
{
	
public:
	TMap<FStandardEditorLocation, FStandardEditorStaticBlock> StaticBlocks;
	
	/* */ FStandardEditorStaticBlock* operator[](const FStandardEditorLocation& Location)       { return StaticBlocks.Find(Location); }
	const FStandardEditorStaticBlock* operator[](const FStandardEditorLocation& Location) const { return StaticBlocks.Find(Location); }
	
	friend FArchive& operator<<(FArchive& Archive, /* */ FStandardEditorStaticMap& StandardEditorStaticMap) { return Archive << StandardEditorStaticMap.StaticBlocks; }
	friend FArchive& operator<<(FArchive& Archive, const FStandardEditorStaticMap& StandardEditorStaticMap) { return Archive << const_cast<FStandardEditorStaticMap&>(StandardEditorStaticMap); }
};
