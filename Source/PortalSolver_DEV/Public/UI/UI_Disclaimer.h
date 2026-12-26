// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UI_MainMenu.h"
#include "UI_Disclaimer.generated.h"

class UUMG_PS_Small_Button;
class UTextBlock;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Disclaimer : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Disclaimer;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Continue;

	UFUNCTION()
	void Continue_Click();
	
	virtual void NativeConstruct() override;
};
