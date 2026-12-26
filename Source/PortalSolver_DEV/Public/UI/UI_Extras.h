// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Components/Border.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Extras.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UTextBlock;
class UImage;

USTRUCT(BlueprintType)
struct FScoreCard
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card")
	UTexture2D* Avatar = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card")
	FLinearColor AvatarColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card")
	FLinearColor NicknameColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card", meta=(ToolTip = "NOT Localized"))
	FText Nickname;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card", meta=(ToolTip = "Localized"))
	FText Role;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card", meta=(ToolTip = "Localized"))
	FText Description;
};

UCLASS()
class PORTALSOLVER_DEV_API UUI_Extras : public UUI_Base
{
	GENERATED_BODY()
	
public:
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* Back_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Button* B_Socials;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Button* B_Credits;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_ScoreCard_Left;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_ScoreCard_Right;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_Socials_YT;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_Socials_GJ;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_Socials_DS;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UUMG_PS_Small_Button* B_Socials_TG;
	
	// IMAGES //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UImage* Button_Cursor_Image;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UBorder* I_ScoreCard_Bottom_Background;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UImage* I_ScoreCard_Avatar;

	// TEXT BLOCKS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UTextBlock* TB_ScoreCard_Title;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UTextBlock* TB_ScoreCard_Role;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UTextBlock* TB_ScoreCard_Description;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UTextBlock* TB_ScoreCard_Bottom_Title;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|General")
	UTextBlock* TB_PageName;
	
	// CLICKS //
	UFUNCTION()
	void Socials_Button_Click() { UpdatePage(0); }
	UFUNCTION()
	void Credits_Button_Click() { UpdatePage(1); }
	
	UFUNCTION()
	void Socials_YT_Button_Click() { OpenLink(LinkYT); }
	UFUNCTION()
	void Socials_GJ_Button_Click() { OpenLink(LinkGJ); }
	UFUNCTION()
	void Socials_DS_Button_Click() { OpenLink(LinkDS); }
	UFUNCTION()
	void Socials_TG_Button_Click() { OpenLink(LinkTG); }
	
	UFUNCTION()
	void ScoreCard_Left_Button_Click();
	UFUNCTION()
	void ScoreCard_Right_Button_Click();
	
	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); };
	
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|Settings")
	TArray<FScoreCard> ScoreCards;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|Links")
	FString LinkYT;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|Links")
	FString LinkGJ;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|Links")
	FString LinkDS;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "Extras Menu|Links")
	FString LinkTG;
	
	virtual void NativeConstruct() override;

private:
	uint8 CurrentPage = -1;
	uint8 CurrentScoreCardIndex = 0;

	void UpdateScoreCard();
	void UpdatePage(uint8 NewPage);
	void OpenLink(const FString& URL);
};
