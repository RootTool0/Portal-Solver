// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_SE_ESC_Menu_Play.generated.h"

class UUMG_PS_Button;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ESC_Menu_Play : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Continue;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Restart;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Options;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Back;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Cursor;
	
	UFUNCTION()
	void Continue_Click();
	
	UFUNCTION()
	void Restart_Click();
	
	UFUNCTION()
	void Options_Click();
	
	UFUNCTION()
	void Back_Click();
	
	virtual void NativeConstruct() override;
};
