// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#if WITH_EDITOR
#include "Statics/CullingStatics.h"
#endif

#include "CoreMinimal.h"
#include "GameFramework/WorldSettings.h"
#include "PortalSolverWorldSettings.generated.h"

class UPS_AudioComponent;
class ATriggerElement;
class ACullingRoom;

UENUM()
enum class EDiscordRichPresenceState : uint8
{
	Nothing UMETA(DisplayName = "Nothing"),
	Update  UMETA(DisplayName = "Update"),
	Clear   UMETA(DisplayName = "Clear")
};

UCLASS()
class PORTALSOLVER_DEV_API APortalSolverWorldSettings : public AWorldSettings
{
	GENERATED_BODY()
	
public:	
	APortalSolverWorldSettings();
	
	static APortalSolverWorldSettings* Get(const UWorld* World);
	
	UFUNCTION(BlueprintPure, meta = (WorldContext = "WorldContextObject"))
	static APortalSolverWorldSettings* Get(const UObject* WorldContextObject);
	
	UPROPERTY()
	UPS_AudioComponent* PS_AU_BackgroundMusic;
	
	UPROPERTY()
	UPS_AudioComponent* PS_AU_AmbientSound;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings")
	bool bSolverGunEnabled = true;
	
#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings")
	bool bCullingEnabled = true;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings")
	bool bIgnoreStartElevator = false;
#endif
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Background Audio|Ambient")
	USoundWave* AmbientSound;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Background Audio|Ambient", meta = (EditCondition = "AmbientSound"))
	float AmbientSoundVolume = 1.f;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Background Audio|Music")
	TArray<USoundWave*> LevelMusics;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Background Audio|Music")
	bool bAutoRunMusic = false;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence")
	EDiscordRichPresenceState DiscordRichPresenceOverrideState;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString State;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString Details;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString LargeImageKey;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString LargeImageText;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString SmallImageKey;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichPresenceOverrideState == EDiscordRichPresenceState::Update"))
	FString SmallImageText;
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	void PlayLevelMusic();
	void StopLevelMusic();
	
#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Culling")
	uint8 Index1 = 0;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver World Settings|Culling")
	uint8 Index2 = 0;
#endif
	
#if WITH_EDITOR
	UFUNCTION(CallInEditor, Category = "Portal Solver World Settings")
	void ShowAll() { FCullingStatics::All(GetWorld(), true); }
	
	UFUNCTION(CallInEditor, Category = "Portal Solver World Settings")
	void HideAll() { FCullingStatics::All(GetWorld(), false); }
	
	UFUNCTION(CallInEditor, Category = "Portal Solver World Settings")
	void Room1() { FCullingStatics::Room1Immediately(GetWorld(), Index1); }
	
	UFUNCTION(CallInEditor, Category = "Portal Solver World Settings")
	void Room2() { FCullingStatics::Room2Immediately(GetWorld(), Index1, Index2); }
	
	UFUNCTION(CallInEditor, Category = "Portal Solver World Settings")
	void ShowUntagged() { FCullingStatics::ShowUntagged(GetWorld()); }
#endif

private:
	bool bMusicRunned = false;
	uint8 CurrentPlayingMusicIndex = 0;
	FTimerHandle TH_Music;
	
	void OnMusicPlayFinished();
};
