// Copyright Epic Games, Inc. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PS_GameMode.generated.h"

class AFPS_MainMenu;

UCLASS()
class PORTALSOLVER_DEV_API APS_GameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFPS_MainMenu> FPS_MainMenu;
	
	virtual void BeginPlay() override;
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	UFUNCTION(Exec)
	void AbsoluteSolverSetParameter(const FString& ASParamName, float ASValue);
	UFUNCTION(Exec)
	void AbsoluteSolverSaveParameters();
	UFUNCTION(Exec)
	void AbsoluteSolverPrintParameters();
	UFUNCTION(Exec)
	void AbsoluteSolverReloadParameters();
	UFUNCTION(Exec)
	void AbsoluteSolverResetParameters();
	UFUNCTION(Exec)
	void AbsoluteSolverApplyChanges();
	UFUNCTION(Exec)
	void AbsoluteSolverCheckTextures();
};
