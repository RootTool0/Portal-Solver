// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Settings/PortalSolverSettings.h"

#include "PortalSolverUtilities.h"
#include "GameFramework/InputSettings.h"

void FPortalSolverSettings::Load()
{
	#define X(Var) FPortalSolverUtilities::Load(L"PortalSolverSettings", TEXT(#Var), Var);
	PORTAL_SOLVER_SETTINGS_REFLECTION_KEYS
	PORTAL_SOLVER_SETTINGS_REFLECTION_OTHER
	#undef X
	
#if !UE_BUILD_SHIPPING
	Available_Chapters = 5;
#endif
}

void FPortalSolverSettings::Save()
{
	#define X(Var) FPortalSolverUtilities::Save(L"PortalSolverSettings", TEXT(#Var), Var);
	PORTAL_SOLVER_SETTINGS_REFLECTION_KEYS
	PORTAL_SOLVER_SETTINGS_REFLECTION_OTHER
	#undef X
	
	GConfig->Flush(false, GGameUserSettingsIni);
}

void UpdateAxisMapping(const FName AxisName, const FKey InKeyPositive, const FKey InKeyNegative)
{
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();
	TArray<FInputAxisKeyMapping> AxisMappings;
	InputSettings->GetAxisMappingByName(AxisName, AxisMappings);
	for (const FInputAxisKeyMapping& Mapping : AxisMappings) InputSettings->RemoveAxisMapping(Mapping);
	
	InputSettings->AddAxisMapping(FInputAxisKeyMapping(AxisName, InKeyPositive,  1.0f));
	InputSettings->AddAxisMapping(FInputAxisKeyMapping(AxisName, InKeyNegative, -1.0f));
}

void UpdateActionMapping(const FName ActionName, const FKey InKey)
{
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();
	TArray<FInputActionKeyMapping> ActionMappings;
	InputSettings->GetActionMappingByName(ActionName, ActionMappings);
	for(const FInputActionKeyMapping& ActionMapping : ActionMappings) InputSettings->RemoveActionMapping(ActionMapping);
	
	InputSettings->AddActionMapping(FInputActionKeyMapping(ActionName, InKey));
}

void FPortalSolverSettings::ApplyControlsToUnreal()
{
	UpdateAxisMapping  ("Axis_Move_FB", Controls_Movement_Forward, Controls_Movement_Backward);
	UpdateAxisMapping  ("Axis_Move_LR", Controls_Movement_Right, Controls_Movement_Left);
	UpdateActionMapping("Action_Jump", Controls_Movement_Jump);
	UpdateActionMapping("Action_Crouch", Controls_Movement_Crouch);
	
	UpdateActionMapping("Action_AS_Rotate", Controls_SolverGun_Rotate);
	UpdateActionMapping("Action_AS_Throw", Controls_SolverGun_Throw);
	UpdateActionMapping("Action_AS_Use", Controls_SolverGun_Use);
	UpdateActionMapping("Action_Shift", Controls_SolverGun_Special);
	UpdateActionMapping("Action_CallbackPing", Controls_SolverGun_CallbackPing);
	UpdateActionMapping("Action_Freeze", Controls_SolverGun_Freeze);
	UpdateActionMapping("Action_Experimental", Controls_SolverGun_Experimental);
	
	UpdateActionMapping("Action_Flashlight", Controls_Another_Flashlight);
	
	UpdateActionMapping("Action_ESC", EKeys::Escape);
	
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();
	InputSettings->SaveKeyMappings();
	InputSettings->ForceRebuildKeymaps();
	InputSettings->SaveConfig();
}
