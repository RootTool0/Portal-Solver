// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "UMGs/PsInputKeySelector.h"

#include "PortalSolverUtilities.h"
#include "Base/UI_Base.h"
#include "Settings/PortalSolverSettings.h"
#include "UI/UI_Key_Settings_Another.h"
#include "UI/UI_Key_Settings_Movement.h"
#include "UI/UI_Key_Settings_SolverGun.h"
#include "Statics/UserInterfaceStatics.h"

UPsInputKeySelector::UPsInputKeySelector()
{
	
}

void UPsInputKeySelector::InitInputKeySelector(FKey& InBindedKey)
{
	KeyPtr = &InBindedKey;
	OnKeySelected.AddDynamic(this, &UPsInputKeySelector::Selected);
}

void UPsInputKeySelector::UpdateInputKeySelector()
{
	SetSelectedKey(EKeys::Invalid);
	SetNoKeySpecifiedText(FText::FromString(FPortalSolverUtilities::FormatKey(*KeyPtr)));
}

void UPsInputKeySelector::Selected(FInputChord InputChord)
{
	if(InputChord.Key == EKeys::Invalid) return;
	
	#define X(Var) if(&FPortalSolverSettings::Var != KeyPtr && FPortalSolverSettings::Var == InputChord.Key) FPortalSolverSettings::Var = EKeys::Invalid;
	PORTAL_SOLVER_SETTINGS_REFLECTION_KEYS
	#undef X
	
	*KeyPtr = InputChord.Key;
	
	if(UUI_Key_Settings_Movement*  UI_Key_Settings_Movement  = FUserInterfaceStatics::GetMenuFromTop<UUI_Key_Settings_Movement >(0)) UI_Key_Settings_Movement ->UpdateInputKeySelectors();
	if(UUI_Key_Settings_SolverGun* UI_Key_Settings_SolverGun = FUserInterfaceStatics::GetMenuFromTop<UUI_Key_Settings_SolverGun>(0)) UI_Key_Settings_SolverGun->UpdateInputKeySelectors();
	if(UUI_Key_Settings_Another*   UI_Key_Settings_Another   = FUserInterfaceStatics::GetMenuFromTop<UUI_Key_Settings_Another  >(0)) UI_Key_Settings_Another  ->UpdateInputKeySelectors();
}
