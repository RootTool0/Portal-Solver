// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Subsystems/LevelTransitionSubsystem.h"

#include "ElevatorRoom.h"
#include "EngineUtils.h"
#include "UI/UI_Fade.h"
#include "Components/LineBatchComponent.h"
#include "Kismet/GameplayStatics.h"

//#if WITH_EDITOR
#include "WorldSettingsActor.h"
#include "Subsystems/UserInterfaceSubsystem.h"
//#endif

ULevelStreamSubsystem* ULevelStreamSubsystem::Get(const UObject* WorldContextObject)
{
	if(WorldContextObject)
		if(UWorld* World = WorldContextObject->GetWorld())
			return World->GetSubsystem<ULevelStreamSubsystem>();
	return nullptr;
}

void ULevelStreamSubsystem::InitFPS()
{
	//FPS = New_Source_FPS;
	//UserInterfaceSubsystem = FPS->UserInterfaceSubsystem;
	
	FString LevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
	//if(LevelName == "RootToolLogic" || LevelName == "SomeLaserShit") return;
	if(LevelName != "DefaultAndSafeWorldTrustMe")
	{
#if WITH_EDITOR
		for (TActorIterator<AWorldSettingsActor> It(GetWorld()); It; ++It)
		{
			//if(!It->bLevelLoaderEnabled) { FPS->UpdateStatesByWorld(*It); return; }
			break;
		}
#endif
		//FPS->PS_GI->LevelNameToLoad = LevelName;
		UGameplayStatics::OpenLevel(this, "DefaultAndSafeWorldTrustMe");
		return;
	}
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FPS->PS_GI->LevelNameToLoad);
	//AsyncStartLevel(FPS->PS_GI->LevelNameToLoad);
}

#define LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED 0.8f
void ULevelStreamSubsystem::AsyncStartLevel(FString LevelName)
{
	if(LevelName == "DefaultAndSafeWorldTrustMe") return;

	//UserInterfaceSubsystem->InitLoadingScreen(LevelName);
	
	UserInterfaceSubsystem->UI_Fade->FadeTo(false, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this]()
		{
			// FadeToShowUI //
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "1 - FadeToShowUI");
		
			//FPS->PS_GI->StartRotator = FPS->CameraComponent->GetRelativeRotation();
		
			LoadLevel();
		});
	
	/*
	FPS->EnableMovement(false);
	FPS->SetCursorVisible(false);*/
	CurrentLevel = LevelName;
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "0 - AsyncStartLevel");
}

void ULevelStreamSubsystem::AsyncLoadLevel(FString LevelName)
{
	if(LevelName == "DefaultAndSafeWorldTrustMe" || LevelName == CurrentLevel) return;
	if(LevelName == AlphaLevelNames[5])
	{
		UGameplayStatics::OpenLevel(this, "Main_Menu", true, L"End");
		return;
	}
	//FPS->BP_UI_LoadingScreen->SetVisibility(ESlateVisibility::Hidden);
	
	UserInterfaceSubsystem->UI_Fade->FadeTo(true, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this, LevelName]()
	{
		// PreFadeToShowUI //
		//UserInterfaceSubsystem->InitLoadingScreen(LevelName);
	
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "0.5 - PreFadeToShowUI");
	
		UserInterfaceSubsystem->UI_Fade->FadeTo(false, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this]()
		{
			// FadeToShowUI //
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "1 - FadeToShowUI");

			//FPS->BP_UI_InGame->OnFadeDone.Clear();
			//FPS->PS_GI->StartRotator = FPS->CameraComponent->GetRelativeRotation();
				
			LoadLevel();
		});
	});
	
	/*
	FPS->EnableMovement(false);
	FPS->SetCursorVisible(false);*/
	CurrentLevel = LevelName;
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "0 - AsyncLoadLevel");
}

#define LEVEL_STREAM_SUBSYSTEM_MIN_LOAD_TIMER 2.f
void ULevelStreamSubsystem::ShowLoadedLevel()
{
	if(!(bTimerReady && bLevelReady)) return;

	CurrentStreamingLevel->SetShouldBeVisible(true);
	GetWorld()->PersistentLineBatcher->Flush();
	FlushPersistentDebugLines(CurrentStreamingLevel->GetWorld());
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "3 - Show Loaded Level");
	
	UserInterfaceSubsystem->UI_Fade->FadeTo(true, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this]()
	{
		// FadeToHideUI //
		UserInterfaceSubsystem->RemoveLoadingScreen();
		UserInterfaceSubsystem->UI_Fade->FadeTo(false, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this](){});

		MoveFPSToElevator();
		
		/*
		FPS->EnableMovement(true);
		FPS->SetCursorVisible(true);
		FPS->GetSolverGunLogic()->SolverGun_StartUp();
		*/
	
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "4 - FadeToHideUI");

		// FINISH LOADING //
	});
}

