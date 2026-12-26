// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/UserInterfaceStatics.h"

#include "PortalSolverMacros.h"
#include "PortalSolverTemplates.h"
#include "Base/UI_Base.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/InputKeySelector.h"
#include "Components/MultiLineEditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/Slider.h"
#include "Components/SpinBox.h"
#include "GameCore/PortalSolver.h"
#include "Statics/SpeedrunTimerStatics.h"
#include "Settings/PortalSolverSettings.h"
#include "UI/UI_Fade.h"
#include "UI/UI_InGame.h"
#include "UI/UI_SpeedrunTimer.h"
#include "UMG/UMG_PS_Small_Button.h"
#include "UMGs/PsBorder.h"
#include "UMGs/PsButton.h"
#include "UMGs/PsCheckBox.h"
#include "UMGs/PsComboBoxString.h"
#include "UMGs/PsEditableTextBox.h"
#include "UMGs/PsImage.h"
#include "UMGs/PsMultiLineEditableTextBox.h"
#include "UMGs/PSSlider.h"

void FUserInterfaceStatics::Initialize()
{
    MenuStack.Reserve(8);
	
	#define X(Type, Folder, Name) GPortalSolver->LoadedUserMenuClasses[static_cast<uint8>(EUserMenu::Type)] = PortalSolverTemplates::LoadClass<UUI_Base>(TEXT("/Game/UI/") TEXT(Folder) TEXT("/") TEXT(Name) TEXT(".") TEXT(Name) TEXT("_C"));
	MENUS
	#undef X
	
	#define X(Type, Folder, Name) GPortalSolver->LoadedUserWidgetClasses[static_cast<uint8>(EUserWidget::Type)] = PortalSolverTemplates::LoadClass<UUserWidget>(TEXT("/Game/UI/") TEXT(Folder) TEXT("/") TEXT(Name) TEXT(".") TEXT(Name) TEXT("_C"));
	WIDGETS
	#undef X
	
	GPortalSolver->ButtonBackClickSound =  PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/UI/SW_UI_Click_Back.SW_UI_Click_Back");
	GPortalSolver->ButtonClickSound     =  PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/UI/SW_UI_Click.SW_UI_Click");
	GPortalSolver->ButtonHoverSound     =  PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/UI/SW_UI_Hover.SW_UI_Hover");
	GPortalSolver->ButtonCursorTexture   = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/MainMenu/Elements/T_AS_Logo.T_AS_Logo");
}

void FUserInterfaceStatics::InitializeToWorld()
{
	UWorld* World = GPortalSolver->GetWorld();
	
	bAllowPauseMenu = true;
	bPauseMenuOpened = false;
	
	ClearAllMenusImmediately();
	
	UI_Fade = CreateWidget<UUI_Fade>(World, GetWidgetClass(EUserWidget::PS_Fade));
	UI_Fade->AddToViewport(64);
	UI_Fade->FadeToWhite(1.5f, [](){});
	
	CreateWidget<UUserWidget>(World, GetWidgetClass(EUserWidget::PS_Version))->AddToViewport(65);
	
	/*
	if(UPortalSolverStorage::LevelType == ELevelType::StandardEditor)
		FStandardEditorEngineUI::Initialize();
	*/
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::MainMenu))
	{
		SetRootMenu(FPortalSolverSettings::Choiced_Language == ELanguage::None ? EUserMenu::PS_Language_Disclaimer : EUserMenu::PS_MainMenu);
		
		if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Speedrun)) PushMenu(EUserMenu::PS_SpeedrunResult, false);
		if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::End     )) PushMenu(EUserMenu::PS_End_Title,      false);
	}
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Game | ELevelType::StandardEditor))
	{
		if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Speedrun))
			CreateWidget<UUI_SpeedrunTimer>(World, GetWidgetClass(EUserWidget::PS_SpeedrunTimer))->AddToViewport(1);
		
		UI_InGame = CreateWidget<UUI_InGame>(World, GetWidgetClass(EUserWidget::PS_InGame));
		UI_InGame->SetCursorVisible(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Game));
		UI_InGame->AddToViewport(-1);
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "[FUserInterfaceStatics] InitializeToWorld");
}

/*
void UUserInterfaceSubsystem::ShowLoadingScreen(ELevelName LevelName)
{
	UI_LoadingScreen = CreateWidget<UUI_LoadingScreen>(UPortalSolverStorage::World->GetGameInstance(), GetWidgetClass(EUserWidget::PS_LoadingScreen));
	UI_LoadingScreen->AddToViewport(32);
	UI_LoadingScreen->SetupLoadingMenu(LevelName);
}
*/

