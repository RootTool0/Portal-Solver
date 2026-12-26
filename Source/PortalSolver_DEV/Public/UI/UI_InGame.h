// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_InGame.generated.h"

class UTextBlock;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_InGame : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Title;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Text;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Cursor;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Hint;
    
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_ESCBackgound;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_PauseText;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_PauseThingy;
	
	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim))
	UWidgetAnimation* FadeHintAnimation;

	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim))
	UWidgetAnimation* FadeCursorAnimation;
	
	virtual void NativeConstruct() override;
	
	void SetCursorVisible(bool bVisible) const;
	void SetCursorAbsoluteSolverState(bool bState);
	void SetESCBackgroundVisible(bool bVisible) const;
	
	void SetHintData(FString Title, FString Text, UTexture2D* Texture, FLinearColor Color = FLinearColor::White);
	void CallHint(float Delay);
	void ShowHint();
	void HideHint();

private:
	bool bCursorAbsoluteSolverState = false;
	bool bCurrentHintState = false;
	
	UPROPERTY()
	FTimerHandle TH_Hint;
	
	void ShowAnimation(UWidgetAnimation* Animation, float Speed);
	void HideAnimaion(UWidgetAnimation* Animation, float Speed);
};
