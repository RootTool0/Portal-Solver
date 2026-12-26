// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Key_Settings_Another.h"

#include "Settings/PortalSolverSettings.h"
#include "UMGs/PsInputKeySelector.h"

void UUI_Key_Settings_Another::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(IKS_Flashlight) IKS_Flashlight->InitInputKeySelector(FPortalSolverSettings::Controls_Another_Flashlight);
	
	UpdateInputKeySelectors();
}

void UUI_Key_Settings_Another::UpdateInputKeySelectors()
{
	if(IKS_Flashlight) IKS_Flashlight->UpdateInputKeySelector();
}
