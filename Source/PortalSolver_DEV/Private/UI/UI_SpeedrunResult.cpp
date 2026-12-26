// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_SpeedrunResult.h"

#include "PortalSolverUtilities.h"
#include "Components/TextBlock.h"
#include "Statics/SpeedrunTimerStatics.h"
#include "Statics/GameJoltStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SpeedrunResult::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_SpeedrunResult::Back_Button_Click);

	TB_ResultSeconds->SetText(FText::FromString(FPortalSolverUtilities::FormatMilliseconds(FSpeedrunTimerStatics::GetTimeMs())));
	FGameJoltStatics::SendSpeedrunScore(FSpeedrunTimerStatics::GetTimeMs());
}

void UUI_SpeedrunResult::Back_Button_Click()
{
	FUserInterfaceStatics::PopMenu();
}
