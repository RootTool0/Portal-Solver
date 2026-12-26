// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WorldSettingsActor.generated.h"

class UPS_AudioComponent;
class ATriggerElement;

UENUM()
enum class EnumPSWorldSettingsDiscordRichType : uint8 {
	PSWSDRT_Nothing = 0 UMETA(DisplayName = "Nothing"),
	PSWSDRT_Update  = 1 UMETA(DisplayName = "Update Rich"),
	PSWSDRT_Clear   = 2 UMETA(DisplayName = "Clear Rich")
};

UCLASS()
class PORTALSOLVER_DEV_API AWorldSettingsActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AWorldSettingsActor();
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings")
	bool bSolverGunEnabled = true;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings")
	bool bFlashlightEnabled = false;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings", meta = (ToolTip = "ПРЕДУПРЕЖДЕНИЕ: Отключение загрузчика уровня на карте может привести к некоторым багам при переходе на другой уровень"))
	bool bLevelLoaderEnabled = true;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings")
	bool bCullingEnabled = true;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Background Music")
	TArray<USoundWave*> LevelMusics;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Background Music", meta = (ToolTip = "ПРЕДУПРЕЖДЕНИЕ: При включенном загрузчике нежелательно делать автозапуск музыки. Используйте RunLevelMusic в Level Blueprint"))
	bool AutoRunMusic = false;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Background Music")
	ATriggerElement* MusicTrigger;
	
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings")
	EnumPSWorldSettingsDiscordRichType DiscordRichNewState;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString State;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString Details;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString LargeImageKey;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString LargeImageText;
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString SmallImageKey;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|Discord Rich Presence", meta = (EditCondition = "DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update"))
	FString SmallImageText;

	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Level Settings|General")
	UPS_AudioComponent* PS_AU_BackgroundMusic;
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	void OnMusicPlayFinished();

	UFUNCTION()
	void RunLevelMusicTrigger(bool InState) { if(InState && !bMusicRunned) { OnMusicPlayFinished(); bMusicRunned = true; } };

private:
	FTimerHandle TH_Music;
	bool bMusicRunned = false;
	uint8_t CurrentPlayingMusicIndex = 0;
};
