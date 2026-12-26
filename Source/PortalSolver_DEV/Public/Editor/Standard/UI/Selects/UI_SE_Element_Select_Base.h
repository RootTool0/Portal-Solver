// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_Element_Select_Base.generated.h"

class UWidget;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_Element_Select_Base : public UUserWidget
{
	GENERATED_BODY()
	// В StandardEditorEngineCore я выделяю размер виджета 600 на 600
	// "WidgetComponent->SetDrawSize(FVector2D(600));"
	// Что в 3 раза больше чем нужно
	// Развлейся ;)

public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	uint8 ResultData;

	void InitializeResultData(uint8 InResultData) { ResultData = InResultData; UpdateResultData(); }  
	
	virtual uint8 ProcessResultData(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) { return 0; };
	virtual void UpdateResultData() {};

private:
	bool bIsDragging = false;
};
