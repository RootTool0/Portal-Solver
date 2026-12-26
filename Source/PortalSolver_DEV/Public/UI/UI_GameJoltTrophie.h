// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_GameJoltTrophie.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class PORTALSOLVER_DEV_API UUI_GameJoltTrophie : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Trophie Element|General")
	UImage* I_Avatar;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Trophie Element|General")
	UTextBlock* TB_Title;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Trophie Element|General")
	UTextBlock* TB_Description;

	UPROPERTY(EditAnywhere, Category = "GameJolt Trophie Element|Settings")
	FLinearColor ColorWhenDeactivated = FLinearColor::Gray;

	void SetupTrophieData(UTexture* Texture, FString Title, FString Description);
	void SetTrophieEnabled(bool Enabled);
};