/*
void UUserInterfaceSubsystem::HideLoadingScreen()
{
	if(!UI_LoadingScreen.IsValid()) return;
	UI_LoadingScreen->RemoveFromParent();
	UI_LoadingScreen = nullptr;
}
*/

const TSubclassOf<UUI_Base>& FUserInterfaceStatics::GetMenuClass(EUserMenu UserMenu)
{
	return GPortalSolver->LoadedUserMenuClasses[static_cast<uint8>(UserMenu)];
}

const TSubclassOf<UUserWidget>& FUserInterfaceStatics::GetWidgetClass(EUserWidget UserWidget)
{
	return GPortalSolver->LoadedUserWidgetClasses[static_cast<uint8>(UserWidget)];
}

UUI_Base* FUserInterfaceStatics::PushMenu(EUserMenu Menu, bool bHideCurrent, int32 ZOrder)
{
	if(bHideCurrent && !MenuStack.IsEmpty())
	{
		TWeakObjectPtr<UUI_Base>& Widget = MenuStack.Last().Value;
		if(Widget.IsValid()) RemoveMenuUnsafe(Widget);
	}
	
	UUI_Base* Widget = CreateWidget<UUI_Base>(GPortalSolver->GetWorld(), GetMenuClass(Menu));
	Widget->AddToViewport(ZOrder);
	MenuStack.Emplace(Menu, Widget);
	
	return Widget;
}

void FUserInterfaceStatics::PopMenu(uint8 Steps)
{
	while(Steps > 0 && MenuStack.Num() > 1)
	{
		TWeakObjectPtr<UUI_Base>& Widget = MenuStack.Last().Value;
		if(Widget.IsValid())
		{
			if(!Widget->AllowPop()) break;
			RemoveMenuUnsafe(Widget);
		}
		
		MenuStack.Pop();
		--Steps;
	}
	if(MenuStack.IsEmpty()) return;
	
	auto& Last = MenuStack.Last();
	if(Last.Value.IsValid()) return;
	
	Last.Value = CreateWidget<UUI_Base>(GPortalSolver->GetWorld(), GetMenuClass(Last.Key));
	Last.Value->AddToViewport();
}

void FUserInterfaceStatics::ClearAllMenusImmediately()
{
	for(auto& Menu : MenuStack)
		if(Menu.Value.IsValid()) RemoveMenuUnsafe(Menu.Value);
	
	MenuStack.Empty();
}

void FUserInterfaceStatics::TrimFromBottom(uint8 Size)
{
	if(MenuStack.Num() <= Size || Size == 0) return;
	
	for(int32 i = MenuStack.Num() - 1; i >= Size; --i)
		if(MenuStack[i].Value.IsValid()) RemoveMenuUnsafe(MenuStack[i].Value);
	
	MenuStack.SetNum(Size);
	auto& Last = MenuStack.Last();
	if(Last.Value.IsValid()) return;
	
	Last.Value = CreateWidget<UUI_Base>(GPortalSolver->GetWorld(), GetMenuClass(Last.Key));
	Last.Value->AddToViewport();
}

void FUserInterfaceStatics::OnPauseKeyPressed()
{
	if(!bAllowPauseMenu || UUI_Fade::bCurrentFading) return;
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::StandardEditor | ELevelType::Game)) bPauseMenuOpened ? HidePauseMenu() : ShowPauseMenu();
	else PopMenu();
}

void FUserInterfaceStatics::ShowPauseMenu()
{
	if(bPauseMenuOpened) return;
	bPauseMenuOpened = true;
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Speedrun))
		FSpeedrunTimerStatics::Pause();
	
	UI_InGame->SetESCBackgroundVisible(true);
	/**/ if(UPortalSolver::LevelType == (ELevelType::StandardEditor | ELevelType::Game)) SetRootMenu(EUserMenu::SE_ESC_Menu_Play  );
	else if(UPortalSolver::LevelType ==  ELevelType::StandardEditor)                     SetRootMenu(EUserMenu::SE_ESC_Menu_Editor);
	else                                                                                 SetRootMenu(EUserMenu::PS_ESC_Menu       );
	
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	APlayerController* PlayerController = UPortalSolver::PlayerController.Get();
	PlayerController->SetInputMode(InputMode);
	PlayerController->SetShowMouseCursor(true);
	PlayerController->SetPause(true);
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Game)) UI_InGame->SetCursorVisible(false);
}

