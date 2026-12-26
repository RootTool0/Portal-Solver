#include "Editor/Standard/Engine/StandardEditorEngineCamera.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/PortalSolverStorage.h"
#include "GameFramework/CharacterMovementComponent.h"

AStandardEditorEngineCamera::AStandardEditorEngineCamera()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent); 
	Camera->bUsePawnControlRotation = false;

	// Selector = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Selector"));
	// Selector->SetMaterial()
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

AStandardEditorEngineCamera* AStandardEditorEngineCamera::Get(const UObject* WorldContextObject)
{
	if(WorldContextObject)
		if(UWorld* World = WorldContextObject->GetWorld())
			if(APlayerController* PlayerController = World->GetFirstPlayerController())
				if(APawn* Pawn = PlayerController->GetPawn())
					return Cast<AStandardEditorEngineCamera>(Pawn);
	return nullptr;
}

void AStandardEditorEngineCamera::BeginPlay()
{
	Super::BeginPlay();
	
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	
	MoveCamera();
}

void AStandardEditorEngineCamera::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// AXIS //
	PlayerInputComponent->BindAxis("Axis_Look_UD",  this, &AStandardEditorEngineCamera::Look_UD);
	PlayerInputComponent->BindAxis("Axis_Look_LR",  this, &AStandardEditorEngineCamera::Look_LR);
	PlayerInputComponent->BindAxis("Axis_Distance", this, &AStandardEditorEngineCamera::Look_Distance);
	
	// ACTIONS //
	PlayerInputComponent->BindAction("Action_Throw", IE_Pressed,  this, &AStandardEditorEngineCamera::OnLeftMouseButton_Press);
	PlayerInputComponent->BindAction("Action_Throw", IE_Released, this, &AStandardEditorEngineCamera::OnLeftMouseButton_Release);
	
	PlayerInputComponent->BindAction("Action_Rotate", IE_Pressed,  this, &AStandardEditorEngineCamera::OnRightMouseButton_Press);
	PlayerInputComponent->BindAction("Action_Rotate", IE_Released, this, &AStandardEditorEngineCamera::OnRightMouseButton_Release);

	PlayerInputComponent->BindAction("Action_Increment", IE_Released, this, &AStandardEditorEngineCamera::Increment);
	PlayerInputComponent->BindAction("Action_Decrement", IE_Released, this, &AStandardEditorEngineCamera::Decrement);
	PlayerInputComponent->BindAction("Action_Delete",    IE_Released, this, &AStandardEditorEngineCamera::Delete);
	
	PlayerInputComponent->BindAction("Action_Test", IE_Released, this, &AStandardEditorEngineCamera::Test);
}

void AStandardEditorEngineCamera::Look_UD(float Value)  { FVector2D MouseOffset = FVector2D(Value, 0); FStandardEditorEngineCore::OnMouseMove(MouseOffset); RotateCamera(MouseOffset * STANDARD_EDITOR_CAMERA_ROTATION_SPEED); }
void AStandardEditorEngineCamera::Look_LR(float Value)  { FVector2D MouseOffset = FVector2D(0, Value); FStandardEditorEngineCore::OnMouseMove(MouseOffset); RotateCamera(MouseOffset * STANDARD_EDITOR_CAMERA_ROTATION_SPEED); }
void AStandardEditorEngineCamera::Look_Distance(float Value) { Distance = FMath::Clamp(Distance - Value * STANDARD_EDITOR_CAMERA_DISTANCE_SPEED, STANDARD_EDITOR_CAMERA_DISTANCE_MIN, STANDARD_EDITOR_CAMERA_DISTANCE_MAX); MoveCamera(); }

void AStandardEditorEngineCamera::OnLeftMouseButton_Press()    { FStandardEditorEngineCore::OnMouseButton(true , true ); }
void AStandardEditorEngineCamera::OnLeftMouseButton_Release()  { FStandardEditorEngineCore::OnMouseButton(true , false); }
void AStandardEditorEngineCamera::OnRightMouseButton_Press()   { FStandardEditorEngineCore::OnMouseButton(false, true ); }
void AStandardEditorEngineCamera::OnRightMouseButton_Release() { FStandardEditorEngineCore::OnMouseButton(false, false); }
void AStandardEditorEngineCamera::Increment()                  { FStandardEditorEngineCore::Increment(); }
void AStandardEditorEngineCamera::Decrement()                  { FStandardEditorEngineCore::Decrement(); }
void AStandardEditorEngineCamera::Delete()                     { FStandardEditorEngineCore::Delete(); }

void AStandardEditorEngineCamera::RotateCamera(FVector2D MouseOffset)
{
	if(bCameraRotating)
	{
		PivotRotation.Pitch = FMath::Clamp(PivotRotation.Pitch - MouseOffset.X, -89.0f, 89.0f);
		PivotRotation.Yaw += MouseOffset.Y;
	}
	
	if(bCameraTranslating)
		PivotPoint += ((Camera->GetUpVector() * MouseOffset.X) + (-Camera->GetRightVector() * MouseOffset.Y)) * Speed;
	
	MoveCamera();
}

void AStandardEditorEngineCamera::MoveCamera()
{
	Speed = FMath::GetMappedRangeValueClamped(FVector2D(STANDARD_EDITOR_CAMERA_DISTANCE_MIN, STANDARD_EDITOR_CAMERA_DISTANCE_MAX), FVector2D(STANDARD_EDITOR_CAMERA_MOVE_MIN_SPEED, STANDARD_EDITOR_CAMERA_MOVE_MAX_SPEED), Distance);
	Camera->SetRelativeLocationAndRotation(PivotPoint - PivotRotation.RotateVector(FVector(Distance, 0, 0)), PivotRotation);
}

bool AStandardEditorEngineCamera::MakeCast(FHitResult& Hit)
{
	FVector WorldLocation, WorldDirection;
	if(!UPortalSolverStorage::PlayerController->DeprojectMousePositionToWorld(WorldLocation, WorldDirection)) return false;
	
	TArray<FHitResult> HitResults;
	FCollisionQueryParams CollisionParams;
	UPortalSolverStorage::World->LineTraceMultiByChannel(HitResults, WorldLocation, WorldLocation + (WorldDirection * STANDARD_EDITOR_CAMERA_HIT_DISTANCE), ECC_Visibility, CollisionParams); // 109
	
	if(HitResults.IsEmpty()) return false;
	HitResults = HitResults.FilterByPredicate([&](const FHitResult& H) { return H.GetComponent() && H.GetComponent()->IsVisible(); });
	
	/*
	for(const FHitResult& HitResult : HitResults)
		if(HitResult.GetComponent()->IsVisible() && FVector::DotProduct(HitResult.GetComponent()->GetForwardVector(), WorldDirection) < 0.f) // HitResult.GetComponent()->IsA<UStaticMeshComponent>() && 
		{
			Hit = HitResult;
			return true;
		}
	*/
	
	if(HitResults.IsEmpty()) return false;
	Hit = HitResults.Num() >= 2 ? HitResults[1] : HitResults[0];
	return true;
}

void AStandardEditorEngineCamera::Test() { FStandardEditorEngineCore::Test(); }
