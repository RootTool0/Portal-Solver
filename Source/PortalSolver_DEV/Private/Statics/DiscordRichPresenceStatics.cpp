// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/DiscordRichPresenceStatics.h"

#include "ThirdParty/DiscordRpc/discord_rpc.h"

#define DISCORD_RICH_PRESENCE_STATICS_GAME_ID "1368240040223703150"

static void ErroredHandler(int errorCode, const char* message)
{
	FString Msg = FString::Printf(L"[FDiscordRichPresenceStatics] Error (%d): %hs", errorCode, message);
	UE_LOG(LogTemp, Error, TEXT("%s"), *Msg);
	if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, Msg);
}

void FDiscordRichPresenceStatics::Initialize()
{
	if(DiscordRpcLibraryHandle) return;
	
	DiscordRpcLibraryHandle = FPlatformProcess::GetDllHandle(*FString(FPaths::ProjectDir() / "Binaries" / "Win64" / "discord-rpc.dll"));
	if(!DiscordRpcLibraryHandle)
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "[FDiscordRichPresenceStatics] Failed to Initialize!");
		return;
	}
	
	DiscordEventHandlers DiscordEventHandler;
	FMemory::Memzero(&DiscordEventHandler, sizeof(DiscordEventHandler));
	DiscordEventHandler.errored = ErroredHandler;
	
	Discord_Initialize(DISCORD_RICH_PRESENCE_STATICS_GAME_ID, &DiscordEventHandler, 1, nullptr); // Here
}

void FDiscordRichPresenceStatics::Deinitialize()
{
	if(!DiscordRpcLibraryHandle) return;
	
#if WITH_EDITOR
	ClearPresence();
#else
	Discord_Shutdown();
	FPlatformProcess::FreeDllHandle(DiscordRpcLibraryHandle);
	DiscordRpcLibraryHandle = nullptr;
#endif
}

void FDiscordRichPresenceStatics::UpdatePresence
(
	const FString& State, const FString& Details,
	const FString& LargeImageKey, const FString& LargeImageText,
	const FString& SmallImageKey, const FString& SmallImageText
)
{
	if(!DiscordRpcLibraryHandle) return;
	
	DiscordRichPresence DiscordRichPresence
	(
		StringCast<ANSICHAR>(*State).Get(),
		StringCast<ANSICHAR>(*Details).Get(),
		0, 0,
		StringCast<ANSICHAR>(*LargeImageKey).Get(),
		StringCast<ANSICHAR>(*LargeImageText).Get(),
		StringCast<ANSICHAR>(*SmallImageKey).Get(),
		StringCast<ANSICHAR>(*SmallImageText).Get(),
		nullptr, 0, 0,
		nullptr, nullptr, nullptr, 0
	);
	
	Discord_UpdatePresence(&DiscordRichPresence);
}

void FDiscordRichPresenceStatics::ClearPresence()
{
	if(!DiscordRpcLibraryHandle) return;
	
	Discord_ClearPresence();
}
