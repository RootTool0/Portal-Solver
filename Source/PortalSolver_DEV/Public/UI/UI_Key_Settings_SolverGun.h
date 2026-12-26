// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_Key_Settings_SolverGun.generated.h"

class UPsInputKeySelector;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Key_Settings_SolverGun : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Use;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Rotate;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Throw;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_CallbackPing;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Special;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPsInputKeySelector* IKS_Freeze;
	
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// UPsInputKeySelector* IKS_Experimental;
	
	virtual void NativeConstruct() override;
	void UpdateInputKeySelectors();
};
