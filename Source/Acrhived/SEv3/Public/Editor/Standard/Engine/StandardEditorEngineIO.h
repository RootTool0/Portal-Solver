// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FStandardEditorCoreHeader;
struct FStandardEditorCoreMap;

#define STANDARD_EDITOR_SAVES_PATH "./Saves/"

// WARNING:
// FileName означает название файла БЕЗ расширения ".psm"!
// - Оно также должно иметь защиту от недопустимых символов и тд.
// Name означает название карты (не файла!)
// - Оно может иметь разные символы и тд.

struct FStandardEditorEngineIO
{
	
public:
	
	/*
	static bool Import(const FString& InFileName, FStandardEditorCoreHeader& OutStandardEditorCoreHeader, FStandardEditorCoreMap& OutStandardEditorCoreMap);
	static bool Export(const FString& InFileName, const FStandardEditorCoreHeader& InStandardEditorCoreHeader, const FStandardEditorCoreMap& InStandardEditorCoreMap);
	*/
	
	// static void ImportOnlyHeader();
	
	static bool Import(bool bImportHeader = true, bool bImportMap = true);
	static bool Export();
	
	// static void ImportHeaders(TArray<FString>& OutFiles, TArray<FStandardEditorCoreHeader>& OutStandardEditorHeaders);
	
	static void GetFileNames(TArray<FString>& OutFileNames);
	static bool CheckFileNameExists(const FString& InFileName);
	static FString NameToFileName(const FString& InName);
};
