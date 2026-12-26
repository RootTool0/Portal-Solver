// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FSpeedrunTimerStatics
{
	
public:
	static void Start();
	static void Stop();
	static void Reset();
	
	static void Pause();
	static void Resume();
	
	static int32 GetTimeMs();

private:
	static inline bool bRunning = false;
	static inline bool bEnabled = false;
	static inline double StartTime;
	static inline int32 AccumulatedTimeMs;
	
	static double GetCurrentTimeMs();
};
