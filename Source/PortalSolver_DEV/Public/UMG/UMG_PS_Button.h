// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.
#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "UMG_PS_Button.generated.h"

class UTextBlock;
class UImage;

// Я сожалею, что прошлый я, дал такое тупое имя этому классу... Но ничего не исправить - слишком много зависимости на один квадратный байт
UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UUMG_PS_Button : public UButton
{
	GENERATED_BODY()
	
public:
	UUMG_PS_Button();
	
	UPROPERTY()
	UImage* I_Cursor;
	
	UPROPERTY()
	UTextBlock* TB_TextBlock;
	
	UFUNCTION()
	void Hovered();
	UFUNCTION()
	void Unhovered();
	UFUNCTION()
	void Clicked();
	
	virtual void SynchronizeProperties() override;
	void InitButtonCursorImage(UImage* Image);

private:
	bool bHovered = false;
};
