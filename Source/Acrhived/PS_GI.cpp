// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "PS_GI.h"

#include "Kismet/GameplayStatics.h"

UPS_GI* UPS_GI::Get(const UObject* WorldContext)
{
	return WorldContext ? Cast<UPS_GI>(UGameplayStatics::GetGameInstance(WorldContext)) : nullptr;
}
