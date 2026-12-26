// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "UserInterfaceData.def"

class UWidget;
class UWidgetTree;

enum class EUserMenu : uint8
{
	#define X(Type, Folder, Name) Type,
	MENUS
	#undef X
	
	Count
};

enum class EUserWidget : uint8
{
	#define X(Type, Folder, Name) Type,
	WIDGETS
	#undef X
	
	Count
};

class UUI_LoadingScreen;
class UUI_InGame;
class UUI_Base;
class UUI_Fade;

struct FUserInterfaceStatics
{
	
public:
	static void Initialize();
	static void InitializeToWorld();
	
	static const TSubclassOf<UUI_Base>& GetMenuClass(EUserMenu UserMenu);
	static const TSubclassOf<UUserWidget>& GetWidgetClass(EUserWidget UserWidget);
	
	static UUI_Base* SetRootMenu(EUserMenu UserMenu, int32 ZOrder = 0) { ClearAllMenusImmediately(); return PushMenu(UserMenu, true, ZOrder); }
	static UUI_Base* GetRootMenu()                                     { return GetMenuFromBottom(0); }
	template<typename T> static T* SetRootMenu(EUserMenu UserMenu) { return Cast<T>(SetRootMenu(UserMenu)); }
	template<typename T> static T* GetRootMenu()                   { return Cast<T>(GetRootMenu()); }
	static bool IsRootMenu() { return MenuStack.Num() == 1; }
	
	static UUI_Base* PushMenu(EUserMenu Menu, bool bHideCurrent = true, int32 ZOrder = 0);
	template<typename T> static T* PushMenu(EUserMenu Menu, bool bHideCurrent = true) { return Cast<T>(PushMenu(Menu, bHideCurrent)); }
	static void PopMenu(uint8 Steps = 1);
	static void ClearAllMenusImmediately();
	
	static UUI_Base* GetMenuFromBottom(uint8 Index) { return MenuStack.IsValidIndex(Index) ? MenuStack[Index].Value.Get() : nullptr; }
	static UUI_Base* GetMenuFromTop   (uint8 Index) { return GetMenuFromBottom((MenuStack.Num() - 1) - Index); }
	template<typename T> static T* GetMenuFromBottom(uint8 Index) { return Cast<T>(GetMenuFromBottom(Index)); }
	template<typename T> static T* GetMenuFromTop   (uint8 Index) { return Cast<T>(GetMenuFromTop   (Index)); }
	
	static void TrimFromBottom(uint8 Size);
	// static void TrimFromTop(uint8 Size);
	
	static bool IsValidIndexFromBottom(uint8 Index) { return MenuStack.IsValidIndex(Index); };
	static bool IsValidIndexFromTop   (uint8 Index) { return IsValidIndexFromBottom((MenuStack.Num() - 1) - Index); };
	
	static inline TObjectPtr<UUI_InGame> UI_InGame;
	static inline TObjectPtr<UUI_Fade> UI_Fade;
	
	static inline bool bAllowPauseMenu = true;
	static inline bool bPauseMenuOpened = false;
	
	static void OnPauseKeyPressed();
	static void ShowPauseMenu();
	static void HidePauseMenu();
	
	static void UpdateWidgetColorTheme(UWidget* Widget);
	static void UpdateWidgetTreeColorTheme(const TObjectPtr<UWidgetTree>& WidgetTree);
	static void UpdateMenusColorTheme();

private:
	static void RemoveMenuUnsafe(TWeakObjectPtr<UUI_Base>& Menu);
	
	// Коренное меню тоже считается (0-й индекс)
	static inline TArray<TPair<EUserMenu, TWeakObjectPtr<UUI_Base>>> MenuStack; 
};
