// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Graphics_Settings.generated.h"

class UUMG_PS_Small_Button;
class UGameUserSettings;
class UComboBoxString;
class UTextBlock;
class USlider;
class Button;

#define UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC 29

struct FGraphicsSettings
{
	
public:
	FIntPoint Resolution = FIntPoint(1920, 1080);
	EWindowMode::Type WindowMode = EWindowMode::Type::WindowedFullscreen;
	uint8 ResolutionScale = 100;
    uint8 MaxFPS = 29;
	uint8 Quality = 2;
	uint8 Shader = 2;
	uint8 AntiAliasing = 2;
	
	bool operator==(const FGraphicsSettings& Other) const = default;
    bool operator!=(const FGraphicsSettings& Other) const = default;
	
	void Load()
	{
		UGameUserSettings* GameUserSettings = UGameUserSettings::GetGameUserSettings();
		GameUserSettings->LoadSettings();
		
		Resolution = GameUserSettings->GetScreenResolution();
		WindowMode = GameUserSettings->GetFullscreenMode();
		ResolutionScale = GameUserSettings->GetResolutionScaleNormalized() * 100.f;
		MaxFPS = GameUserSettings->IsVSyncEnabled() ? UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC : GameUserSettings->GetFrameRateLimit();
		Quality = GameUserSettings->ScalabilityQuality.TextureQuality;
		Shader = GameUserSettings->ScalabilityQuality.GlobalIlluminationQuality;
		AntiAliasing = GameUserSettings->ScalabilityQuality.AntiAliasingQuality;
	}
	
	void Apply(UObject* WorldContextObject)
	{
		UGameUserSettings* GameUserSettings = UGameUserSettings::GetGameUserSettings();
		GameUserSettings->SetScreenResolution(Resolution);
		GameUserSettings->SetFullscreenMode(WindowMode);
		GameUserSettings->SetResolutionScaleNormalized(float(ResolutionScale) / 100.f);
		
		GameUserSettings->SetFrameRateLimit(MaxFPS == UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC ? 0 : MaxFPS);
		GameUserSettings->SetVSyncEnabled(MaxFPS == UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC);
		
		GameUserSettings->ScalabilityQuality.ViewDistanceQuality = Quality;
		GameUserSettings->ScalabilityQuality.PostProcessQuality = Quality;
		GameUserSettings->ScalabilityQuality.TextureQuality = Quality;
		GameUserSettings->ScalabilityQuality.EffectsQuality = Quality;
		GameUserSettings->ScalabilityQuality.FoliageQuality = Quality;
		GameUserSettings->ScalabilityQuality.LandscapeQuality = Quality;
		
		GameUserSettings->ScalabilityQuality.GlobalIlluminationQuality = Shader;
		GameUserSettings->ScalabilityQuality.ShadowQuality = Shader;
		GameUserSettings->ScalabilityQuality.ShadingQuality = Shader;
		GameUserSettings->ScalabilityQuality.ReflectionQuality = Shader;
		
		GameUserSettings->ScalabilityQuality.AntiAliasingQuality = AntiAliasing;
		
		// TODO PS: Fix this shit after tests
		int32 MipMapLODBiasInput = Quality;
		float MipMapLODBias;
		switch(MipMapLODBiasInput)
		{
		case 0: MipMapLODBias = 4.f; break;
		case 1: MipMapLODBias = 2.f; break;
		default:
		case 2: MipMapLODBias = 1.f; break;
		case 3: MipMapLODBias = .5f; break;
		case 4: MipMapLODBias = 0.f; break;
		};
		UKismetSystemLibrary::ExecuteConsoleCommand(WorldContextObject, "r.MipMapLODBias " + FString::SanitizeFloat(MipMapLODBias));
		
		GameUserSettings->ApplySettings(false);
		GameUserSettings->SaveSettings();
	}
};

UCLASS()
class PORTALSOLVER_DEV_API UUI_Graphics_Settings : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Back;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UComboBoxString* CB_Resolution;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UComboBoxString* CB_WindowMode;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	USlider* S_ResolutionScale;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	USlider* S_MaxFPS;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_ResolutionScale;

	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_MaxFPS;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_ApplySettings;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_ResetSettings;
	
#pragma region Buttons
	// BUTTONS - QUALITY //
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_Q_1;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_Q_2;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_Q_3;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_Q_4;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_Q_5;

	// BUTTONS - SHADER //
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_S_1;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_S_2;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_S_3;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_S_4;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_S_5;

	// BUTTONS - ANTIALIASING //
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_A_1;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_A_2;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_A_3;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_A_4;
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Small_Button* B_A_5;
#pragma endregion
	
	UFUNCTION()
	void B_ApplySettings_Clicked();
	
	UFUNCTION()
	void B_ResetSettings_Clicked();
	
	UFUNCTION()
	void CB_Resolution_Changed(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void CB_WindowMode_Changed(FString SelectedItem, ESelectInfo::Type SelectionType);
	
	UFUNCTION()
	void S_ResolutionScale_Changed(float Value);

	UFUNCTION()
	void S_MaxFPS_Changed(float Value);
	
#pragma region Button Funcs
	// FUNCS - QUALITY //
	UFUNCTION()
	void B_Q_1_Clicked() { SetSettings(0, 0); }
	UFUNCTION()
	void B_Q_2_Clicked() { SetSettings(0, 1); }
	UFUNCTION()
	void B_Q_3_Clicked() { SetSettings(0, 2); }
	UFUNCTION()
	void B_Q_4_Clicked() { SetSettings(0, 3); }
	UFUNCTION()
	void B_Q_5_Clicked() { SetSettings(0, 4); }
	
	// FUNCS - SHADER //
	UFUNCTION()
	void B_S_1_Clicked() { SetSettings(1, 0); }
	UFUNCTION()
	void B_S_2_Clicked() { SetSettings(1, 1); }
	UFUNCTION()
	void B_S_3_Clicked() { SetSettings(1, 2); }
	UFUNCTION()
	void B_S_4_Clicked() { SetSettings(1, 3); }
	UFUNCTION()
	void B_S_5_Clicked() { SetSettings(1, 4); }

	// FUNCS - ANTIALIASING //
	UFUNCTION()
	void B_A_1_Clicked() { SetSettings(2, 0); }
	UFUNCTION()
	void B_A_2_Clicked() { SetSettings(2, 1); }
	UFUNCTION()
	void B_A_3_Clicked() { SetSettings(2, 2); }
	UFUNCTION()
	void B_A_4_Clicked() { SetSettings(2, 3); }
	UFUNCTION()
	void B_A_5_Clicked() { SetSettings(2, 4); }
#pragma endregion
	
	UFUNCTION()
	void B_Back_Clicked() { FUserInterfaceStatics::PopMenu(); }
	
	virtual void NativeConstruct() override;
	virtual bool AllowPop() override;
	
	/*
	UPROPERTY(EditAnywhere, Category = "UI Graphics Settings")
	FGraphicsSettings DefaultPSGraphicsSettings;
	*/
	
	void UnsaveSettings() { CurrentGraphicsSettings = FGraphicsSettings(); B_ApplySettings_Clicked(); }

private:
	void SetSettings(uint8 ElementNum, uint8 Quality);
	void Update();
	
	TArray<FIntPoint> AvailableResolutions;
	FGraphicsSettings CachedGraphicsSettings;
	FGraphicsSettings CurrentGraphicsSettings;
};
