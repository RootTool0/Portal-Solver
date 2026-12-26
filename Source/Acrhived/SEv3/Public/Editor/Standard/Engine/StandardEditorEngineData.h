// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "StandardEditorEngineCore.h"
#include "Editor/Standard/StandardEditorStructures.h"

enum class EStandardEditorClass : uint8;
struct FStandardEditorData;

struct FStandardEditorEngineData
{
	
public:
	static void Initialize();
	
	static const FStandardEditorData& GetElementData(EStandardEditorClass Class);
	static UMaterialInterface* GetMaterial(EStandardEditorMaterial Material);
	static const TSoftObjectPtr<UMaterialInterface>& GetSoftMaterial(EStandardEditorMaterial Material);

private:
	static inline FStandardEditorData StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::Count)];
	static inline TSoftObjectPtr<UMaterialInterface> StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Count)];
};
