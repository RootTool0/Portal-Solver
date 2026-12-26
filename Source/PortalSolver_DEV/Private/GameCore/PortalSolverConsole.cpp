// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "GameCore/PortalSolverConsole.h"

void UPortalSolverConsole::ConsoleCommand(const FString& Command)
{
	// 1. Логируем / показываем
	UE_LOG(LogTemp, Warning, TEXT(">>> Console sent: %s"), *Command);
	if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, FString::Printf(TEXT("Console sent: %s"), *Command));

	// 2. *(опционально)* фильтрация – можно просто вернуть и не вызывать Super
	// if (Command.Contains(TEXT("god")))
	//     return;   // команда не уйдёт дальше

	// 3. Передаём дальше (в движок)
	Super::ConsoleCommand(Command);
}
