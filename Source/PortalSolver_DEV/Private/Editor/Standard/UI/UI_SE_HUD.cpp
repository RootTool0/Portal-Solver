// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_HUD.h"

#include "PortalSolverTemplates.h"
#include "Components/Border.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/WrapBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

static constexpr EPortalSolverClass Classes[] =
{
	EPortalSolverClass::ButtonElement,
	EPortalSolverClass::PedestalButtonElement,
	
	EPortalSolverClass::LaserTxElement,
	EPortalSolverClass::LaserRxElement,
	EPortalSolverClass::LaserRelayElement,
	EPortalSolverClass::LaserPanelElement,
	
	EPortalSolverClass::WeightCubeElement,
	EPortalSolverClass::LaserCubeElement
};

UTexture2D* GetElementIcon(EPortalSolverClass Class)
{
	switch (Class)
	{
	default: return nullptr;
		
	// case EPortalSolverClass::DoorElement:           return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_Door.T_Door");
	case EPortalSolverClass::ButtonElement: return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_Button.T_Button");
	case EPortalSolverClass::PedestalButtonElement: return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_PedestalButton.T_PedestalButton");
		
	case EPortalSolverClass::LaserTxElement:    return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_LaserTx.T_LaserTx");
	case EPortalSolverClass::LaserRxElement:    return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_LaserRx.T_LaserRx");
	case EPortalSolverClass::LaserRelayElement: return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_LaserRelay.T_LaserRelay");
	case EPortalSolverClass::LaserPanelElement: return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_LaserPlane.T_LaserPlane");
		
	case EPortalSolverClass::LaserCubeElement:  return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_LaserCube.T_LaserCube");
	case EPortalSolverClass::WeightCubeElement: return PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/UI/Editor/Standard/Icons/Elements/T_WeightCube.T_WeightCube");
	}
}

void UUI_SE_HUD::NativeConstruct()
{
	Super::NativeConstruct();
	
	
	if(B_Build) B_Build->OnClicked.AddDynamic(this, &UUI_SE_HUD::Build_Click);
	if(B_SpawnMenu) B_SpawnMenu->OnClicked.AddDynamic(this, &UUI_SE_HUD::B_SpawnMenu_Clicked);
	if(CBS_ContextMenu)
	{
		CBS_ContextMenu->AddOption(FLocalizationStatics::GetLocalizedString("UIE_Save"));
		CBS_ContextMenu->AddOption(FLocalizationStatics::GetLocalizedString("UIE_Build"));
		CBS_ContextMenu->AddOption(FLocalizationStatics::GetLocalizedString("UIE_Quit"));
		CBS_ContextMenu->OnSelectionChanged.AddDynamic(this, &UUI_SE_HUD::ContextMenu_SelectionChanged);
	}
	
	// if(B_ContextMenu) B_ContextMenu->OnClicked.AddDynamic(this, &UUI_SE_HUD::ContextMenu_Click);
	// if(MA_ContextMenu) MA_ContextMenu->OnGetUserMenuContentEvent.BindDynamic(this, &UUI_SE_HUD::ContextMenu_GetWidget);
	
	TSubclassOf<UUserWidget> SpawnWidgetAsset = FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_SpawnWidget);
	for(uint8 i = 0; i < 8; ++i)
	{
		EPortalSolverClass Class = Classes[i];
		// if(Class == EPortalSolverClass::EntryElevatorElement || Class == EPortalSolverClass::ExitElevatorElement) continue;
		
		UUI_SE_SpawnWidget* SpawnWidget = CreateWidget<UUI_SE_SpawnWidget>(this, SpawnWidgetAsset);
		SpawnWidget->Class = Class;
		SpawnWidget->SetPadding(FMargin(10.0f));
		SpawnWidget->AddToViewport();
		
		SpawnWidget->B_Image->SetBrushFromTexture(GetElementIcon(Class));
		SpawnWidget->SetDesiredSizeInViewport(CardSize);
		SpawnWidget->SetPadding(CardMargin);
		
		// SpawnWidget->TB_DisplayName->SetText(Cards[i].Name);
		
		FUserInterfaceStatics::UpdateWidgetTreeColorTheme(SpawnWidget->WidgetTree);
		WB_SpawnMenu->AddChildToWrapBox(SpawnWidget);
	}
}

FReply UUI_SE_HUD::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FVector2D LocalSize = InGeometry.GetLocalSize();
	
	if(bSpawnMenuOpened)
	{
		bool bMouseInside = FBox2D(FVector2D(0, 0), FVector2D(320, LocalSize.Y)).IsInside(InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition()));
		if(bMouseInside == bLastMouseInside) return FReply::Unhandled();
		bLastMouseInside = bMouseInside;
		
		if(!bMouseInside && CB_Pin->GetCheckedState() == ECheckBoxState::Unchecked)
			SetSpawnMenuOpenState(false);
	}
	else
	{
		if(FBox2D(FVector2D(0, LocalSize.Y / 2 - 329), FVector2D(20, LocalSize.Y / 2 + 329)).IsInside(InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition())))
		{
			SetSpawnMenuOpenState(true);
			bLastMouseInside = true;
		}
	}
	
	return FReply::Unhandled();
}

void UUI_SE_HUD::SetSpawnMenuOpenState(bool bState)
{
	bSpawnMenuOpened = bState;
	bSpawnMenuOpened ? PlayAnimationForward(WA_SpawnMenu_OpenClose, 1, false) : PlayAnimationReverse(WA_SpawnMenu_OpenClose, 1, false);
}

void UUI_SE_HUD::TryCloseSpawnMenu()
{
	if(CB_Pin->GetCheckedState() == ECheckBoxState::Unchecked)
		SetSpawnMenuOpenState(false);
}

void UUI_SE_HUD::Build_Click()
{
	FStandardEditorEngineCore::Build();
}

void UUI_SE_HUD::B_SpawnMenu_Clicked()
{
	if(bSpawnMenuOpened && CB_Pin->GetCheckedState() == ECheckBoxState::Checked)
		CB_Pin->SetCheckedState(ECheckBoxState::Unchecked);
	
	SetSpawnMenuOpenState(!bSpawnMenuOpened);
}

void UUI_SE_HUD::ContextMenu_SelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if(SelectionType == ESelectInfo::Direct) return;
	
	switch(CBS_ContextMenu->GetSelectedIndex())
	{
	case 0:	FStandardEditorEngineCore::ResolveSave(true); break;
	case 1:	FStandardEditorEngineCore::Build(); break;
	default:
	case 2:	FStandardEditorEngineCore::TravelToMainMenu(); break;
	}
	
	CBS_ContextMenu->ClearSelection();
}
