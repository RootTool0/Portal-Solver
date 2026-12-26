// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/LevelLoaderStatics.h"

#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "UI/UI_Fade.h"
#include "PortalSolverEnums.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/PortalSolver.h"
#include "Elements/EntryElevatorElement.h"
#include "GameCore/PortalSolverGameMode.h"
#include "Statics/SpeedrunTimerStatics.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/UserInterfaceStatics.h"

void FLevelLoaderStatics::LoadLevel(ELevelName LevelName)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "1");
	UPortalSolver::LevelName = LevelName;
	FUserInterfaceStatics::UI_Fade->FadeToBlack(LEVEL_LOADER_STATICS_FADE_SPEED, [LevelName]()
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "2");
		FUserInterfaceStatics::SetRootMenu(EUserMenu::PS_LoadingScreen, 2);
		FUserInterfaceStatics::UI_Fade->FadeToWhite(LEVEL_LOADER_STATICS_FADE_SPEED, [LevelName]()
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "3");
			FTimerHandle TimerHandle;
			GPortalSolver->GetWorld()->GetTimerManager().SetTimer(TimerHandle, [LevelName]()
			{
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "4");
				FUserInterfaceStatics::UI_Fade->FadeToBlack(LEVEL_LOADER_STATICS_FADE_SPEED, [LevelName]()
				{
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "5");
					APortalSolverGameMode::OnDeinitializeWorld(UPortalSolver::LevelName, LevelName);
					if(GEngine) GEngine->ForceGarbageCollection(true);
					UPortalSolver::LevelName = LevelName;
					UGameplayStatics::OpenLevel(GPortalSolver, *FLevelLoaderStatics::LevelNameToString(UPortalSolver::LevelName));
				});
			}, LEVEL_LOADER_STATICS_LOAD_SECONDS, false);
		});
	});
}

void FLevelLoaderStatics::LoadLevelShort(ELevelName LevelName)
{
	// UPortalSolverStorage::PlayerController->SetPause(false);
	FUserInterfaceStatics::UI_Fade->FadeToBlack(LEVEL_LOADER_STATICS_FADE_SPEED, [LevelName]()
	{
		APortalSolverGameMode::OnDeinitializeWorld(UPortalSolver::LevelName, LevelName);
		if(GEngine) GEngine->ForceGarbageCollection(true);
		UPortalSolver::LevelName = LevelName;
		UGameplayStatics::OpenLevel(GPortalSolver, *FLevelLoaderStatics::LevelNameToString(UPortalSolver::LevelName));
	});
}

void FLevelLoaderStatics::LoadLevelImmediately(ELevelName LevelName)
{
	APortalSolverGameMode::OnDeinitializeWorld(UPortalSolver::LevelName, LevelName);
	UPortalSolver::LevelName = LevelName;
	UGameplayStatics::OpenLevel(GPortalSolver, *FLevelLoaderStatics::LevelNameToString(UPortalSolver::LevelName));
}

#if WITH_EDITOR
#include "GameCore/PortalSolverWorldSettings.h"
#endif

void FLevelLoaderStatics::StartLevelEarly(FTransform& OutSpawnTransform)
{
#if WITH_EDITOR
	if(APortalSolverWorldSettings* PortalSolverWorldSettings = APortalSolverWorldSettings::Get(GPortalSolver->GetWorld()))
		if(PortalSolverWorldSettings->bIgnoreStartElevator) return;
#endif
	
	if(TActorIterator<AEntryElevatorElement> It(GPortalSolver->GetWorld()); It)
		OutSpawnTransform = It->GetStartTransform();
}

void FLevelLoaderStatics::StartLevelFinished()
{
#if WITH_EDITOR
	if(APortalSolverWorldSettings* PortalSolverWorldSettings = APortalSolverWorldSettings::Get(GPortalSolver->GetWorld()))
		if(PortalSolverWorldSettings->bIgnoreStartElevator) return;
#endif
	
	if(EnumHasAllFlags(UPortalSolver::LevelType, ELevelType::Game | ELevelType::Speedrun))
		FSpeedrunTimerStatics::Start();
	
	if(TActorIterator<AEntryElevatorElement> It(GPortalSolver->GetWorld()); It)
		It->Run();
}

