// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Customization.h"

#include "UMG/UMG_PS_Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/CheckBox.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/Slider.h"
#include "Engine/Engine.h"
#include "GameCore/PortalSolver.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/DefaultValueHelper.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "Statics/AbsoluteSolverStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Customization::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_Customization::Back_Button_Click);
	if(B_AS)
	{
		B_AS->OnClicked.AddDynamic(this, &UUI_Customization::AS_Button_Click);
		B_AS->InitButtonCursorImage(I_Cursor);
	}
	if(B_UI)
	{
		B_UI->OnClicked.AddDynamic(this, &UUI_Customization::UI_Button_Click);
		B_UI->InitButtonCursorImage(I_Cursor);
	}
}
