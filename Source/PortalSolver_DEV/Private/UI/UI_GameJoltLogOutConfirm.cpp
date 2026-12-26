// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_GameJoltLogOutConfirm.h"

#include "Statics/GameJoltStatics.h"
#include "UI/UI_MainMenu.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_GameJoltLogOutConfirm::NativeConstruct()
{
	Super::NativeConstruct();
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_GameJoltLogOutConfirm::Back_Button_Click);
	if(B_GJ_LogOut) B_GJ_LogOut->OnClicked.AddDynamic(this, &UUI_GameJoltLogOutConfirm::LogOut_Button_Click);
}

void UUI_GameJoltLogOutConfirm::LogOut_Button_Click()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "GameJolt Log Out");
	FGameJoltStatics::Logout();
	FUserInterfaceStatics::PopMenu(2);
}
