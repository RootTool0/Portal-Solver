// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Graphics_Settings.h"

#include "Components/Slider.h"
#include "Components/ComboBoxString.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Graphics_Settings::NativeConstruct()
{
    Super::NativeConstruct();
	
	CachedGraphicsSettings.Load();
	CurrentGraphicsSettings = CachedGraphicsSettings;
	
	if(S_ResolutionScale) S_ResolutionScale->OnValueChanged.AddDynamic(this, &UUI_Graphics_Settings::S_ResolutionScale_Changed);
	if(S_MaxFPS) S_MaxFPS->SetMinValue(UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC);
	if(CB_Resolution)
	{
		UKismetSystemLibrary::GetSupportedFullscreenResolutions(AvailableResolutions);
		for(const FIntPoint Resolution : AvailableResolutions)
			CB_Resolution->AddOption(FString::Printf(TEXT("%dx%d"), Resolution.X, Resolution.Y));
	}
	
	if(CB_WindowMode)
	{
		CB_WindowMode->AddOption(FLocalizationStatics::GetLocalizedString("Video_DM_Fullscreen"));
		CB_WindowMode->AddOption(FLocalizationStatics::GetLocalizedString("Video_DM_WindowedFullscreen"));
		CB_WindowMode->AddOption(FLocalizationStatics::GetLocalizedString("Video_DM_Windowed"));
	}
	
	Update();
	B_ApplySettings->SetIsEnabled(false);
	
	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Back_Clicked);
	
	if(S_ResolutionScale) S_ResolutionScale->OnValueChanged.AddDynamic(this, &UUI_Graphics_Settings::S_ResolutionScale_Changed);
	if(S_MaxFPS) S_MaxFPS->OnValueChanged.AddDynamic(this, &UUI_Graphics_Settings::S_MaxFPS_Changed);
	if(CB_Resolution) CB_Resolution->OnSelectionChanged.AddDynamic(this, &UUI_Graphics_Settings::CB_Resolution_Changed);
	if(CB_WindowMode) CB_WindowMode->OnSelectionChanged.AddDynamic(this, &UUI_Graphics_Settings::CB_WindowMode_Changed);
	
	if(B_Q_1) B_Q_1->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Q_1_Clicked);
	if(B_Q_2) B_Q_2->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Q_2_Clicked);
	if(B_Q_3) B_Q_3->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Q_3_Clicked);
	if(B_Q_4) B_Q_4->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Q_4_Clicked);
	if(B_Q_5) B_Q_5->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_Q_5_Clicked);
	
	if(B_S_1) B_S_1->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_S_1_Clicked);
	if(B_S_2) B_S_2->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_S_2_Clicked);
	if(B_S_3) B_S_3->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_S_3_Clicked);
	if(B_S_4) B_S_4->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_S_4_Clicked);
	if(B_S_5) B_S_5->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_S_5_Clicked);

	if(B_A_1) B_A_1->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_A_1_Clicked);
	if(B_A_2) B_A_2->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_A_2_Clicked);
	if(B_A_3) B_A_3->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_A_3_Clicked);
	if(B_A_4) B_A_4->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_A_4_Clicked);
	if(B_A_5) B_A_5->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_A_5_Clicked);
	
	if(B_ApplySettings) B_ApplySettings->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_ApplySettings_Clicked);
	if(B_ResetSettings) B_ResetSettings->OnClicked.AddDynamic(this, &UUI_Graphics_Settings::B_ResetSettings_Clicked);
}

bool UUI_Graphics_Settings::AllowPop()
{
	if(CurrentGraphicsSettings == CachedGraphicsSettings) return true;
	
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_GraphicsUnsaveConfirm, false);
	return false;
}

