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
