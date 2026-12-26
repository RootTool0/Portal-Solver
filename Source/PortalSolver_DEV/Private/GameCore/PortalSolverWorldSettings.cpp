// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "GameCore/PortalSolverWorldSettings.h"

#include "PortalSolverUtilities.h"
#include "PS_AudioComponent.h"
#include "GameCore/PortalSolver.h"
#include "Statics/CullingStatics.h"
#include "Statics/DiscordRichPresenceStatics.h"

APortalSolverWorldSettings::APortalSolverWorldSettings()
{
	PS_AU_BackgroundMusic = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_BackgroundMusic"));
	PS_AU_AmbientSound    = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_AmbientSound"));
}

APortalSolverWorldSettings* APortalSolverWorldSettings::Get(const UWorld* World)
{
	if(World)
		if(World->GetWorldSettings())
			return Cast<APortalSolverWorldSettings>(World->GetWorldSettings());
	return nullptr;
}

APortalSolverWorldSettings* APortalSolverWorldSettings::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;

	UWorld* World = WorldContextObject->GetWorld();
	if (!World) return nullptr;

	AWorldSettings* WorldSettings = World->GetWorldSettings();
	return Cast<APortalSolverWorldSettings>(WorldSettings);
}

void APortalSolverWorldSettings::BeginPlay()
{
	Super::BeginPlay();
	
	// Level music
	{
		if(PS_AU_BackgroundMusic) PS_AU_BackgroundMusic->SetAudioType(EnumPSAudioComponentType::PSAUT_Music);
		if(PS_AU_AmbientSound && AmbientSound)
		{
			PS_AU_AmbientSound->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
			PS_AU_AmbientSound->SetAudioCoeff(AmbientSoundVolume);
			PS_AU_AmbientSound->PlaySound2D(AmbientSound, false, true, EVirtualizationMode::PlayWhenSilent);
		}
		if(bAutoRunMusic) PlayLevelMusic();
	}
	
	// Discord RPC
	{
		switch(DiscordRichPresenceOverrideState)
		{
		case EDiscordRichPresenceState::Nothing:
			break;
		case EDiscordRichPresenceState::Update:
			FDiscordRichPresenceStatics::UpdatePresence
			(
				State, Details,
				LargeImageKey, LargeImageText,
				SmallImageKey, SmallImageText
			);
			break;
		case EDiscordRichPresenceState::Clear:
			FDiscordRichPresenceStatics::ClearPresence();
			break;
		}
	}
	
	// Culling Rooms
	FCullingStatics::bEnabled = FPortalSolverUtilities::IsNeedCulling(UPortalSolver::LevelName);
	
#if WITH_EDITOR
	if(FCullingStatics::bEnabled) FCullingStatics::bEnabled = bCullingEnabled;
#endif
	
	FCullingStatics::Room1(GetWorld(), 0);
	
	/*
	if(bCullingEnabled)
	{
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACullingRoom::StaticClass(), FoundActors);
		CullingRooms.Init(nullptr, FoundActors.Num());
		
		for(int i = 0; i < FoundActors.Num(); ++i) // Позволяет получить актор и сразу отсортировать его. Из названиях актора мы достаем номера от 0 до i
		{
			ACullingRoom* CullingRoom = Cast<ACullingRoom>(FoundActors[i]);
			CullingRooms[CullingRoom->CullingRoomNumber] = CullingRoom;
		}
		
		if(CullingRoomTriggers.Num() != CullingRooms.Num() - 1) // Нулевая комната не считается
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, "[APortalSolverWorldSettings] Warning: CullingRoomTriggers.Num() != CullingRooms.Num()");
		
		for(int i = 0; i < CullingRoomTriggers.Num(); ++i)
			if(CullingRoomTriggers[i])
			{
				CullingRoomTriggers[i]->CullingRoomNumber = i;
				
				/*
				CullingRoomTriggers[i]->OnElementChanged = [WeakThis](bool bOverlapIn, uint8 CullingRoomNumber)
				{
					if(WeakThis.IsValid())
						WeakThis->OnCullingRoomTriggered(bOverlapIn, CullingRoomNumber);
				};
				#1#
			}
		
		for(int i = 0; i < CullingRooms.Num(); ++i)
		{
			CullingRooms[i]->bEnabled = i == 0;
			for(AActor* Actor : CullingRooms[i]->ActorsInZone)
			{
				if(!IsValid(Actor)) continue;
				Actor->SetActorHiddenInGame(!Actor->ActorHasTag("Room.0"));
			}
		}
	}
	*/
	
}

void APortalSolverWorldSettings::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	StopLevelMusic();
	Super::EndPlay(EndPlayReason);
}

