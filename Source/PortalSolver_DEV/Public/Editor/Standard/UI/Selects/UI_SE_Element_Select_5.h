// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UI_SE_Element_Select_Base.h"
#include "UI_SE_Element_Select_5.generated.h"

class UWidget;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_Element_Select_5 : public UUI_SE_Element_Select_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UWidget* Widget;
	
	virtual uint8 ProcessResultData(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void UpdateResultData() override;
	
	static inline const FVector2D DirectionsTable[] =
	{
		FVector2D( 0.f,  0.f),
		FVector2D( 1.f,  0.f),
		FVector2D(-1.f,  0.f),
		FVector2D( 0.f,  1.f),
		FVector2D( 0.f, -1.f)
	};
};
