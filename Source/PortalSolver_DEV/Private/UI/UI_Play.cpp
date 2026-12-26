// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Play.h"

#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Button.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Play::Back_Button_Click()
{
	FUserInterfaceStatics::PopMenu(); 
}

void UUI_Play::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Play::Back_Button_Click);
	if(Continue_Button)
	{
		Continue_Button->InitButtonCursorImage(Button_Cursor_Image);
		Continue_Button->OnClicked.AddDynamic(this, &UUI_Play::Continue_Button_Click);
	}
	if(Load_Button)
	{
		Load_Button->InitButtonCursorImage(Button_Cursor_Image);
		Load_Button->OnClicked.AddDynamic(this, &UUI_Play::Load_Button_Click);
	}
	if(Chapters_Button)
	{
		Chapters_Button->InitButtonCursorImage(Button_Cursor_Image);
		Chapters_Button->OnClicked.AddDynamic(this, &UUI_Play::Chapters_Button_Click);
	}
	if(Challenges_Button)
	{
		Challenges_Button->InitButtonCursorImage(Button_Cursor_Image);
		Challenges_Button->OnClicked.AddDynamic(this, &UUI_Play::Challenges_Button_Click);
	}
	
	/*
	if(Tutorial_Button)
	{
		Tutorial_Button->InitButtonCursorImage(Button_Cursor_Image);
		Tutorial_Button->OnClicked.AddDynamic(this, &UUI_Play::Tutorial_Button_Click);
	}
	*/
}

void UUI_Play::Continue_Button_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "NothingToShow");
}

void UUI_Play::Load_Button_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "NothingToShow");
}

void UUI_Play::Chapters_Button_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Singleplayer);
}

void UUI_Play::Challenges_Button_Click()
{
	FUserInterfaceStatics::PushMenu(EUserMenu::PS_Challenges);
}

/*
void UUI_Play::Tutorial_Button_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Not implemented, Work in progress");
	// UPortalSolver::LevelType = ELevelType::Game;
	// FLevelLoaderStatics::LoadLevel(ELevelName::Tutorial);
}
*/
