// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Statics/SpeedrunTimerStatics.h"

/*
void FSpeedrunTimerStatics::Initialize(int32 StartTimeMs)
{
	AccumulatedTimeMs = StartTimeMs;
}
*/

void FSpeedrunTimerStatics::Start()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "USpeedrunTimerLogic::Start");
	if(bRunning) return;

	StartTime = GetCurrentTimeMs();
	bRunning = true;
	bEnabled = true;
}

void FSpeedrunTimerStatics::Stop()
{
	/*GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "USpeedrunTimerLogic::Reset");
	AccumulatedTimeMs = 0;
	bRunning = false;
	StartTime = 0.0;*/
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "USpeedrunTimerLogic::Stop");
	AccumulatedTimeMs += static_cast<uint32>(GetCurrentTimeMs() - StartTime);
	bRunning = false;
	bEnabled = false;
}

void FSpeedrunTimerStatics::Reset()
{
	AccumulatedTimeMs = 0;
}

void FSpeedrunTimerStatics::Pause()
{
	if(!bEnabled) return;
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "USpeedrunTimerLogic::Pause");
	if(!bRunning) return;
	
	AccumulatedTimeMs += static_cast<uint32>(GetCurrentTimeMs() - StartTime);
	bRunning = false;
}

void FSpeedrunTimerStatics::Resume()
{
	if(!bEnabled) return;
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "USpeedrunTimerLogic::Resume");
	
	StartTime = GetCurrentTimeMs();
	bRunning = true;
}

int32 FSpeedrunTimerStatics::GetTimeMs()
{
	return bRunning ? AccumulatedTimeMs + static_cast<int32>(GetCurrentTimeMs() - StartTime) : AccumulatedTimeMs;
}

double FSpeedrunTimerStatics::GetCurrentTimeMs()
{
	return FPlatformTime::Seconds() * 1000.0;
}
