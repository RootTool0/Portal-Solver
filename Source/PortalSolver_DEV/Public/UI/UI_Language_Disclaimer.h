// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
//#include "UI_Disclaimer.h"
#include "PortalSolverEnums.h"
#include "Base/UI_Base.h"
#include "Blueprint/UserWidget.h"
#include "UI_Language_Disclaimer.generated.h"

class UTextBlock;
class UUI_Disclaimer;
class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Language_Disclaimer : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* DisclaimerText;

	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Russian;
    
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_English;

//	UPROPERTY(EditAnywhere, meta = (BindWidget))
//	UUMG_PS_Small_Button* B_German;

//	UPROPERTY(EditAnywhere, meta = (BindWidget))
//	UUMG_PS_Small_Button* B_Belorussian;
	
//	UPROPERTY(EditAnywhere, meta = (BindWidget))
//	UUMG_PS_Small_Button* B_Spanish;
	
	//UPROPERTY(EditAnywhere, meta = (BindWidget))
	//UUMG_PS_Small_Button* B_Ukrainian;
	
	UFUNCTION() void B_Russian_Hover();
	UFUNCTION() void B_English_Hover();
	// UFUNCTION() void B_German_Hover();
	// UFUNCTION() void B_Belorussian_Hover();
	// UFUNCTION() void B_Spanish_Hover();
	// UFUNCTION() void Ukrainian_Button_Hover()   { SetLanguage(ELanguageType::Ukrainian,   L"Українська мова"); }
	
	UFUNCTION()
	void ClickAndSelfClose();
	
	virtual void NativeConstruct() override;
};
