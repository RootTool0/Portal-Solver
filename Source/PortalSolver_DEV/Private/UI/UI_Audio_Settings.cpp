// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Audio_Settings.h"

#include "Components/Slider.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Audio_Settings::NativeConstruct()
{
    Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Audio_Settings::Back_Button_Click);
	
	if(S_MasterVolume) S_MasterVolume->OnValueChanged.AddDynamic(this, &UUI_Audio_Settings::MasterChanged);
	if(S_Music) S_Music->OnValueChanged.AddDynamic(this, &UUI_Audio_Settings::MusicChanged);
	if(S_SFX) S_SFX->OnValueChanged.AddDynamic(this, &UUI_Audio_Settings::SFXChanged);
	if(S_Dialogue) S_Dialogue->OnValueChanged.AddDynamic(this, &UUI_Audio_Settings::DialogueChanged);
	if(S_UI) S_UI->OnValueChanged.AddDynamic(this, &UUI_Audio_Settings::UIChanged);
	
	S_MasterVolume->SetValue(FPortalSolverSettings::Volume_Master);
	S_Music->SetValue(FPortalSolverSettings::Volume_Music);
	S_SFX->SetValue(FPortalSolverSettings::Volume_SFX);
	S_Dialogue->SetValue(FPortalSolverSettings::Volume_Dialogue);
	S_UI->SetValue(FPortalSolverSettings::Volume_UI);

	SetIsFocusable(true);
}