#define LEVEL_STREAM_SUBSYSTEM_MIN_LOAD_TIMER 2.f
void ULevelStreamSubsystem::LoadLevel()
{
	UWorld* World = GetWorld();
	if (!World || CurrentLevel.IsEmpty()) return;

	bTimerReady = false;
	bLevelReady = false;
	
	// Подгружаем новый уровень
	bool success;
	CurrentStreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
		World,
		CurrentLevel,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		success
		);
	CurrentStreamingLevel->SetShouldBeLoaded(true);
	CurrentStreamingLevel->SetShouldBeVisible(false);
	
	CurrentStreamingLevel->OnLevelLoaded.AddUniqueDynamic(this, &ULevelStreamSubsystem::OnLevelLoaded);
	UnloadPreviousLevel();
	
	FTimerHandle TH_MinTimeToLoad;
	World->GetTimerManager().SetTimer(TH_MinTimeToLoad, FTimerDelegate::CreateLambda([this]()
	{
		bTimerReady = true;
		ShowLoadedLevel();
	}), LEVEL_STREAM_SUBSYSTEM_MIN_LOAD_TIMER, false);

	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "2 - Started loading level");
}

void ULevelStreamSubsystem::MoveFPSToElevator()
{
	//FPS->CameraComponent->SetRelativeRotation(FPS->PS_GI->StartRotator);
	for(AActor* Actor : CurrentStreamingLevel->GetLoadedLevel()->Actors)
		if(AElevatorRoom* ElevatorRoom = Cast<AElevatorRoom>(Actor))
		{
			if(ElevatorRoom->ElevatorIsStartOfLevel)
			{
				/*FPS->SetActorLocation(ElevatorRoom->GetElevatorStartPosition());
				FPS->SetActorRotation(ElevatorRoom->GetActorRotation());
				FPS->CameraComponent->SetWorldRotation(ElevatorRoom->GetActorRotation());*/
				ElevatorRoom->RunElevator();
				//FPS->SetActorRotation(ElevatorRoom->ElevatorCabinMesh->GetComponentRotation() + FRotator(0, 180, 0));
				break;
			}
		}
	
	if (ULevel* LoadedLevel = CurrentStreamingLevel->GetLoadedLevel())
		for (TActorIterator<AWorldSettingsActor> It(LoadedLevel->GetWorld()); It; ++It)
		{
			//FPS->UpdateStatesByWorld(*It);
			break;
		}
}

void ULevelStreamSubsystem::UnloadPreviousLevel()
{
	UWorld* World = GetWorld();
	if (!World || !CurrentStreamingLevel) return;

	const FString CurrentLevelPackageName = CurrentStreamingLevel->GetWorldAssetPackageName();
	
	for (ULevelStreaming* Level : World->GetStreamingLevels())
	{
		if (Level && Level->GetWorldAssetPackageName() != CurrentLevelPackageName)
		{
			// Проверяем, что уровень не уже выгружается
			if (!Level->GetIsRequestingUnloadAndRemoval())
			{
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, FString::Printf(TEXT("Unloading level: %s"), *Level->GetWorldAssetPackageName()));
				Level->SetIsRequestingUnloadAndRemoval(true);
			}
		}
	}
	
	// Форсируем обновление стриминга
	World->FlushLevelStreaming(EFlushLevelStreamingType::Full);
}


