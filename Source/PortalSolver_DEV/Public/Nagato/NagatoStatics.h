// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "NagatoAliases.h"

enum class EPortalSolverMesh : uint8;
enum class EPortalSolverMaterial : uint8;
enum class EPortalSolverClass : uint8;
class UHierarchicalInstancedStaticMeshComponent;
class ABaseElement;

struct FNagatoStatics
{
	
public:
	static inline TWeakObjectPtr<AActor> StaticActor;
	static inline TMap<FNagatoGUID, TWeakObjectPtr<AActor>> DynamicObjects;
	static inline void (*ReadyCallback)() = nullptr;
	static inline void (*AnyElementChangedCallback)(ABaseElement* BaseElement, int8 Value) = nullptr;
	
	static void InitializeToWorld();
	static void DeinitializeFromWorld();
	
	static inline FNagatoGUID MaxUsedGUID = 0;
	static FNagatoGUID GetUniqueGUID() { return ++MaxUsedGUID; }
	
	static void CreateStaticMesh(const FTransform& InTransform, EPortalSolverMesh InPortalSolverMesh, EPortalSolverMaterial InPortalSolverMaterial);
	static ABaseElement* CreateElement(FNagatoGUID InNagatoGUID, EPortalSolverClass InClass, const FTransform& InTransform);
	static void ConnectElements(FNagatoGUID InSourceNagatoGUID, FNagatoGUID InTargetNagatoGUID);

private:
	static inline TMap<TPair<EPortalSolverMesh, EPortalSolverMaterial>, TWeakObjectPtr<UHierarchicalInstancedStaticMeshComponent>> HISMs;
};
