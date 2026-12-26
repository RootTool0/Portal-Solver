// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_HUD.generated.h"

class UTextBlock;
class UMenuAnchor;
class UCanvasPanel;
class UCheckBox;
class UUMG_PS_Small_Button;
class UButton;
class UWrapBox;

UCLASS()
class UUI_SE_HUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_Build;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_SpawnMenu;
	UPROPERTY(meta = (BindWidget))
	UWrapBox* WB_SpawnMenu;
	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim))
	UWidgetAnimation* WA_SpawnMenu_OpenClose;
	
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_ContextMenu;
	UPROPERTY(meta = (BindWidget))
	UMenuAnchor* MA_ContextMenu;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TB_LevelName;
	
	virtual void NativeConstruct() override;
	
	void SetSpawnMenuOpenState(bool bState);
	void SetContextMenuOpenState(bool bState);

private:
	bool bSpawnMenuOpened = false;
	bool bContextMenuOpened = false;
	
	UFUNCTION()
	void Build_Click();
	
	UFUNCTION()
	void SpawnMenu_Click() { SetSpawnMenuOpenState(!bSpawnMenuOpened); }
	UFUNCTION()
	void ContextMenu_Click() { SetContextMenuOpenState(!bContextMenuOpened); }
	
	UFUNCTION()
	UUserWidget* ContextMenu_GetWidget();
};
