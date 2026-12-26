// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"

enum class ELevelName : uint8;

struct FStandardEditorEngineGenerator
{
	
public:
	static void Build();

private:
	static void BuildCallback();
};
