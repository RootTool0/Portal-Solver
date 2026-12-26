// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/PortalSolverGameMode.h"

#include "PortalSolverUtilities.h"
#include "GameCore/PortalSolver.h"
#include "Editor/Pse/PseStatics.h"
#include "Editor/Standard/Engine/StandardEditorEngineCamera.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/Characters/MainMenu/MainMenuCharacter.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Nagato/NagatoStatics.h"
#include "Statics/AbsoluteSolverStatics.h"
#include "Statics/CubeElementStatics.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/SolverGunStatics.h"
#include "Statics/UserInterfaceStatics.h"

APortalSolverGameMode::APortalSolverGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	
	DefaultPawnClass = ASingleplayerCharacter::StaticClass();
}

#if WITH_EDITOR
void EditorFixUpStaticData(const FString& LevelName)
{
	if(LevelName == "StandardEditor" || LevelName == "NagatoWorld") return;
	if(LevelName == "LVL_TestMainMenu" || LevelName.StartsWith(TEXT("Main_Menu_"))) { UPortalSolver::LevelName = ELevelName::MainMenu; UPortalSolver::LevelType |= ELevelType::MainMenu; return; }
	
	if(LevelName == "RootToolLogic") { UPortalSolver::LevelName = ELevelName::Beta1   ; UPortalSolver::LevelType = ELevelType::Game; return; }
	if(LevelName == "PseWorld")      { UPortalSolver::LevelName = ELevelName::PseWorld; UPortalSolver::LevelType = ELevelType::Game; return; }
	
//	if(LevelName == "sp_tutorial") { UPortalSolver::LevelName = ELevelName::Tutorial; UPortalSolver::LevelType = ELevelType::Game; return; }
	if(LevelName == "sp_beta1")    { UPortalSolver::LevelName = ELevelName::Beta1   ; UPortalSolver::LevelType = ELevelType::Game; return; }
	if(LevelName == "sp_beta2")    { UPortalSolver::LevelName = ELevelName::Beta2   ; UPortalSolver::LevelType = ELevelType::Game; return; }
	if(LevelName == "sp_beta3")    { UPortalSolver::LevelName = ELevelName::Beta3   ; UPortalSolver::LevelType = ELevelType::Game; return; }
	if(LevelName == "sp_beta4")    { UPortalSolver::LevelName = ELevelName::Beta4   ; UPortalSolver::LevelType = ELevelType::Game; return; }
//	if(LevelName == "sp_beta5")    { UPortalSolver::LevelName = ELevelName::Beta5   ; UPortalSolver::LevelType = ELevelType::Game; return; }
	
	UPortalSolver::LevelName = ELevelName::Beta1; UPortalSolver::LevelType = ELevelType::Game; return;
}
#endif

UClass* APortalSolverGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	// Editor only hotfix!
#if WITH_EDITOR
	EditorFixUpStaticData(UGameplayStatics::GetCurrentLevelName(this, true));
#endif
	
	if(UPortalSolver::LevelName == ELevelName::MainMenu      ) return AMainMenuCharacter         ::StaticClass();
	if(UPortalSolver::LevelName == ELevelName::StandardEditor) return AStandardEditorEngineCamera::StaticClass();
	
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

APawn* APortalSolverGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	FTransform FinalSpawnTransform = SpawnTransform;
	FLevelLoaderStatics::StartLevelEarly(FinalSpawnTransform);
	APawn* Pawn = Super::SpawnDefaultPawnAtTransform_Implementation(NewPlayer, FinalSpawnTransform);
	
	UPortalSolver::PlayerController = Cast<APlayerController>(NewPlayer);
	UPortalSolver::BaseCharacter = Cast<ABaseCharacter>(Pawn);
	OnInitializeWorld();
	
	return Pawn;
}

void APortalSolverGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	FPseStatics::Tick(DeltaTime);
}

void APortalSolverGameMode::OnInitializeWorld()
{
	FUserInterfaceStatics::InitializeToWorld();
	FAbsoluteSolverStatics::InitializeToWorld();
	
	if(UPortalSolver::LevelName == ELevelName::StandardEditor)
		FStandardEditorEngineCore::InitializeToWorld();
	
	if(UPortalSolver::LevelName == ELevelName::NagatoWorld)
		FNagatoStatics::InitializeToWorld();
	
	if(UPortalSolver::LevelName == ELevelName::PseWorld)
		FPseStatics::InitializeToWorld();
}

void APortalSolverGameMode::OnDeinitializeWorld(ELevelName OldLevelName, ELevelName NewLevelName)
{
	if(OldLevelName == ELevelName::PseWorld)
		FPseStatics::DeinitializeFromWorld();
	
	if(OldLevelName == ELevelName::NagatoWorld)
		FNagatoStatics::DeinitializeFromWorld();
}
