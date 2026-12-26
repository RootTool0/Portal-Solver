// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"
#include "UI_SE_ContextWidget_Color.generated.h"

class UBorder;
class USpinBox;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ContextWidget_Color : public UUI_SE_ContextWidget_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USpinBox* SB_R;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USpinBox* SB_G;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	USpinBox* SB_B;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UBorder* B_Result;
	
	virtual void InitializeBinding(uint8 InValueOffset, void* InValuePtr) override;
	
	UFUNCTION()
	void SB_R_Changed(float InValue);
	
	UFUNCTION()
	void SB_G_Changed(float InValue);
	
	UFUNCTION()
	void SB_B_Changed(float InValue);

private:
	void UpdateColor();
};
