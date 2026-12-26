// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_SpeedrunTimer.h"

#include "PortalSolverUtilities.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolverWorldSettings.h"
#include "Statics/SpeedrunTimerStatics.h"

void UUI_SpeedrunTimer::NativeConstruct()
{
	Super::NativeConstruct();
	PortalSolverWorldSettings = APortalSolverWorldSettings::Get(GetWorld());
}

void UUI_SpeedrunTimer::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	TB_Timer->SetText(FText::FromString(FPortalSolverUtilities::FormatMilliseconds(FSpeedrunTimerStatics::GetTimeMs())));
}
