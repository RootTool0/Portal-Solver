// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_SE_UnsavedWarning.generated.h"

class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_UnsavedWarning : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Back;

	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); }
    
	virtual void NativeConstruct() override;
	
};
