// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Settings/AbsoluteSolverSettings.h"

#include "PortalSolverUtilities.h"

void FAbsoluteSolverSettings::Load()
{
	#define X(Var) FPortalSolverUtilities::Load(L"AbsoluteSolverSettings", TEXT(#Var), Var);
	ABSOLUTE_SOLVER_SETTINGS_REFLECTION
	#undef X
}

void FAbsoluteSolverSettings::Save()
{
	#define X(Var) FPortalSolverUtilities::Save(L"AbsoluteSolverSettings", TEXT(#Var), Var);
	ABSOLUTE_SOLVER_SETTINGS_REFLECTION
	#undef X
	
	GConfig->Flush(false, GGameUserSettingsIni);
}
