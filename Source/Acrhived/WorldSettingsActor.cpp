// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "WorldSettingsActor.h"

#include "Subsystems/DiscordRichSubsystem.h"
#include "PS_AudioComponent.h"
#include "Elements/TriggerElement.h"

AWorldSettingsActor::AWorldSettingsActor()
{
 	PrimaryActorTick.bCanEverTick = false;

	PS_AU_BackgroundMusic = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_BackgroundMusic"));
}

void AWorldSettingsActor::BeginPlay()
{
	Super::BeginPlay();
	
	if(PS_AU_BackgroundMusic) PS_AU_BackgroundMusic->SetAudioType(EnumPSAudioComponentType::PSAUT_Music);
	if(MusicTrigger) MusicTrigger->ElementChanged.AddDynamic(this, &AWorldSettingsActor::RunLevelMusicTrigger);
	if(AutoRunMusic) OnMusicPlayFinished();
	
	if (DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Nothing) return;
	
	if (UDiscordRichSubsystem* DiscordRichSubsystem = UDiscordRichSubsystem::Get())
	{
		if (DiscordRichNewState == EnumPSWorldSettingsDiscordRichType::PSWSDRT_Update)
		{
			FDiscordRichPresenceData DiscordRichPresenceData;
			DiscordRichPresenceData.State = State;
			DiscordRichPresenceData.Details = Details;
			DiscordRichPresenceData.LargeImageKey = LargeImageKey;
			DiscordRichPresenceData.LargeImageText = LargeImageText;
			DiscordRichPresenceData.SmallImageKey = SmallImageKey;
			DiscordRichPresenceData.SmallImageText = SmallImageText;
			DiscordRichSubsystem->UpdatePresence(DiscordRichPresenceData);
		} else DiscordRichSubsystem->ClearPresence();
	} else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Cant get DiscordRPC");
}

void AWorldSettingsActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if(GetWorld() && TH_Music.IsValid()) GetWorldTimerManager().ClearTimer(TH_Music);
	Super::EndPlay(EndPlayReason);
}

void AWorldSettingsActor::OnMusicPlayFinished()
{
	if(!PS_AU_BackgroundMusic || LevelMusics.Num() == 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("No music tracks set!"));
		return;
	}

	if(!LevelMusics.IsValidIndex(CurrentPlayingMusicIndex) || !LevelMusics[CurrentPlayingMusicIndex])
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Invalid track index!"));
		return;
	}
	
	PS_AU_BackgroundMusic->PlaySound2D(LevelMusics[CurrentPlayingMusicIndex], false, false, EVirtualizationMode::PlayWhenSilent);
	
	if(GetWorld()) GetWorld()->GetTimerManager().SetTimer(TH_Music, this, &AWorldSettingsActor::OnMusicPlayFinished, LevelMusics[CurrentPlayingMusicIndex]->Duration, false);
	
	CurrentPlayingMusicIndex = (CurrentPlayingMusicIndex + 1) % LevelMusics.Num();
}
