// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

enum class ELevelName : uint8;

struct FCullingStatics
{
	
public:
	static inline bool bEnabled = false;
	
	static void Room1(UWorld* World, uint8 Index1) { if(bEnabled) Room1Immediately(World, Index1); }
	static void Room2(UWorld* World, uint8 Index1, uint8 Index2) { if(bEnabled) Room2Immediately(World, Index1, Index2); }
	
	static void Room1Immediately(UWorld* World, uint8 Index1);
	static void Room2Immediately(UWorld* World, uint8 Index1, uint8 Index2);
	
#if WITH_EDITOR
	static void All(UWorld* World, bool bShow);
	static void ShowUntagged(UWorld* World);
#endif
};