void FLevelLoaderStatics::EndLevel()
{
	ELevelName NextLevel = GetNextLevelName(UPortalSolver::LevelName);;
	
	if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Game))
	{
		if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::StandardEditor))
		{
			FStandardEditorEngineCore::TravelBack();
			return;
		}
		
		if(EnumHasAnyFlags(UPortalSolver::LevelType, ELevelType::Speedrun))
		{
			FSpeedrunTimerStatics::Stop();
			if(NextLevel == ELevelName::MainMenu)
			{
				UPortalSolver::LevelType = ELevelType::MainMenu | ELevelType::Speedrun;
				LoadLevelShort(ELevelName::MainMenu);
			}
			else
			{
				UPortalSolver::LevelType = ELevelType::Game | ELevelType::Speedrun;
				LoadLevel(NextLevel);
			}
			return;
		}
		
		if(NextLevel == ELevelName::MainMenu)
		{
			UPortalSolver::LevelType = ELevelType::MainMenu | ELevelType::End;
			LoadLevelShort(ELevelName::MainMenu);
			return;
		}
		
		FPortalSolverSettings::UpdateAvailableChapters(NextLevel);
		LoadLevel(NextLevel);
		return;
	}
}

void FLevelLoaderStatics::RestartLevel()
{
	LoadLevelShort(UPortalSolver::LevelName);
}

FString FLevelLoaderStatics::LevelNameToString(ELevelName LevelName)
{
	switch(LevelName)
	{
	case ELevelName::MainMenu: return "Main_Menu_" + FString::FromInt(GetNextMainMenuIndex());
//	case ELevelName::Tutorial: return "sp_tutorial";
		
	case ELevelName::Beta1: return "sp_beta1";
	case ELevelName::Beta2: return "sp_beta2";
	case ELevelName::Beta3: return "sp_beta3";
	case ELevelName::Beta4: return "sp_beta4";
//  case ELevelName::Beta5: return "sp_beta5";
//  case ELevelName::Beta6: return "sp_beta6";
	
	case ELevelName::PseWorld:       return "PseWorld";
	case ELevelName::NagatoWorld:    return "NagatoWorld";
	case ELevelName::StandardEditor: return "StandardEditor";
		
	default: return "RootToolLogic"; // failback
	}
}

ELevelName FLevelLoaderStatics::GetNextLevelName(ELevelName LevelName)
{
	switch(LevelName)
	{
//	case ELevelName::Tutorial: return ELevelName::MainMenu;
		
	case ELevelName::Beta1: return ELevelName::Beta2;
	case ELevelName::Beta2: return ELevelName::Beta3;
	case ELevelName::Beta3: return ELevelName::Beta4;
	case ELevelName::Beta4: return ELevelName::MainMenu;
//	case ELevelName::Beta5: return ELevelName::MainMenu;
//  case ELevelName::Beta6: return ELevelName::MainMenu;
		
	default: return ELevelName::MainMenu; // failback
	}
}

uint8 FLevelLoaderStatics::GetNextMainMenuIndex()
{
	if(WasMainMenuIndex == (1 << LEVEL_LOADER_STATICS_MAIN_MENU_INDEX_COUNT) - 1) WasMainMenuIndex = 0;
	
	do
	{
		const uint8 Index = FMath::RandRange(0, LEVEL_LOADER_STATICS_MAIN_MENU_INDEX_COUNT - 1);
		const uint8 IndexMask = (1 << Index);
		
		if((WasMainMenuIndex & IndexMask) != 0) continue;
		
		WasMainMenuIndex |= IndexMask;
		return Index;
	}
	while(true);
}
