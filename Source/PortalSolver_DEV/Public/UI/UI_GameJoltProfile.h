// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_GameJoltProfile.generated.h"

class UUMG_PS_Small_Button;
class UUI_GameJoltTrophie;
class UTextBlock;
class UWrapBox;
class UImage;

USTRUCT(BlueprintType)
struct FGameJoltTrophie
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameJolt Trophie")
	int TrophieId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameJolt Trophie")
	UTexture* TrophieAvatar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameJolt Trophie", meta = (ToolTip = "Используется код из локализора"))
	FString TrophieTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameJolt Trophie", meta = (ToolTip = "Используется код из локализора"))
	FString TrophieDescription;
	
	UPROPERTY()
	UUI_GameJoltTrophie* TrophieUI;
};

UCLASS()
class PORTALSOLVER_DEV_API UUI_GameJoltProfile : public UUI_Base
{
	GENERATED_BODY()

public:
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UUMG_PS_Small_Button* B_LogOut;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UUMG_PS_Small_Button* Back_Button;
	
	// IMAGES //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UImage* I_Avatar;

	
	// TEXT BLOCKS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UTextBlock* TB_Nickname;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UTextBlock* TB_SerialDesignation;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UTextBlock* TB_Description;

	
	// TEXT BLOCKS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Profile Menu|General")
	UWrapBox* WB_TrophiesContainer;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameJolt Profile Menu|Settings")
	TArray<FGameJoltTrophie> Trophies;
	
	UFUNCTION()
	void LogOut_Button_Click() { FUserInterfaceStatics::PushMenu(EUserMenu::PS_GameJoltLogOutConfirm, false); }
	
	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); };

	virtual void NativeConstruct() override;

private:
	void UpdateGameJoltUserData();
	void UpdateGameJoltTrophieData();
};
