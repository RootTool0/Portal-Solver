// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FStandardEditorCoreElement;
class UUI_SE_ContextMenu;
class UUI_SE_HUD;
enum class EStandardEditorDataProperty : uint8;

struct FStandardEditorEngineUI
{
	
public:
	static void Initialize();
	
	static void ShowContextMenu(FStandardEditorCoreElement* InStandardEditorElement);
	static void HideContextMenu();
	
	static const TSubclassOf<UUserWidget>& GetWidgetClass(EStandardEditorDataProperty Type);
	
	static inline TObjectPtr<UUI_SE_HUD> UI_SE_HUD;
	static inline TObjectPtr<UUI_SE_ContextMenu> UI_SE_ContextMenu;
};
