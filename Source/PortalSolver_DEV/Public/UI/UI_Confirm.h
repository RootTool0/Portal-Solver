// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_Confirm.generated.h"

class UUMG_PS_Small_Button;
class UButton;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Confirm : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* Back_Button;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UButton* B_Quit;
	
	UFUNCTION()
	void B_Quit_Click(){ UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false); }

	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); };
	
	virtual void NativeConstruct() override;
};
