// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_SE_ESC_UnsaveWarning.generated.h"

class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ESC_UnsaveWarning : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Save;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Unsave;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Back;
	
	UFUNCTION()
	void Save_Click();
	
	UFUNCTION()
	void Unsave_Click();
	
	UFUNCTION()
	void Back_Click();
	
	virtual void NativeConstruct() override;
};
