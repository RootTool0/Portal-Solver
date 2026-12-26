// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FDiscordRichPresenceData
{
	FString State;
	FString Details;
	FString LargeImageKey;
	FString LargeImageText;
	FString SmallImageKey;
	FString SmallImageText;
};

struct FDiscordRichPresenceStatics
{
	
public:
	static void Initialize();
	static void Deinitialize();
	
	static void UpdatePresence
	(
		const FString& State, const FString& Details,
		const FString& LargeImageKey, const FString& LargeImageText,
		const FString& SmallImageKey, const FString& SmallImageText
	);
	static void ClearPresence();

private:
	static inline void* DiscordRpcLibraryHandle = nullptr;
};
