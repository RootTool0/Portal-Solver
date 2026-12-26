// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
    ABaseCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()) {}

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
private:
	void OnBasePauseKeyPressed();
};
