// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_HUD.h"

#include "Components/MenuAnchor.h"
#include "Components/WrapBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_HUD::NativeConstruct()
{
	Super::NativeConstruct();
	
	UWorld* World = GetWorld();
	
	if(B_Build) B_Build->OnClicked.AddDynamic(this, &UUI_SE_HUD::Build_Click);
	if(B_SpawnMenu) B_SpawnMenu->OnClicked.AddDynamic(this, &UUI_SE_HUD::SpawnMenu_Click);
	if(B_ContextMenu) B_ContextMenu->OnClicked.AddDynamic(this, &UUI_SE_HUD::ContextMenu_Click);
	if(MA_ContextMenu) MA_ContextMenu->OnGetUserMenuContentEvent.BindDynamic(this, &UUI_SE_HUD::ContextMenu_GetWidget);
	
	TSubclassOf<UUserWidget> SpawnWidgetAsset = FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_SpawnWidget);
	for(uint8 i = 0; i < static_cast<uint8>(EStandardEditorClass::Count); ++i)
	{
		EStandardEditorClass Class = static_cast<EStandardEditorClass>(i);
		if(Class == EStandardEditorClass::Wall || Class == EStandardEditorClass::EntryElevatorElement || Class == EStandardEditorClass::ExitElevatorElement) continue;
		
		UUI_SE_SpawnWidget* SpawnWidget = CreateWidget<UUI_SE_SpawnWidget>(World, SpawnWidgetAsset);
		SpawnWidget->Bind(Class);
		SpawnWidget->SetPadding(FMargin(10.0f));
		SpawnWidget->AddToViewport();
		
		WB_SpawnMenu->AddChildToWrapBox(SpawnWidget);
	}
}

void UUI_SE_HUD::SetSpawnMenuOpenState(bool bState)
{
	bSpawnMenuOpened = bState;
	bSpawnMenuOpened ? PlayAnimationForward(WA_SpawnMenu_OpenClose, 1, false) : PlayAnimationReverse(WA_SpawnMenu_OpenClose, 1, false);
}

void UUI_SE_HUD::SetContextMenuOpenState(bool bState)
{
	bContextMenuOpened = bState;
	MA_ContextMenu->IsOpen() ? MA_ContextMenu->Close() : MA_ContextMenu->Open(true);
}

void UUI_SE_HUD::Build_Click()
{
	FStandardEditorEngineCore::Build(true);
}

UUserWidget* UUI_SE_HUD::ContextMenu_GetWidget()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Test_Get");
	return CreateWidget<UUserWidget>(GetWorld(), FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_HUD_ContextWidget));
}

/*
void UUI_SE_HUD::CB_Changed(bool bState)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, bState ? "AutoSave enabled" : "AutoSave disabled");
	
	FPortalSolverSettings::StandardEditor_Autosave = bState;
	FPortalSolverSettings::Save();

	if(bState) UStandardEditorEngineCore::GetOrCreate(this)->Save();
}
*/
