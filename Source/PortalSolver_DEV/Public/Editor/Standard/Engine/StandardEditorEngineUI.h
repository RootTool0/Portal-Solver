// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class UUI_SE_ContextMenu;
class UUI_SE_HUD;

struct FStandardEditorEngineUI
{
	
public:
	static void Initialize();
	
	static void InitializeContextMenu();
	
	static inline TObjectPtr<UUI_SE_HUD> UI_SE_HUD;
	static inline TObjectPtr<UUI_SE_ContextMenu> UI_SE_ContextMenu;
};
