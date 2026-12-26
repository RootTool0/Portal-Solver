// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_HUD.generated.h"

class UTextBlock;
class UMenuAnchor;
class UCanvasPanel;
class UCheckBox;
class UButton;
class UWrapBox;
class UComboBoxString;

USTRUCT(BlueprintType)
struct FHudCard
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card")
	UTexture2D* Texture = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score Card", meta=(ToolTip = "NOT Localized"))
	FText Name;
};

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_HUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UButton* B_Build;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_SpawnMenu;
	UPROPERTY(meta = (BindWidget))
	UWrapBox* WB_SpawnMenu;
	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim))
	UWidgetAnimation* WA_SpawnMenu_OpenClose;
	UPROPERTY(meta = (BindWidget))
	UCheckBox* CB_Pin;
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* CP_SpawnMenu;
	
	UPROPERTY(EditAnywhere, meta=(BindWidget))
	UComboBoxString* CBS_ContextMenu;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_LevelName;
	
	UPROPERTY(EditAnywhere, Category = "HUD Menu")
	FVector2D CardSize = FVector2D(100, 100);
	
	UPROPERTY(EditAnywhere, Category = "HUD Menu")
	FMargin CardMargin;
	
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	void SetSpawnMenuOpenState(bool bState);
	void TryCloseSpawnMenu();
	
private:
	bool bSpawnMenuOpened = false;
	
	bool bLastMouseInside = false;
	bool bSpawnMenuWantClose = false;
	
	UFUNCTION()
	void Build_Click();
	
	UFUNCTION()
	void B_SpawnMenu_Clicked();
	
	UFUNCTION()
	void ContextMenu_SelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
};
