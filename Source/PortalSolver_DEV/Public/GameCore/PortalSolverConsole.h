// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Engine/Console.h"
#include "PortalSolverConsole.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API UPortalSolverConsole : public UConsole
{
	GENERATED_BODY()

public:
	virtual void ConsoleCommand(const FString& Command) override;
};
