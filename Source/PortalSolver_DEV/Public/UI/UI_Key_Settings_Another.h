// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_Key_Settings_Another.generated.h"

class UPsInputKeySelector;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Key_Settings_Another : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Flashlight;
	
	virtual void NativeConstruct() override;
	void UpdateInputKeySelectors();
};
