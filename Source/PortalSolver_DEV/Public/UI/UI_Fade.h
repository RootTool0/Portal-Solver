// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_Fade.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API UUI_Fade : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim))
	UWidgetAnimation* FadeScreenAnimation;
	
	virtual void NativeConstruct() override { bCurrentFading = false; }
	
	void FadeToBlack(float Speed, const TFunction<void()>& InCallback) { FadeTo(true, Speed, InCallback); }
	void FadeToWhite(float Speed, const TFunction<void()>& InCallback) { FadeTo(false, Speed, InCallback); }
	
	static inline bool bCurrentFading = false;

private:
	void FadeTo(bool bToBlack, float InSpeed, const TFunction<void()>& InCallback);

	UFUNCTION()
	void OnFadeFinished();
	
	TFunction<void()> Callback;
};
