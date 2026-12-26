// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineCamera.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetInteractionComponent.h"
#include "Editor/Standard/Element/StandardEditorElementActor.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/PortalSolver.h"
#include "GameFramework/CharacterMovementComponent.h"

AStandardEditorEngineCamera::AStandardEditorEngineCamera()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent); 
	Camera->bUsePawnControlRotation = false;
	
	WidgetInteraction = CreateDefaultSubobject<UWidgetInteractionComponent>(TEXT("WidgetInteraction"));
	WidgetInteraction->SetupAttachment(Camera); 
	WidgetInteraction->InteractionDistance = STANDARD_EDITOR_CAMERA_DISTANCE_MAX;
	WidgetInteraction->InteractionSource = EWidgetInteractionSource::Mouse;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

AStandardEditorEngineCamera* AStandardEditorEngineCamera::Get()
{
	return ::Cast<AStandardEditorEngineCamera>(UPortalSolver::PlayerController->GetPawn());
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
	PlayerInputComponent->BindAction("Action_Throw", IE_Pressed,  this, &AStandardEditorEngineCamera::OnLeftMouseButtonPress );
	PlayerInputComponent->BindAction("Action_Throw", IE_Released, this, &AStandardEditorEngineCamera::OnLeftMouseButtonRelease);
	
	PlayerInputComponent->BindAction("Action_Rotate", IE_Pressed,  this, &AStandardEditorEngineCamera::OnRightMouseButtonPress );
	PlayerInputComponent->BindAction("Action_Rotate", IE_Released, this, &AStandardEditorEngineCamera::OnRightMouseButtonRelease);
	
	PlayerInputComponent->BindAction("Action_Middle", IE_Pressed,  this, &AStandardEditorEngineCamera::OnMiddleMouseButtonPress );
	PlayerInputComponent->BindAction("Action_Middle", IE_Released, this, &AStandardEditorEngineCamera::OnMiddleMouseButtonRelease);
	
	PlayerInputComponent->BindAction("Action_Shift_SE", IE_Pressed,  this, &AStandardEditorEngineCamera::OnShiftPress );
	PlayerInputComponent->BindAction("Action_Shift_SE", IE_Released, this, &AStandardEditorEngineCamera::OnShiftRelease);
	
	PlayerInputComponent->BindAction("Action_Increment", IE_Released, this, &AStandardEditorEngineCamera::Increment);
	PlayerInputComponent->BindAction("Action_Decrement", IE_Released, this, &AStandardEditorEngineCamera::Decrement);
	PlayerInputComponent->BindAction("Action_Delete",    IE_Released, this, &AStandardEditorEngineCamera::Delete);
}

void AStandardEditorEngineCamera::Look_UD(float Value)  { FVector2D MouseOffset = FVector2D(Value, 0); FStandardEditorEngineCore::OnMouseMove(); RotateCamera(MouseOffset * STANDARD_EDITOR_CAMERA_ROTATION_SPEED); }
void AStandardEditorEngineCamera::Look_LR(float Value)  { FVector2D MouseOffset = FVector2D(0, Value); FStandardEditorEngineCore::OnMouseMove(); RotateCamera(MouseOffset * STANDARD_EDITOR_CAMERA_ROTATION_SPEED); }
void AStandardEditorEngineCamera::Look_Distance(float Value) { Distance = FMath::Clamp(Distance - Value * STANDARD_EDITOR_CAMERA_DISTANCE_SPEED, STANDARD_EDITOR_CAMERA_DISTANCE_MIN, STANDARD_EDITOR_CAMERA_DISTANCE_MAX); MoveCamera(); }

void AStandardEditorEngineCamera::OnLeftMouseButtonPress()     { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Left  , true ); }
void AStandardEditorEngineCamera::OnLeftMouseButtonRelease()   { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Left  , false); }
void AStandardEditorEngineCamera::OnRightMouseButtonPress()    { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Right , true ); }
void AStandardEditorEngineCamera::OnRightMouseButtonRelease()  { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Right , false); }
void AStandardEditorEngineCamera::OnMiddleMouseButtonPress()   { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Middle, true ); }
void AStandardEditorEngineCamera::OnMiddleMouseButtonRelease() { FStandardEditorEngineCore::OnMouseButton(EMouseButton::Middle, false); }

void AStandardEditorEngineCamera::OnShiftPress()   { FStandardEditorEngineCore::bShift = true ; }
void AStandardEditorEngineCamera::OnShiftRelease() { FStandardEditorEngineCore::bShift = false; }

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

bool AStandardEditorEngineCamera::Cast(FHitResult& OutHit, bool bIncludeElements, AActor* IgnoreActor)
{
	FVector WorldLocation, WorldDirection;
	const FVector2D MousePosition = FStandardEditorEngineCore::GetMousePosition();
	if(!UPortalSolver::PlayerController->DeprojectScreenPositionToWorld(MousePosition.X, MousePosition.Y, WorldLocation, WorldDirection))
		return false;
	
	TArray<FHitResult> HitResults;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(IgnoreActor);
	CollisionParams.AddIgnoredComponent(FStandardEditorEngineCore::WidgetComponent.Get());
	
	GPortalSolver->GetWorld()->LineTraceMultiByChannel(HitResults, WorldLocation, WorldLocation + (WorldDirection * STANDARD_EDITOR_CAMERA_HIT_DISTANCE), ECC_Visibility, CollisionParams);
	if(HitResults.IsEmpty()) return false;
	
	HitResults.RemoveAll([bIncludeElements, WorldDirection](const FHitResult& Hit)
	{
		if(!Hit.GetActor()) return true;
		if(Hit.GetActor()->IsA(AStandardEditorElementActor::StaticClass())) return !bIncludeElements;
		return FVector::DotProduct(Hit.GetComponent()->GetUpVector(), WorldDirection) > 0.0f;
	});
	
	if(HitResults.IsEmpty()) return false;
	
	OutHit = HitResults[0];
	return true;
}

bool AStandardEditorEngineCamera::IsCastWidget()
{
	FVector WorldLocation, WorldDirection;
	const FVector2D MousePosition = FStandardEditorEngineCore::GetMousePosition();
	if(!UPortalSolver::PlayerController->DeprojectScreenPositionToWorld(MousePosition.X, MousePosition.Y, WorldLocation, WorldDirection))
		return false;
	
	TArray<FHitResult> HitResults;
	GPortalSolver->GetWorld()->LineTraceMultiByChannel(HitResults, WorldLocation, WorldLocation + (WorldDirection * STANDARD_EDITOR_CAMERA_HIT_DISTANCE), ECC_Visibility, FCollisionQueryParams());
	
	if(HitResults.IsValidIndex(0) && HitResults[0].GetComponent() && HitResults[0].GetComponent()->IsA(UWidgetComponent::StaticClass())) return true;
	if(HitResults.IsValidIndex(1) && HitResults[1].GetComponent() && HitResults[1].GetComponent()->IsA(UWidgetComponent::StaticClass())) return true;
	
	return false;
}
