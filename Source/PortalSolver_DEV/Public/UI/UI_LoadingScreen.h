// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "UI_LoadingScreen.generated.h"

class UTextBlock;
class UImage;

enum class ELevelName : uint8;

UCLASS()
class PORTALSOLVER_DEV_API UUI_LoadingScreen : public UUI_Base
{
	GENERATED_BODY()
	
public:
	// IMAGES //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* I_Background;
	
	// TEXT BLOCKS //
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Chapter;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Description;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Hint;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelName;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_Loading;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TB_LevelNumber;
	
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	FString LoadingTextLocalized = "";
	int LocalTime = 0.f;
	uint8 PrevDotsNum = 0;
};
