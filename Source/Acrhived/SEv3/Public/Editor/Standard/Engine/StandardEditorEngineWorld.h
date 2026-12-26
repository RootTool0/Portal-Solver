// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"

struct FStandardEditorCoreLocation;
struct FStandardEditorCoreBlock;

enum class EStandardEditorAxis : uint8;

struct FStandardEditorStaticWorld
{
	
public:
	static void Initialize() {}
	
	static void LoadMapToWorld();
	
	static void RecullingOneBlock(FStandardEditorCoreLocation Location);
	static void RecullingOtherBlocks(FStandardEditorCoreLocation Location);
	static void RecullingThisAndOtherBlocks(FStandardEditorCoreLocation Location);
	static void RecullingAllBlocks();
	
	static void UpdateBlock(FStandardEditorCoreLocation Location);
	
	static void SetupBlock (FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock);
	static void UpdateBlock(FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock);
	static void RecullBlock(FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock);
	
	static void ParseHit(const FHitResult& InHit, FStandardEditorCoreLocation& OutLocation, EStandardEditorAxis& OutAxis, bool& bOutIsElement);
	
	static bool CheckCollisionErrors();
	
private:
	static UStaticMeshComponent* CreateStaticMeshComponent();
};
