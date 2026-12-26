#include "Editor/Standard/UI/UI_SE_ESC_UnsaveWarning.h"

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_ESC_UnsaveWarning::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Save) B_Save->OnClicked.AddDynamic(this, &UUI_SE_ESC_UnsaveWarning::Save_Click);
	if(B_Unsave) B_Unsave->OnClicked.AddDynamic(this, &UUI_SE_ESC_UnsaveWarning::Unsave_Click);
	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_SE_ESC_UnsaveWarning::Back_Click);
}

void UUI_SE_ESC_UnsaveWarning::Save_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "SAVED!");
	FStandardEditorEngineCore::Save();
	FStandardEditorEngineCore::BackToMainMenu();
}

void UUI_SE_ESC_UnsaveWarning::Unsave_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "UNSAVED!");
	FStandardEditorEngineCore::BackToMainMenu();
}

void UUI_SE_ESC_UnsaveWarning::Back_Click()
{
	FUserInterfaceStatics::PopMenu(1);
	FUserInterfaceStatics::HidePauseMenu();
}
