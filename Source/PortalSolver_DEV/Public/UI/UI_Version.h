// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_Version.generated.h"

class UTextBlock;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Version : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_Default;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_SDK;
	
	virtual void NativeConstruct() override;
};