void FUserInterfaceStatics::HidePauseMenu()
{
	if(!IsRootMenu()) return;
	if(!bPauseMenuOpened) return;
	bPauseMenuOpened = false;
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Speedrun))
		FSpeedrunTimerStatics::Resume();
	
	UI_InGame->SetESCBackgroundVisible(false);
	ClearAllMenusImmediately();
	
	APlayerController* PlayerController = UPortalSolver::PlayerController.Get();
	PlayerController->SetInputMode(FInputModeGameOnly());
	PlayerController->SetShowMouseCursor(UPortalSolver::LevelType == ELevelType::StandardEditor);
	PlayerController->SetPause(false);
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Game)) UI_InGame->SetCursorVisible(true);
}

void FUserInterfaceStatics::UpdateMenusColorTheme()
{
	for(auto& Menu : MenuStack)
		if(UUI_Base* MenuBase = Menu.Value.Get())
			UpdateWidgetTreeColorTheme(MenuBase->WidgetTree);
}

void FUserInterfaceStatics::UpdateWidgetTreeColorTheme(const TObjectPtr<UWidgetTree>& WidgetTree)
{
	if(WidgetTree)
		WidgetTree->ForEachWidget([](UWidget* Widget) { UpdateWidgetColorTheme(Widget); });
}

PRAGMA_DISABLE_DEPRECATION_WARNINGS

#define USER_INTERFACE_STATICS_CAST_COLOR_THEME(Class) \
	if(Class* Var = Cast<Class>(Widget)) { TintColor = Var->TintColor; OutlineColor = Var->OutlineColor; }