#define LEVEL_STREAM_SUBSYSTEM_FADE_RELOAD_SPEED .6f
void ULevelStreamSubsystem::AsyncRestartLevel()
{
	if (!GetWorld()) return;
	if (!CurrentStreamingLevel) return;
	
	//FPS->BP_UI_InGame->OnFadeDone.Clear();
	//FPS->BP_UI_InGame->OnFadeDone.AddDynamic(this, &ULevelStreamSubsystem::FadeToRestartLevel);
	//FPS->BP_UI_InGame->SetFadeState(true, LEVEL_STREAM_SUBSYSTEM_FADE_RELOAD_SPEED);
	//FPS->BP_UI_InGame->FadeTo(true, LEVEL_STREAM_SUBSYSTEM_FADE_RELOAD_SPEED, [this]()
	//{
	// FadeToRestartLevel //
	
	//FPS->FirstPersonCameraComponent->SetRelativeRotation(FPS->PS_GI->StartRotator);
	//FPS->PS_GI->StartRotator = FRotator::ZeroRotator;
	//FPS->CameraComponent->SetRelativeRotation(FRotator::ZeroRotator);

	//FPS->BP_UI_InGame->OnFadeDone.Clear();
	//FPS->BP_UI_InGame->SetFadeState(false, LEVEL_STREAM_SUBSYSTEM_FADE_RELOAD_SPEED);
	
	UWorld* World = GetWorld();

	bool success;
	CurrentStreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
		World,
		CurrentLevel,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		success
	);
	CurrentStreamingLevel->SetShouldBeLoaded(true);
	CurrentStreamingLevel->SetShouldBeVisible(true);
	GetWorld()->PersistentLineBatcher->Flush();

	UnloadPreviousLevel();

	MoveFPSToElevator();
	
	UserInterfaceSubsystem->UI_Fade->FadeTo(false, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this](){});
	//FPS->EnableMovement(true);
	//FPS->SetCursorVisible(true);
	//FPS->CameraComponent->SetRelativeLocation(FVector(0, 0, 48));

	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, "FadeToRestartLevel");
	//});
}

void ULevelStreamSubsystem::AsyncUnloadLevel()
{
	if (CurrentStreamingLevel) CurrentStreamingLevel->SetIsRequestingUnloadAndRemoval(true);
	GetWorld()->FlushLevelStreaming(EFlushLevelStreamingType::Full);
	CurrentLevel = "";
}

/*
void ULevelStreamSubsystem::FadeToRestartLevel(bool State)
{
	if(!State) return;
	//FPS->FirstPersonCameraComponent->SetRelativeRotation(FPS->PS_GI->StartRotator);
	FPS->PS_GI->StartRotator = FRotator::ZeroRotator;
	FPS->FirstPersonCameraComponent->SetRelativeRotation(FRotator::ZeroRotator);
	
	//FPS->BP_UI_InGame->OnFadeDone.Clear();
	//FPS->BP_UI_InGame->SetFadeState(false, LEVEL_STREAM_SUBSYSTEM_FADE_RELOAD_SPEED);
	FPS->BP_UI_InGame->FadeTo(false, LEVEL_STREAM_SUBSYSTEM_FADE_LOAD_SPEED, [this](){});
	
	UWorld* World = GetWorld();
	
	bool success;
	CurrentStreamingLevel = ULevelStreamingDynamic::LoadLevelInstance(
		World,
		CurrentLevel,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		success
	);
	CurrentStreamingLevel->SetShouldBeLoaded(true);
	CurrentStreamingLevel->SetShouldBeVisible(true);
	GetWorld()->PersistentLineBatcher->Flush();

	UnloadPreviousLevel();
	
	FVector SpawnPosition = FVector(0, 0, 100);
	for(AActor* Actor : CurrentStreamingLevel->GetLoadedLevel()->Actors)
		if(AElevatorRoom* ElevatorRoom = Cast<AElevatorRoom>(Actor))
		{
			if(ElevatorRoom->ElevatorIsStartOfLevel)
			{
				ElevatorRoom->RunElevator();
				SpawnPosition = ElevatorRoom->ElevatorCabinMesh->GetComponentLocation();
				break;
			}
		}
	FPS->SetActorLocation(SpawnPosition);
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Cyan, "FadeToRestartLevel");
}
*/

/*void ULevelStreamSubsystem::MoveActorToPersistentLevel(AActor* ActorToMove)
{
	if (!ActorToMove) return;

	if (UWorld* World = ActorToMove->GetWorld())
	{
		if (ULevel* PersistentLevel = World->PersistentLevel)
		{
			FVector OldLocation = ActorToMove->GetActorLocation();
			FRotator OldRotation = ActorToMove->GetActorRotation();

			ActorToMove->Rename(nullptr, PersistentLevel);
			ActorToMove->SetActorLocationAndRotation(OldLocation, OldRotation);

			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "MoveActorToPersistentLevel");
		}
	}
}*/
