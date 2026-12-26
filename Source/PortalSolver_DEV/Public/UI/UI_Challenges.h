// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_Challenges.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UTextBlock;
class UBorder;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Challenges : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UTexture2D*> Thumbs;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Image_Thumb;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelTitle;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelDescription;
	

	// SOMETHING //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Button_Cursor_Image;

	
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Challenge_1_Button;

	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UUMG_PS_Button* Challenge_2_Button;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Play_Button;

	// LEADERBOARD //
	// TODO: Переименовать
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UBorder* B_LeaderBoard_Name;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_LeaderBoard_Name;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UBorder* B_LeaderBoard;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_LeaderBoard;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_LeaderBoard_Left;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UTextBlock* TB_LeaderBoard_Right;
	
	
	// CLICKS //
	UFUNCTION()
	void Challenge_1_Button_Click()  { ShowChallenge(0); }
	UFUNCTION()  
	void Challenge_2_Button_Click()  { ShowChallenge(1); }
	
	UFUNCTION()
	void Play_Button_Click();
	
	UFUNCTION()
	void Back_Button_Click();
	
	virtual void NativeConstruct() override;

private:
	static inline TWeakObjectPtr<UUI_Challenges> WeakThis;
	static void OnGameJoltSpeedrunScoresLoaded();
	
	int8 CurrentIndex = -1;
	
	void ShowChallenge(const int8 Index);
};
