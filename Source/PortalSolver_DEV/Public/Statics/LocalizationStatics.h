// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class UTextBlock;

struct FLocalizationStatics
{
	
public:
	static void Initialize();
	static void Deinitialize();
	
	static void LoadLocalization();
	
	static FText GetLocalizedText(const FText& InKey) { return GetLocalizedText(InKey.ToString()); }
	static FText GetLocalizedText(const FString& InKey) { return FText::FromString(GetLocalizedString(InKey)); }
	
	static FString GetLocalizedString(const FText& InKey) { return GetLocalizedString(InKey.ToString()); }
	static FString GetLocalizedString(const FString& InKey);
	
	static void ReplaceLocalizedString(const FString& InKey, FString& OutString) { OutString = GetLocalizedString(InKey); }
	static void ReplaceTextInTextBlock(UTextBlock* InTextBlock);
	
private:
	static inline TMap<FString, FString> StringTable;
};
