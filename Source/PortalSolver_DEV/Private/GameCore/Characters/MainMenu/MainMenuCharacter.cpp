// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/Characters/MainMenu/MainMenuCharacter.h"

#include "EngineUtils.h"
#include "Camera/CameraComponent.h"
#include "GameCore/PortalSolver.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerStart.h"

AMainMenuCharacter::AMainMenuCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
#if WITH_EDITOR
	PrimaryActorTick.bCanEverTick = true;
#endif
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(RootComponent);
	CameraComponent->bUsePawnControlRotation = false;
	
	GetCharacterMovement()->DisableMovement(); 
	GetCharacterMovement()->SetMovementMode(MOVE_Custom);
	GetCharacterMovement()->GravityScale = 0.0f;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

void AMainMenuCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if(TActorIterator<APlayerStart> It(GetWorld()); It)
		SetActorTransform(It->GetActorTransform());
	
	SetActorEnableCollision(false);
	
	if(APlayerController* PlayerController = UPortalSolver::PlayerController.Get())
	{
		PlayerController->SetShowMouseCursor(true);
		PlayerController->SetIgnoreMoveInput(true);
		PlayerController->SetIgnoreLookInput(true);
	}
}

#if WITH_EDITOR
#include "Statics/LevelLoaderStatics.h"

void AMainMenuCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if(UPortalSolver::PlayerController->IsInputKeyDown(EKeys::Zero))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::White, "[Cheat Menu] Respawn to the new Main Menu!");
		UPortalSolver::LevelType = ELevelType::MainMenu;
		FLevelLoaderStatics::LoadLevelShort(ELevelName::MainMenu);
	}
}
#endif
