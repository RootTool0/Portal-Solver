// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Fade.h"

void UUI_Fade::FadeTo(bool bToBlack, float InSpeed, const TFunction<void()>& InCallback)
{
	if(bCurrentFading) return;
	bCurrentFading = true;
	
	FWidgetAnimationDynamicEvent EndDelegate;
	EndDelegate.BindUFunction(this, FName("OnFadeFinished"));
	BindToAnimationFinished(FadeScreenAnimation, EndDelegate);
	PlayAnimation(FadeScreenAnimation, 0, 1, bToBlack ? EUMGSequencePlayMode::Forward : EUMGSequencePlayMode::Reverse, InSpeed);
	
	Callback = InCallback;
}

void UUI_Fade::OnFadeFinished()
{
	if(!bCurrentFading) return;
	bCurrentFading = false;
	
    UnbindAllFromAnimationFinished(FadeScreenAnimation);
	
	TFunction<void()> LocalCallback = Callback;
	Callback = nullptr;
    
	if(LocalCallback) LocalCallback();
}
