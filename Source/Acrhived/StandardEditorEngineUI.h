// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "StandardEditorEngineCore.h"

enum class EStandardEditorDataProperty : uint8;

class UUI_SE_SpawnMenu;
class UUI_SE_ContextWidgetBase;
class UUI_SE_ContextMenu;
class UUI_SE_SpawnWidget;
class UUI_SE_HUD;

class PORTALSOLVER_DEV_API FStandardEditorEngineUI
{
	
public:
	void Init(UStandardEditorEngineCore* InStandardEditorEngineCore);
	void SetCursorVisible(bool bVisible);
	
	void ShowContextMenu(FStandardEditorCoreElement& StandardEditorElement);
	void HideContextMenu();
	bool IsCursorInsideContextMenu();
	
	void CloseSpawnMenu();
	
	TSubclassOf<UUI_SE_SpawnWidget> GetSpawnWidgetAsset();
	TSubclassOf<UUI_SE_ContextWidgetBase> GetContextWidgetAsset(EStandardEditorDataProperty Type);
	
private:
	UPROPERTY()
	UStandardEditorEngineCore* StandardEditorEngineCore;
	
	UPROPERTY()
	TSubclassOf<UUI_SE_SpawnWidget> SpawnWidgetAsset;
	UPROPERTY()
	TSubclassOf<UUI_SE_ContextMenu> ContextMenuAsset;
	UPROPERTY()
	TArray<TSubclassOf<UUI_SE_ContextWidgetBase>> ContextWidgetAssets;
	
	UPROPERTY()
	UUI_SE_HUD* HUD;
	UPROPERTY()
	UUI_SE_SpawnMenu* SpawnMenu;
	UPROPERTY()
	UUI_SE_ContextMenu* ContextMenu;
};
