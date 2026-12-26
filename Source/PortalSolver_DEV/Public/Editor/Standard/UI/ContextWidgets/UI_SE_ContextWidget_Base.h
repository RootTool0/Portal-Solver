// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_ContextWidget_Base.generated.h"

class UTextBlock;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ContextWidget_Base : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_DisplayName;
	
	virtual void InitializeBinding(uint8 InValueOffset, void* InValuePtr);

protected:
	template<typename T> T& Value() { return *static_cast<T*>(ValuePtr); }
	
	uint8 ValueOffset;
	void* ValuePtr;
};
