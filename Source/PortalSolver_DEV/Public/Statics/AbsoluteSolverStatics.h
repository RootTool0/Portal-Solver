// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class UMaterialParameterCollectionInstance;
class UMaterialParameterCollection;

struct FAbsoluteSolverStatics
{
	
public:
	static void Initialize(UObject* WorldContextObject);
	static void InitializeToWorld();
	
	static void Update(bool bOnlyColor = true);
	static void UpdateRotating(float AddAngle);
	static void CallCallbackPing(float Duration);
	
private:
	static inline float CurrentRotatingAngle = 0.f;
	
	static inline TSoftObjectPtr<UMaterialParameterCollection> AbsoluteSolverCollection;
	static inline TSoftObjectPtr<UMaterialParameterCollection> CallbackPingCollection;
	
	static inline TWeakObjectPtr<UMaterialParameterCollectionInstance> AbsoluteSolverCollectionInstance;
	static inline TWeakObjectPtr<UMaterialParameterCollectionInstance> CallbackPingCollectionInstance;
};
