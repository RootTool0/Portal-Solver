// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "Editor/Standard/StandardEditorAliases.h"

struct FStandardEditorStaticBlock;
enum class EStandardEditorAxis : uint8;

struct FStandardEditorStaticWorld
{
	
public:
	static void Initialize();
	
	static void CullBlock(FStandardEditorLocation Location, bool bThisBLock, bool bOtherBlocks);
	static void CullAllBlocks();
	
	static void ParseHit(const FHitResult& InHit, FStandardEditorLocation& OutLocation, EStandardEditorAxis& OutAxis);

private:
	static void CullBlockRaw(FStandardEditorStaticBlock& StandardEditorStaticBlock, FStandardEditorLocation Location);
};
