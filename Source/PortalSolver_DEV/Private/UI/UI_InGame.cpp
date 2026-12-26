// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_InGame.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"


void UUI_InGame::NativeConstruct()
{
	Super::NativeConstruct();
	PlayAnimation(FadeHintAnimation, 0.0f, 1, EUMGSequencePlayMode::Forward, 0.0f, false);
	StopAnimation(FadeHintAnimation);
	SetESCBackgroundVisible(false);
}

void UUI_InGame::SetCursorVisible(bool bVisible) const
{
	I_Cursor->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

#define UI_IN_GAME_ABSOLUTE_SOLVER_CURSOR_FADE_SPEED 4.f

void UUI_InGame::SetCursorAbsoluteSolverState(bool bState)
{
	if(bState == bCursorAbsoluteSolverState) return;
	
    bState ? ShowAnimation(FadeCursorAnimation, UI_IN_GAME_ABSOLUTE_SOLVER_CURSOR_FADE_SPEED) :
	HideAnimaion(FadeCursorAnimation, UI_IN_GAME_ABSOLUTE_SOLVER_CURSOR_FADE_SPEED);

	bCursorAbsoluteSolverState = bState;
}

void UUI_InGame::SetESCBackgroundVisible(bool bVisible) const
{
	I_ESCBackgound->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);;
	I_PauseText->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);;
	I_PauseThingy->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);;
}

void UUI_InGame::SetHintData(FString Title, FString Text, UTexture2D* Texture, FLinearColor Color)
{
	TB_Title->SetText(FText::FromString(Title));
	TB_Text->SetText(FText::FromString(Text));
	if(Texture)
	{
		I_Hint->SetVisibility(ESlateVisibility::Visible);
		I_Hint->SetColorAndOpacity(Color);
		I_Hint->SetBrushFromTexture(Texture);
	}
	else I_Hint->SetVisibility(ESlateVisibility::Hidden);
}

#define UI_IN_GAME_HINT_FADE_DURATION 1.5f
void UUI_InGame::CallHint(float Delay)
{
	if(!bCurrentHintState) ShowHint();
	bCurrentHintState = true;
	
	GetWorld()->GetTimerManager().SetTimer(TH_Hint, FTimerDelegate::CreateLambda([this]()
	{
		HideHint();
	}), Delay + UI_IN_GAME_HINT_FADE_DURATION, false);
}

#define UI_IN_GAME_HINT_FADE_SPEED 1 / UI_IN_GAME_HINT_FADE_DURATION
void UUI_InGame::ShowHint()
{
    ShowAnimation(FadeHintAnimation, UI_IN_GAME_HINT_FADE_SPEED);
	GetWorld()->GetTimerManager().ClearTimer(TH_Hint);
}

void UUI_InGame::HideHint()
{
	HideAnimaion(FadeHintAnimation, UI_IN_GAME_HINT_FADE_SPEED);
	bCurrentHintState = false;
}

// Animations
void UUI_InGame::ShowAnimation(UWidgetAnimation* Animation, float Speed)
{
	if(!Animation) return;
	
	// PlayAnimation(Animation, GetAnimationCurrentTime(Animation), 1, EUMGSequencePlayMode::Forward, Speed);
	PlayAnimationForward(Animation, 1, false);
}

void UUI_InGame::HideAnimaion(UWidgetAnimation* Animation, float Speed)
{
	if(!Animation) return;
	
	// float Time = GetAnimationCurrentTime(Animation);
	// PlayAnimation(Animation, Time == 0 ? 0 : 1 - Time, 1, EUMGSequencePlayMode::Reverse, Speed);
	PlayAnimationReverse(Animation, 1, false);
}
