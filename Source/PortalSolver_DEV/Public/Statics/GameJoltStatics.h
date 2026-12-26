// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FGameJoltScoreData
{
	FString Username;
	FString ScoreText;
	FString ExtraData;
	int32 SortValue;
};

struct FGameJoltStatics
{
	
public:
	static void Initialize();
	
	static inline FImage Avatar;
	static inline FString Nickname = "";
	static inline FString Description = "";
	static inline TArray<int32> TrophieIDs;
	static inline TArray<FGameJoltScoreData> SpeedrunScores;
	
	static inline void (*UserDataLoadedCallback)() = nullptr;
	static inline void (*SpeedrunScoresLoadedCallback)() = nullptr;
	
	static void TryLogin(const FString& LoginUsername, const FString& LoginToken, void (*Callback)(bool));
	static void Logout();
	static bool IsLogined();
	static void SetTrophie(int32 TrophieID, bool IsAdd);
	
	static void SendSpeedrunScore(int32 TimeMs);
	static void LoadSpeedrunScores();
	
	static UTexture2D* GetAvatarAsTexture();

private:
	static void LoadUserData();
	static void ResetUserData();
};
