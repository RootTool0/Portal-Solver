// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_Extras.h"

#include "UMG/UMG_PS_Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Statics/LocalizationStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_Extras::NativeConstruct()
{
	Super::NativeConstruct();

	Button_Cursor_Image->SetVisibility(ESlateVisibility::Hidden);
	
	// BUTTONS //
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_Extras::Back_Button_Click);
	if(B_Socials)
	{
		B_Socials->OnClicked.AddDynamic(this, &UUI_Extras::Socials_Button_Click);
		B_Socials->InitButtonCursorImage(Button_Cursor_Image);
	}
	if(B_Credits)
	{
		B_Credits->OnClicked.AddDynamic(this, &UUI_Extras::Credits_Button_Click);
		B_Credits->InitButtonCursorImage(Button_Cursor_Image);
	}
	if(B_ScoreCard_Left) B_ScoreCard_Left->OnClicked.AddDynamic(this, &UUI_Extras::ScoreCard_Left_Button_Click);
	if(B_ScoreCard_Right) B_ScoreCard_Right->OnClicked.AddDynamic(this, &UUI_Extras::ScoreCard_Right_Button_Click);

	if(B_Socials_YT) B_Socials_YT->OnClicked.AddDynamic(this, &UUI_Extras::Socials_YT_Button_Click);
	if(B_Socials_GJ) B_Socials_GJ->OnClicked.AddDynamic(this, &UUI_Extras::Socials_GJ_Button_Click);
	if(B_Socials_DS) B_Socials_DS->OnClicked.AddDynamic(this, &UUI_Extras::Socials_DS_Button_Click);
	if(B_Socials_TG) B_Socials_TG->OnClicked.AddDynamic(this, &UUI_Extras::Socials_TG_Button_Click);
	
	for(FScoreCard& ScoreCard : ScoreCards)
	{
		ScoreCard.Role        = FLocalizationStatics::GetLocalizedText(ScoreCard.Role);
		ScoreCard.Description = FLocalizationStatics::GetLocalizedText(ScoreCard.Description);
	}

	Socials_Button_Click();
}

void UUI_Extras::ScoreCard_Left_Button_Click()
{
	if (ScoreCards.Num() == 0) return;
	
	CurrentScoreCardIndex = (CurrentScoreCardIndex - 1 + ScoreCards.Num()) % ScoreCards.Num();
	UpdateScoreCard();
}

void UUI_Extras::ScoreCard_Right_Button_Click()
{
	if (ScoreCards.Num() == 0) return;
	
	CurrentScoreCardIndex = (CurrentScoreCardIndex + 1) % ScoreCards.Num();
	UpdateScoreCard();
}

void UUI_Extras::UpdateScoreCard()
{
	const FScoreCard& CurrentScoreCard = ScoreCards[CurrentScoreCardIndex];
	
	if(CurrentScoreCard.Avatar) I_ScoreCard_Avatar->SetBrushFromTexture(CurrentScoreCard.Avatar);
	
	FSlateBrush SlateBrush = I_ScoreCard_Avatar->GetBrush();
	SlateBrush.OutlineSettings.Color = CurrentScoreCard.AvatarColor;
	I_ScoreCard_Avatar->SetBrush(SlateBrush);
	
	FSlateFontInfo SlateFontInfo = TB_ScoreCard_Title->GetFont();
	SlateFontInfo.OutlineSettings.OutlineColor = CurrentScoreCard.NicknameColor;
	TB_ScoreCard_Title->SetFont(SlateFontInfo);

	TB_ScoreCard_Title->SetText(CurrentScoreCard.Nickname);
	TB_ScoreCard_Bottom_Title->SetText(CurrentScoreCard.Nickname);
	
	TB_ScoreCard_Role->SetText(CurrentScoreCard.Role);
	
	TB_ScoreCard_Description->SetText(CurrentScoreCard.Description);
}

void UUI_Extras::UpdatePage(uint8 NewPage)
{
	if(NewPage == CurrentPage) return;
	CurrentPage = NewPage;
	
	auto SetWidgetVisibility = [this](uint8 Num, UWidget* Widget)
	{
		if (Widget) Widget->SetVisibility(CurrentPage == Num ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	};
	
	SetWidgetVisibility(0, B_Socials_YT);
	SetWidgetVisibility(0, B_Socials_GJ);
	SetWidgetVisibility(0, B_Socials_DS);
	SetWidgetVisibility(0, B_Socials_TG);
	
	SetWidgetVisibility(1, B_ScoreCard_Left);
	SetWidgetVisibility(1, B_ScoreCard_Right);
	SetWidgetVisibility(1, I_ScoreCard_Avatar);
	SetWidgetVisibility(1, I_ScoreCard_Bottom_Background);
	SetWidgetVisibility(1, TB_ScoreCard_Title);
	SetWidgetVisibility(1, TB_ScoreCard_Role);
	SetWidgetVisibility(1, TB_ScoreCard_Description);
	SetWidgetVisibility(1, TB_ScoreCard_Bottom_Title);

	switch(CurrentPage)
	{
		case 0: TB_PageName->SetText(FText::FromString("\"FindUs.txt\"")); break;
		case 1: TB_PageName->SetText(FText::FromString("\"ThankYouAll.txt\"")); break;
		default: break;
	}

	if(CurrentPage == 1) UpdateScoreCard();
}

void UUI_Extras::OpenLink(const FString& URL)
{
	if (!URL.IsEmpty()) FPlatformProcess::LaunchURL(*URL, nullptr, nullptr);
	else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Link is empty!");
}
