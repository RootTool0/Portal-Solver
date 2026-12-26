// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_End_Title.generated.h"

class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_End_Title : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;

	UFUNCTION()
	void Back_Button_Click();
	
	virtual void NativeConstruct() override;
};
