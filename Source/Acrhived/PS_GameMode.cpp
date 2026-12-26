// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "PS_GameMode.h"

#include "FPS_MainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/AbsoluteSolverSubsystem.h"

void APS_GameMode::BeginPlay()
{
	Super::BeginPlay();
	UAbsoluteSolverSubsystem::Get(this)->LoadAndUpdateMPC(GetWorld());
}

UClass* APS_GameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if(FPS_MainMenu)
	{
		FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
		if(LevelName == "Main_Menu" || LevelName == "LVL_TestMainMenu") return FPS_MainMenu.Get();
	}
	
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

void APS_GameMode::AbsoluteSolverSetParameter(const FString& ASParamName, float ASValue)
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverSetParameter(ASParamName, ASValue);
}

void APS_GameMode::AbsoluteSolverSaveParameters()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverSaveParameters();
}

void APS_GameMode::AbsoluteSolverPrintParameters()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverPrintParameters();
}

void APS_GameMode::AbsoluteSolverReloadParameters()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverReloadParameters();
}

void APS_GameMode::AbsoluteSolverResetParameters()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverResetParameters();
}

void APS_GameMode::AbsoluteSolverApplyChanges()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverApplyChanges();
}

void APS_GameMode::AbsoluteSolverCheckTextures()
{
	UAbsoluteSolverSubsystem::Get(this)->AbsoluteSolverCheckTextures();
}