void APortalSolverWorldSettings::PlayLevelMusic()
{
	if(bMusicRunned) return;
	OnMusicPlayFinished();
	bMusicRunned = true;
}

void APortalSolverWorldSettings::StopLevelMusic()
{
	if(GetWorld() && TH_Music.IsValid()) GetWorldTimerManager().ClearTimer(TH_Music);
	if(PS_AU_BackgroundMusic) PS_AU_BackgroundMusic->StopSound();
	bMusicRunned = false;
}

void APortalSolverWorldSettings::OnMusicPlayFinished()
{
	if(!PS_AU_BackgroundMusic)
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("PS_AU_BackgroundMusic is nullptr!"));
		return;
	}
	
	if(LevelMusics.IsEmpty())
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("No music tracks set!"));
		return;
	}
	
	if(!LevelMusics.IsValidIndex(CurrentPlayingMusicIndex) || !LevelMusics[CurrentPlayingMusicIndex])
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Invalid track index!"));
		return;
	}
	
	PS_AU_BackgroundMusic->PlaySound2D(LevelMusics[CurrentPlayingMusicIndex], false, false, EVirtualizationMode::PlayWhenSilent);
	
	if(GetWorld()) GetWorldTimerManager().SetTimer(TH_Music, this, &APortalSolverWorldSettings::OnMusicPlayFinished, LevelMusics[CurrentPlayingMusicIndex]->Duration, false);
	
	CurrentPlayingMusicIndex = (CurrentPlayingMusicIndex + 1) % LevelMusics.Num();
}

/*
// Если мы зашли в триггер (true) - то подгружаем новую комнату + ставим таймер и отгружаем предыдущую 
// Если мы вышли из триггера (false)... Ничего
void APortalSolverWorldSettings::OnCullingRoomTriggered(bool bOverlapIn, uint8 CullingRoomNumber)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString("Culling: ") + (bOverlapIn ? "Enter" : "Exit") + " " + FString::FromInt(CullingRoomNumber));
	if(bOverlapIn && CullingRoomNumber != CullingRooms.Num() - 1) ShowCullingRoom(CullingRoomNumber + 1);
	else HideCullingRoomWithTimer(CullingRoomNumber);
}
*/

/*
void APortalSolverWorldSettings::ShowCullingRoom(uint8 InIndex)
{
	if(!CullingRooms.IsValidIndex(InIndex)) return;
	ACullingRoom* CullingRoom = CullingRooms[InIndex];
	
	CullingRoom->bEnabled = true;
	FString Tag = FString::Printf(L"Room.%d", InIndex);
	for(AActor* Actor : CullingRoom->ActorsInZone)
	{
		if(!IsValid(Actor)) continue;
		if(Actor->ActorHasTag(*Tag)) Actor->SetActorHiddenInGame(!true);
	}
}

#define PORTAL_SOLVER_WORLD_SETTINGS_CULLING_ROOM_SECONDS_TO_HIDE 3.f
void APortalSolverWorldSettings::HideCullingRoomWithTimer(uint8 InIndex)
{
	if(!CullingRooms.IsValidIndex(InIndex)) return;
	
	FTimerHandle TimerHandle;
	TWeakObjectPtr<APortalSolverWorldSettings> WeakThis = this;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [WeakThis, InIndex]()
	{
		if(!WeakThis.IsValid()) return;
		if(!WeakThis->CullingRooms.IsValidIndex(InIndex)) return;
		ACullingRoom* CullingRoom = WeakThis->CullingRooms[InIndex];
		
		CullingRoom->bEnabled = false;
		FString Tag = FString::Printf(L"Room.%d", InIndex);
		for(AActor* Actor : CullingRoom->ActorsInZone)
		{
			if(!IsValid(Actor)) continue;
			if(Actor->Tags.Num() == 1 && Actor->Tags[0] == Tag ||
				Actor->Tags.Num() == 2 && GetMaxRoomIndexFromTwoTags(Actor->Tags[0], Actor->Tags[1]) == InIndex)
				Actor->SetActorHiddenInGame(!false);
		}
	},
	PORTAL_SOLVER_WORLD_SETTINGS_CULLING_ROOM_SECONDS_TO_HIDE, false
	);
}
*/

/*
void APortalSolverWorldSettings::AddActorToCullingRoom(uint8 InIndex, AActor* Actor)
{
	if(!CullingRooms.IsValidIndex(InIndex)) return;
	
	CullingRooms[InIndex]->ActorsInZone.Add(Actor);
	Actor->SetActorHiddenInGame(!CullingRooms[InIndex]->bEnabled);
}
*/