void FUserInterfaceStatics::UpdateWidgetColorTheme(UWidget* Widget)
{
	if(!Widget) return;
	
	EColorThemeTarget TintColor = EColorThemeTarget::Background;
	EColorThemeTarget OutlineColor = EColorThemeTarget::Foreground;
	
	/*
	if(UUserWidget* UserWidget = Cast<UUserWidget>(Widget))
		UpdateWidgetTreeColorTheme(UserWidget->WidgetTree);
	
	if(UPanelWidget* PanelWidget = Cast<UPanelWidget>(Widget))
		for(int32 i = 0; i < PanelWidget->GetChildrenCount(); ++i)
			if(UWidget* ChildPanelWidget = PanelWidget->GetChildAt(i))
				UpdateWidgetColorTheme(ChildPanelWidget);
	*/
	
	if(UBorder* Border = Cast<UBorder>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsBorder)
		
		if(TintColor != EColorThemeTarget::None)
		{
			Border->SetBrushColor(TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color);
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			Border->Background.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UCheckBox* CheckBox = Cast<UCheckBox>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsCheckBox)

		bool bIgnoreTintOnChecked = false;
		if(UPsCheckBox* PsCheckBox = Cast<UPsCheckBox>(Widget))
			bIgnoreTintOnChecked = PsCheckBox->bIgnoreTintOnChecked;
		
		if(TintColor != EColorThemeTarget::None)
		{
			CheckBox->WidgetStyle.UncheckedImage       .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.UncheckedHoveredImage.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.UncheckedPressedImage.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			if(!bIgnoreTintOnChecked)
			{
				CheckBox->WidgetStyle.CheckedImage         .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
				CheckBox->WidgetStyle.CheckedHoveredImage  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
				CheckBox->WidgetStyle.CheckedPressedImage  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			}
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			CheckBox->WidgetStyle.UncheckedImage       .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.UncheckedHoveredImage.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.UncheckedPressedImage.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.CheckedImage         .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.CheckedHoveredImage  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			CheckBox->WidgetStyle.CheckedPressedImage  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UImage* Image = Cast<UImage>(Widget))
	{
		TintColor = EColorThemeTarget::None;
		
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsImage)
		
		if(TintColor != EColorThemeTarget::None)
		{
			Image->Brush.TintColor = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			Image->Brush.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(UWidget* ParentWidget = Image->GetParent())
			if (UButton* ParentButton = Cast<UButton>(ParentWidget))
				if(UUMG_PS_Small_Button* PsButton = Cast<UUMG_PS_Small_Button>(ParentButton))
					PsButton->SynchronizeButtonProperties();
		
		return;
	}
	
	if(UButton* Button = Cast<UButton>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsButton)
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UUMG_PS_Small_Button)
		
		if(TintColor != EColorThemeTarget::None)
		{
			Button->WidgetStyle.Normal  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Pressed .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Hovered .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Disabled.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			Button->WidgetStyle.Normal  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Pressed .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Hovered .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Button->WidgetStyle.Disabled.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(USlider* Slider = Cast<USlider>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsSlider)
		
		if(TintColor != EColorThemeTarget::None)
		{
			Slider->WidgetStyle.NormalThumbImage. TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.NormalBarImage.   TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.HoveredThumbImage.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.HoveredBarImage.  TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			Slider->WidgetStyle.NormalThumbImage. OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.NormalBarImage.   OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.HoveredThumbImage.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			Slider->WidgetStyle.HoveredBarImage.  OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UComboBoxString* ComboBoxString = Cast<UComboBoxString>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsComboBoxString)
		
		if(TintColor != EColorThemeTarget::None)
		{
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Normal  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Pressed .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Hovered .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Disabled.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			
			ComboBoxString->WidgetStyle.ComboButtonStyle.MenuBorderBrush.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Normal  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Pressed .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Hovered .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ComboBoxString->WidgetStyle.ComboButtonStyle.ButtonStyle.Disabled.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			
			ComboBoxString->WidgetStyle.ComboButtonStyle.MenuBorderBrush.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			
			ComboBoxString->WidgetStyle.ComboButtonStyle.DownArrowImage.TintColor = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UEditableTextBox* EditableTextBox = Cast<UEditableTextBox>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsEditableTextBox)
		
		if(TintColor != EColorThemeTarget::None)
		{
			EditableTextBox->WidgetStyle.BackgroundImageNormal  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageFocused .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageHovered .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageReadOnly.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			EditableTextBox->WidgetStyle.BackgroundImageNormal  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageFocused .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageHovered .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			EditableTextBox->WidgetStyle.BackgroundImageReadOnly.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UInputKeySelector* InputKeySelector = Cast<UInputKeySelector>(Widget))
	{
		if(TintColor != EColorThemeTarget::None)
		{
			InputKeySelector->WidgetStyle.Normal. TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			InputKeySelector->WidgetStyle.Hovered.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			InputKeySelector->WidgetStyle.Pressed.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			InputKeySelector->WidgetStyle.Normal. OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			InputKeySelector->WidgetStyle.Hovered.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			InputKeySelector->WidgetStyle.Pressed.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UMultiLineEditableTextBox* MultiLineEditableTextBox = Cast<UMultiLineEditableTextBox>(Widget))
	{
		USER_INTERFACE_STATICS_CAST_COLOR_THEME(UPsMultiLineEditableTextBox)
		
		if(TintColor != EColorThemeTarget::None)
		{
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageNormal  .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageFocused .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageHovered .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageReadOnly.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageNormal  .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageFocused .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageHovered .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			MultiLineEditableTextBox->WidgetStyle.BackgroundImageReadOnly.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(UScrollBox* ScrollBox = Cast<UScrollBox>(Widget))
	{
		if(TintColor != EColorThemeTarget::None)
		{
			ScrollBox->WidgetBarStyle.NormalThumbImage .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ScrollBox->WidgetBarStyle.HoveredThumbImage.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ScrollBox->WidgetBarStyle.DraggedThumbImage.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			ScrollBox->WidgetBarStyle.NormalThumbImage .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ScrollBox->WidgetBarStyle.HoveredThumbImage.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			ScrollBox->WidgetBarStyle.DraggedThumbImage.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		return;
	}
	
	if(USpinBox* SpinBox = Cast<USpinBox>(Widget))
	{
		if(TintColor != EColorThemeTarget::None)
		{
			SpinBox->WidgetStyle.BackgroundBrush       .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.ActiveBackgroundBrush .TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.HoveredBackgroundBrush.TintColor = TintColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
		}
		
		if(OutlineColor != EColorThemeTarget::None)
		{
			SpinBox->WidgetStyle.BackgroundBrush       .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.ActiveBackgroundBrush .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.HoveredBackgroundBrush.OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.ActiveFillBrush       .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.HoveredFillBrush      .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			SpinBox->WidgetStyle.InactiveFillBrush     .OutlineSettings.Color = OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color;
			
			SpinBox->WidgetStyle.ActiveFillBrush       .TintColor = UMG_STYLE_COLOR_TEXT_UNHOVERED * (OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color);
			SpinBox->WidgetStyle.HoveredFillBrush      .TintColor = UMG_STYLE_COLOR_TEXT_UNHOVERED * (OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color);
			SpinBox->WidgetStyle.InactiveFillBrush     .TintColor = UMG_STYLE_COLOR_TEXT_UNHOVERED * (OutlineColor == EColorThemeTarget::Foreground ? FPortalSolverSettings::UI_Foreground_Color : FPortalSolverSettings::UI_Background_Color);
		}
		
		return;
	}
}

PRAGMA_ENABLE_DEPRECATION_WARNINGS

void FUserInterfaceStatics::RemoveMenuUnsafe(TWeakObjectPtr<UUI_Base>& Menu)
{
	Menu->OnPop();
	Menu->RemoveFromParent();
	Menu = nullptr;
}
