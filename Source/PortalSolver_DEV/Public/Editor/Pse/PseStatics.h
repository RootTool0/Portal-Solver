// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class ABaseElement;
struct FPseData;
struct FPseBuffers;
struct FPseEventBuffer;
struct FPseCommandBuffer;

class FPseStatics
{
	
public:
	static void Initialize();
	static void Tick(float DeltaTime);
	static void Deinitialize();
	
	static void InitializeToWorld();
	static void DeinitializeFromWorld();

private:
	static inline bool bNeedPushResultForInitializeCommand = false;
	static inline uint32 InitializeCommandSlotIndex = 0;
	
	static inline FPseBuffers* GPseBuffers = nullptr;
	static inline FPseCommandBuffer* GPseCommandBuffer = nullptr;
	static inline FPseEventBuffer* GPseEventBuffer = nullptr;
	static inline void* GPseSharedMemoryHandle = nullptr;
	
	static void OnNagatoAnyElementChanged(ABaseElement* BaseElement, int8 Value);
	
	static bool HandleGameCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandlePlayerCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandleSolverGunCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandleFlashlightCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandleStaticMeshCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandleDynamicMeshCommand(const FPseData& PseData, uint32& SlotIndex);
	static bool HandleElementCommand(const FPseData& PseData, uint32& SlotIndex);
};
