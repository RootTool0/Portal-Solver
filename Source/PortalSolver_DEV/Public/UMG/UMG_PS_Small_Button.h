// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Components/Button.h"
#include "UMG_PS_Small_Button.generated.h"

class UTextBlock;
class UImage;

// Я сожалею, что прошлый я, дал такое тупое имя этому классу... Но ничего не исправить - слишком много зависимости на один квадратный байт
UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UUMG_PS_Small_Button : public UButton
{
	GENERATED_BODY()
	
public:
	UUMG_PS_Small_Button();
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget TintColor = EColorThemeTarget::Background;
	
	UPROPERTY(EditAnywhere, Category="Portal Solver Color Theme")
	EColorThemeTarget OutlineColor = EColorThemeTarget::Foreground;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Portal Solver Small Button")
	TArray<UTextBlock*> TB_Addiotionals;
	
	virtual void SynchronizeProperties() override;
	
	void SynchronizeButtonProperties();

private:
	bool bHovered = false;
	bool bBackButton = false;
	
	FLinearColor CachedChildColor;
	
	UFUNCTION()
	void Hovered();
	UFUNCTION()
	void Unhovered();
	UFUNCTION()
	void Clicked();

	void Update();
};