void UUI_Graphics_Settings::S_ResolutionScale_Changed(float Value)
{
	CurrentGraphicsSettings.ResolutionScale = FMath::RoundToInt(Value);
	TB_ResolutionScale->SetText(FText::FromString(FString::FromInt(CurrentGraphicsSettings.ResolutionScale) + "%"));
	
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::S_MaxFPS_Changed(float Value)
{
	CurrentGraphicsSettings.MaxFPS = FMath::RoundToInt(Value);
	TB_MaxFPS->SetText(FText::FromString(CurrentGraphicsSettings.MaxFPS == UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC ? "VSync" : FString::FromInt(CurrentGraphicsSettings.MaxFPS)));
	
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::B_ApplySettings_Clicked()
{
	CurrentGraphicsSettings.Apply(this);
	CachedGraphicsSettings = CurrentGraphicsSettings;
	B_ApplySettings->SetIsEnabled(false);
}

void UUI_Graphics_Settings::B_ResetSettings_Clicked()
{
	CurrentGraphicsSettings = FGraphicsSettings(); 
	Update();
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::CB_Resolution_Changed(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	CurrentGraphicsSettings.Resolution = AvailableResolutions[CB_Resolution->GetSelectedIndex()];
	
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::CB_WindowMode_Changed(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	CurrentGraphicsSettings.WindowMode = EWindowMode::ConvertIntToWindowMode(CB_WindowMode->FindOptionIndex(SelectedItem));
	
	if(CurrentGraphicsSettings.WindowMode == EWindowMode::WindowedFullscreen)
	{
		FVector2D ViewportSize;
		GEngine->GameViewport->GetViewportSize(ViewportSize);
		CurrentGraphicsSettings.Resolution = FIntPoint(ViewportSize.X, ViewportSize.Y);
	}
	
	CB_Resolution->SetIsEnabled(CurrentGraphicsSettings.WindowMode != EWindowMode::WindowedFullscreen);
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::SetSettings(uint8 ElementNum, uint8 Quality)
{
	switch (ElementNum)
	{
	default: break;
	case 0:
		B_Q_1->SetIsEnabled(Quality != 0);
		B_Q_2->SetIsEnabled(Quality != 1);
		B_Q_3->SetIsEnabled(Quality != 2);
		B_Q_4->SetIsEnabled(Quality != 3);
		B_Q_5->SetIsEnabled(Quality != 4);
		CurrentGraphicsSettings.Quality = Quality;
		break;
	case 1:
		B_S_1->SetIsEnabled(Quality != 0);
		B_S_2->SetIsEnabled(Quality != 1);
		B_S_3->SetIsEnabled(Quality != 2);
		B_S_4->SetIsEnabled(Quality != 3);
		B_S_5->SetIsEnabled(Quality != 4);
		CurrentGraphicsSettings.Shader = Quality;
		break;
	case 2:
		B_A_1->SetIsEnabled(Quality != 0);
		B_A_2->SetIsEnabled(Quality != 1);
		B_A_3->SetIsEnabled(Quality != 2);
		B_A_4->SetIsEnabled(Quality != 3);
		B_A_5->SetIsEnabled(Quality != 4);
		CurrentGraphicsSettings.AntiAliasing = Quality;
		break;
	}
	
	B_ApplySettings->SetIsEnabled(CurrentGraphicsSettings != CachedGraphicsSettings);
}

void UUI_Graphics_Settings::Update()
{
	CB_Resolution->SetSelectedIndex(AvailableResolutions.Find(CurrentGraphicsSettings.Resolution));
	CB_WindowMode->SetSelectedIndex(CurrentGraphicsSettings.WindowMode);
	S_ResolutionScale->SetValue(CurrentGraphicsSettings.ResolutionScale);
	S_MaxFPS->SetValue(CurrentGraphicsSettings.MaxFPS);
	TB_MaxFPS->SetText(FText::FromString(CurrentGraphicsSettings.MaxFPS == UI_GRAPHICS_SETTINGS_FPS_TO_ENABLE_VSYNC ? "VSync" : FString::FromInt(CurrentGraphicsSettings.MaxFPS)));
	TB_ResolutionScale->SetText(FText::FromString(FString::FromInt(CurrentGraphicsSettings.ResolutionScale) + "%"));
	SetSettings(0, CurrentGraphicsSettings.Quality);
	SetSettings(1, CurrentGraphicsSettings.Shader);
	SetSettings(2, CurrentGraphicsSettings.AntiAliasing);
}
