// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PS_AudioComponent.h"
#include "Settings/PortalSolverSettings.h"
#include "Base/UI_Base.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Audio_Settings.generated.h"

class UUMG_PS_Small_Button;
class USlider;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Audio_Settings : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;

	// SLIDERS //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USlider* S_MasterVolume;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USlider* S_Music;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USlider* S_SFX;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USlider* S_Dialogue;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USlider* S_UI;
	
	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); }

	virtual void NativeConstruct() override;

private:
	UFUNCTION() void MasterChanged  (float Value) { FPortalSolverSettings::Volume_Master   = Value; UPS_AudioComponent::UpdateVolumeAll(GetWorld()); }
	UFUNCTION() void MusicChanged   (float Value) { FPortalSolverSettings::Volume_Music    = Value; UPS_AudioComponent::UpdateVolumeAll(GetWorld()); }
	UFUNCTION() void SFXChanged     (float Value) { FPortalSolverSettings::Volume_SFX      = Value; UPS_AudioComponent::UpdateVolumeAll(GetWorld()); }
	UFUNCTION()	void DialogueChanged(float Value) { FPortalSolverSettings::Volume_Dialogue = Value; UPS_AudioComponent::UpdateVolumeAll(GetWorld()); }
	UFUNCTION()	void UIChanged      (float Value) { FPortalSolverSettings::Volume_UI       = Value; UPS_AudioComponent::UpdateVolumeAll(GetWorld()); }
};
