// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseCharacter.h"
#include "MainMenuCharacter.generated.h"

struct FUserInterfaceStatics;
class UCameraComponent;

UCLASS()
class PORTALSOLVER_DEV_API AMainMenuCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AMainMenuCharacter();

	UPROPERTY(EditAnywhere, Category = "Main Menu Character|General")
	UCameraComponent* CameraComponent;
	
	virtual void BeginPlay() override;

#if WITH_EDITOR
	virtual void Tick(float DeltaTime) override;
#endif
};
