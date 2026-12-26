// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Key_Settings_SolverGun.h"

#include "Settings/PortalSolverSettings.h"
#include "UMGs/PsInputKeySelector.h"

void UUI_Key_Settings_SolverGun::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(IKS_Use         ) IKS_Use         ->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Use         );
	if(IKS_Rotate      ) IKS_Rotate      ->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Rotate      );
	if(IKS_Throw       ) IKS_Throw       ->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Throw       );
	if(IKS_CallbackPing) IKS_CallbackPing->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_CallbackPing);
	if(IKS_Special     ) IKS_Special     ->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Special     );
	if(IKS_Freeze      ) IKS_Freeze      ->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Freeze      );
	// if(IKS_Experimental) IKS_Experimental->InitInputKeySelector(FPortalSolverSettings::Controls_SolverGun_Experimental);
	
	UpdateInputKeySelectors();
}

void UUI_Key_Settings_SolverGun::UpdateInputKeySelectors()
{
	if(IKS_Use         ) IKS_Use         ->UpdateInputKeySelector();
	if(IKS_Rotate      ) IKS_Rotate      ->UpdateInputKeySelector();
	if(IKS_Throw       ) IKS_Throw       ->UpdateInputKeySelector();
	if(IKS_CallbackPing) IKS_CallbackPing->UpdateInputKeySelector();
	if(IKS_Special     ) IKS_Special     ->UpdateInputKeySelector();
	if(IKS_Freeze      ) IKS_Freeze      ->UpdateInputKeySelector();
	// if(IKS_Experimental) IKS_Experimental->UpdateInputKeySelector();
}
