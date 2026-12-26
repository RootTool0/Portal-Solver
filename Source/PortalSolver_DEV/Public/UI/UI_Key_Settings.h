// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_Key_Settings.generated.h"

class UUMG_PS_Small_Button;
class UUMG_PS_Button;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Key_Settings : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Back;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Movement;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_SolverGun;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Button* B_Another;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Cursor;
	
	UFUNCTION()
	void B_Back_Click();
	
	UFUNCTION()
	void B_Movement_Click();
	
	UFUNCTION()
	void B_SolverGun_Click();
	
	UFUNCTION()
	void B_Another_Click();
	
	virtual void OnPop() override;
	virtual void NativeConstruct() override;
};
