// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Key_Settings_Movement.h"

#include "Settings/PortalSolverSettings.h"
#include "UMGs/PsInputKeySelector.h"

void UUI_Key_Settings_Movement::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(IKS_Forward ) IKS_Forward ->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Forward );
	if(IKS_Backward) IKS_Backward->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Backward);
	if(IKS_Left    ) IKS_Left    ->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Left    );
	if(IKS_Right   ) IKS_Right   ->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Right   );
	if(IKS_Jump    ) IKS_Jump    ->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Jump    );
	if(IKS_Crouch  ) IKS_Crouch  ->InitInputKeySelector(FPortalSolverSettings::Controls_Movement_Crouch  );
	
	UpdateInputKeySelectors();
}

void UUI_Key_Settings_Movement::UpdateInputKeySelectors()
{
	if(IKS_Forward ) IKS_Forward ->UpdateInputKeySelector();
	if(IKS_Backward) IKS_Backward->UpdateInputKeySelector();
	if(IKS_Left    ) IKS_Left    ->UpdateInputKeySelector();
	if(IKS_Right   ) IKS_Right   ->UpdateInputKeySelector();
	if(IKS_Jump    ) IKS_Jump    ->UpdateInputKeySelector();
	if(IKS_Crouch  ) IKS_Crouch  ->UpdateInputKeySelector();
}
