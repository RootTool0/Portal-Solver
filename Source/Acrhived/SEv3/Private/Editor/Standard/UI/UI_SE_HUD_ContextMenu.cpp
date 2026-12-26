#include "Editor/Standard/UI/UI_SE_HUD_ContextMenu.h"

#include "Components/WrapBox.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_HUD_ContextMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_New) B_New->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::New_Click);
	if(B_Open) B_Open->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::Open_Click);
	if(B_Save) B_Save->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::Save_Click);
	if(B_SaveAs) B_SaveAs->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::SaveAs_Click);
	if(B_Build) B_Build->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::Build_Click);
	if(B_Quit) B_Quit->OnClicked.AddDynamic(this, &UUI_SE_HUD_ContextMenu::Quit_Click);
}

void UUI_SE_HUD_ContextMenu::New_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "New_Click");
}

void UUI_SE_HUD_ContextMenu::Open_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Open_Click");
}

void UUI_SE_HUD_ContextMenu::Save_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Save_Click");
}

void UUI_SE_HUD_ContextMenu::SaveAs_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "SaveAs_Click");
}

void UUI_SE_HUD_ContextMenu::Build_Click()
{
	FStandardEditorEngineCore::Build(true);
}

void UUI_SE_HUD_ContextMenu::Quit_Click()
{
	FStandardEditorEngineCore::BackToMainMenu();
}
