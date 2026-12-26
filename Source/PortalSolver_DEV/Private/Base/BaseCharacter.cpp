// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Base/BaseCharacter.h"

#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	FLevelLoaderStatics::StartLevelFinished();
}

void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	PlayerInputComponent->BindAction("Action_ESC", IE_Pressed, this, &ABaseCharacter::OnBasePauseKeyPressed).bExecuteWhenPaused = true;

#if WITH_EDITOR
	PlayerInputComponent->BindAction("Action_ESC_Editor", IE_Pressed, this, &ABaseCharacter::OnBasePauseKeyPressed).bExecuteWhenPaused = true;
#endif
}

void ABaseCharacter::OnBasePauseKeyPressed()
{
	FUserInterfaceStatics::OnPauseKeyPressed();
}
