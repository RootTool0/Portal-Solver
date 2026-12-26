// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Version.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolver.h"

void UUI_Version::NativeConstruct()
{
	Super::NativeConstruct();
	
	TB_Default->SetVisibility(UPortalSolver::LevelName != ELevelName::PseWorld ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TB_SDK    ->SetVisibility(UPortalSolver::LevelName == ELevelName::PseWorld ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}
