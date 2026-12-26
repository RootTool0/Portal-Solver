// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_Play.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Play : public UUI_Base
{
	GENERATED_BODY()
	
public:
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* Continue_Button;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* Load_Button;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* Chapters_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* Challenges_Button;
	
//	UPROPERTY(EditAnywhere, meta = (BindWidget))
//	UUMG_PS_Button* Tutorial_Button;
	
	// SOMETHING //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Button_Cursor_Image;
	
	// CLICKS //
	UFUNCTION()
	void Continue_Button_Click();

	UFUNCTION()
	void Load_Button_Click();

	UFUNCTION()
	void Chapters_Button_Click();

	UFUNCTION()
	void Challenges_Button_Click();

//	UFUNCTION()
//	void Tutorial_Button_Click();
	
	UFUNCTION()
	void Back_Button_Click();
	
	virtual void NativeConstruct() override;
};
