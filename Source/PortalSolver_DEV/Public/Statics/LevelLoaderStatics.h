// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

enum class ELevelName : uint8;

struct FLevelLoaderStatics
{
	
public:
	#define LEVEL_LOADER_STATICS_FADE_SPEED 1.2f
	#define LEVEL_LOADER_STATICS_LOAD_SECONDS 2 // TODO: В 1.2.0 уменьшить на 1 секунду
	
	static void Initialize() { WasMainMenuIndex = 0; }
	
	static void LoadLevel(ELevelName LevelName);
	static void LoadLevelShort(ELevelName LevelName);
	static void LoadLevelImmediately(ELevelName LevelName);
	
	static void StartLevelEarly(FTransform& OutSpawnTransform);
	static void StartLevelFinished();
	static void EndLevel();
	static void RestartLevel();
	
	static FString LevelNameToString(ELevelName LevelName);

private:
	static inline uint8 WasMainMenuIndex = 0;
	#define LEVEL_LOADER_STATICS_MAIN_MENU_INDEX_COUNT 3
	
	static ELevelName GetNextLevelName(ELevelName LevelName);
	static uint8 GetNextMainMenuIndex();
};
