// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "UI_SE_LoadWidget.h"
#include "Base/UI_Base.h"
#include "UI_SE_Load.generated.h"

class UScrollBox;
class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_Load : public UUI_Base
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UScrollBox* SB_List;
	
	UPROPERTY(EditAnywhere, Category = "Load Menu")
	FVector2D LoadWidgetSize = FVector2D(100, 100);

	UPROPERTY(EditAnywhere, Category = "Load Menu")
	FMargin LoadWidgetPadding;
	
	virtual void NativeConstruct() override;
	
	void OnLoadWidgetCallback(const UUI_SE_LoadWidget* InLoadWidget, int32 InIndex);

private:
	TArray<FString> FileNames;
};
