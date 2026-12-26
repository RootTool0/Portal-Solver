// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_SpawnWidget.generated.h"

enum class EStandardEditorClass : uint8;

;
class UTextBlock;
class UButton;
class UImage;

UCLASS()
class UUI_SE_SpawnWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UImage* I_Texture;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_DisplayName;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_Event;
	
	void Bind(EStandardEditorClass InClass);
	
private:
	EStandardEditorClass Class;
	
	UFUNCTION()
	void B_Event_Click();
	
	UFUNCTION()
	void B_Event_Press();
};
