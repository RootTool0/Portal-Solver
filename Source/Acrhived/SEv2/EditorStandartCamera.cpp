#include "EditorStandartCamera.h"

#include "EditorStandartBlock.h"
#include "EditorStandartSelector.h"
#include "EditorStandartSubsystem.h"
#include "PortalSolverUtilities.h"
#include "Camera/CameraComponent.h"
#include "Subsystems/UserInterfaceSubsystem.h"

bool IntersectRayWithPlane(const FVector& RayOrigin, const FVector& RayDirection, const FVector& PlanePoint, const FVector& PlaneNormal, FVector& OutIntersectionPoint)
{
	float Denominator = FVector::DotProduct(RayDirection, PlaneNormal);
	if(FMath::Abs(Denominator) < KINDA_SMALL_NUMBER) return false;
	
	float T = FVector::DotProduct(PlanePoint - RayOrigin, PlaneNormal) / Denominator;
	if(T < 0) return false;
    
	OutIntersectionPoint = RayOrigin + RayDirection * T;
	return true;
}

FVector GridSnapVector(FVector Vector, const FVector& Direction)
{
	double& MaxVectorComponent = PortalSolverUtilities::GetMaxComponentByDirection(Vector, Direction);
	MaxVectorComponent = FMath::GridSnap(MaxVectorComponent, 200);
	return Vector;
}

AEditorStandartCamera::AEditorStandartCamera()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	SetRootComponent(Camera);
    
	Camera->SetOrthoWidth(2000.0f);
	Camera->SetOrthoNearClipPlane(0.0f);
	Camera->SetOrthoFarClipPlane(10000.0f);
}

void AEditorStandartCamera::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// AXIS //
	PlayerInputComponent->BindAxis("Axis_Look_UD", this,  &AEditorStandartCamera::Look_UD);
	PlayerInputComponent->BindAxis("Axis_Look_LR", this,  &AEditorStandartCamera::Look_LR);
	PlayerInputComponent->BindAxis("Axis_Distance", this, &AEditorStandartCamera::Look_Distance);
	
	// ACTIONS //
	PlayerInputComponent->BindAction("Action_Throw", IE_Pressed,  this, &AEditorStandartCamera::OnLeftMouseButton_Press);
	PlayerInputComponent->BindAction("Action_Throw", IE_Released, this, &AEditorStandartCamera::OnLeftMouseButton_Release);
	
	PlayerInputComponent->BindAction("Action_Rotate", IE_Pressed,  this, &AEditorStandartCamera::OnRightMouseButton_Press);
	PlayerInputComponent->BindAction("Action_Rotate", IE_Released, this, &AEditorStandartCamera::OnRightMouseButton_Release);

	PlayerInputComponent->BindAction("Action_Increment", IE_Released, this, &AEditorStandartCamera::Increment);
	PlayerInputComponent->BindAction("Action_Decrement", IE_Released, this, &AEditorStandartCamera::Decrement);
}

void AEditorStandartCamera::BeginPlay()
{
	Super::BeginPlay();
	
	UUserInterfaceSubsystem::Get(this)->InitUserInterface(ERunUIType::RUIT_EditorStandart, GetWorld());
	
	PlayerController = GetWorld()->GetFirstPlayerController();
	EditorStandartSubsystem = UEditorStandartSubsystem::Get(this);
	EditorStandartSubsystem->Init();
	
	MoveCamera();

	// TODO: TEST
	EditorStandartSubsystem->Blocks.Add(FIntVector(100, 100, 100)) = GetWorld()->SpawnActor<AEditorStandartBlock>();
	EditorStandartSubsystem->Blocks[FIntVector(100, 100, 100)]->SetActorLocation(FVector(100, 100, 100));
	EditorStandartSubsystem->Blocks[FIntVector(100, 100, 100)]->Right.SetElement(FEditorStandartElement::GetDefaultElement("ADoorElement"));
	EditorStandartSubsystem->Blocks[FIntVector(100, 100, 100)]->Down.SetElement(FEditorStandartElement::GetDefaultElement("AButtonElement"));
	/*EditorStandartSubsystem->Blocks.Add(FIntVector(100, -100, 100)) = GetWorld()->SpawnActor<AEditorStandartBlock>();
	EditorStandartSubsystem->Blocks[FIntVector(100, -100, 100)]->SetActorLocation(FVector(100, -100, 100));*/
	EditorStandartSubsystem->Reculling();

	EditorStandartSubsystem->EditorStandartElementConnections.Emplace(&EditorStandartSubsystem->Blocks[FIntVector(100, 100, 100)]->Down, &EditorStandartSubsystem->Blocks[FIntVector(100, 100, 100)]->Right);
}

void AEditorStandartCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateDragging();
}

void AEditorStandartCamera::MoveCamera(FVector2D MouseOffset)
{
	if(bCameraRotating)
	{
		PivotRotation.Pitch = FMath::Clamp(PivotRotation.Pitch - MouseOffset.X, -89.0f, 89.0f);
		PivotRotation.Yaw += MouseOffset.Y;
	}
    else if(bCameraTranslating)
    {
	    PivotPoint += (GetActorUpVector() * MouseOffset.X) + (-GetActorRightVector() * MouseOffset.Y);
    }
	
    SetActorLocationAndRotation(PivotPoint - PivotRotation.RotateVector(FVector(Distance, 0, 0)), PivotRotation);
}

void AEditorStandartCamera::OnMouseButton(bool bIsLeftMouse, bool bNewState)
{
	bIsLeftMouse ? bLeftMouse = bNewState : bRightMouse = bNewState;
	bool bWasHit = false;
	
	if(!(bLeftMouse && OnDragging(bWasHit)))
	{
		bIsDragging = false;
		EditorStandartSubsystem->EditorStandartSelector->SetActorHiddenInGame(true);
	}

	if(!bIsDragging)
	{
		if(bLeftMouse || bRightMouse)
		{
			PlayerController->SetInputMode(FInputModeGameOnly());
			PlayerController->SetShowMouseCursor(false);
		}
		else
		{
        
			PlayerController->SetInputMode(FInputModeGameAndUI());
			PlayerController->SetShowMouseCursor(true);
		}
	}
	
	bCameraRotating    = !bWasHit && !bIsDragging && bLeftMouse;
	bCameraTranslating = !bWasHit && !bIsDragging && bRightMouse;
}

bool AEditorStandartCamera::OnDragging(bool& bWasHit)
{
	EditorStandartSubsystem->EditorStandartSelector->SetActorHiddenInGame(true);
	FVector WorldLocation, WorldDirection;
	if(!PlayerController->DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
		return false;

	TArray<FHitResult> HitResults;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(EditorStandartSubsystem->EditorStandartSelector);
	GetWorld()->LineTraceMultiByChannel(HitResults, WorldLocation, WorldLocation + (WorldDirection * 10000.0f), ECC_Visibility, CollisionParams);

	bWasHit = !HitResults.IsEmpty();
	if(!bWasHit) return false;

	for(const FHitResult& HitResult : HitResults)
	{
		if(!HitResult.GetComponent()->IsVisible()) continue;
		if(FVector::DotProduct(HitResult.GetComponent()->GetUpVector(), WorldDirection) > 0.f) continue;
	
		if(AEditorStandartBlock* EditorStandartBlock = Cast<AEditorStandartBlock>(HitResult.GetActor()))
		{
			// TODO
			// UStaticMeshComponent* StaticMeshComponent = EditorStandartBlock->GetWorldNearFaceComponent(HitResult.Location);
			// EditorStandartSubsystem->EditorStandartSelector->SetActorLocation(StaticMeshComponent->GetComponentLocation());
			// EditorStandartSubsystem->EditorStandartSelector->SetActorRotation(StaticMeshComponent->GetComponentRotation());
			
			CachedHitLocation = HitResult.Location;
			CachedActorLocation = EditorStandartSubsystem->EditorStandartSelector->GetActorLocation();
			CachedDragDirection = EditorStandartSubsystem->EditorStandartSelector->GetActorUpVector();
			CachedDragPlane = GetActorForwardVector();
			CachedDragDistance = 0;
				
			bIsDragging = true;
			EditorStandartSubsystem->EditorStandartSelector->SetActorHiddenInGame(false);
				
			PlayerController->SetInputMode(FInputModeGameAndUI());
			PlayerController->SetShowMouseCursor(true);
				
			// DrawDebugPoint(GetWorld(), StaticMeshComponent->GetComponentLocation(), 16.0f, FColor::Red, false, 2.0f);
			// DrawDebugPoint(GetWorld(), CachedHitLocation, 16.0f, FColor::Yellow, false, 2.0f);
			
			return true;
		}
	}
	
	return false;
}

void AEditorStandartCamera::UpdateDragging()
{
	if(bIsDragging)
	{
		FVector WorldLocation, WorldDirection;
		if(!PlayerController->DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
			return;
    
		// Находим текущую точку пересечения мыши с плоскостью
		FVector CurrentMouseWorldPos;
		if(IntersectRayWithPlane(WorldLocation, WorldDirection, CachedHitLocation, CachedDragPlane, CurrentMouseWorldPos))
		{
			FVector MouseOffset = CurrentMouseWorldPos - CachedHitLocation;
			int DragDistance = FMath::GridSnap(FVector::DotProduct(MouseOffset, CachedDragDirection), 200);

			if(DragDistance != CachedDragDistance)
			{
				CachedDragDistance > DragDistance ? Increment() : Decrement();
				CachedDragDistance = DragDistance;
			}
		}
	}

	if(!EditorStandartSubsystem->EditorStandartSelector->IsHidden())
		EditorStandartSubsystem->EditorStandartSelector->SetActorLocation(CachedActorLocation + (CachedDragDirection * CachedDragDistance));
}

void AEditorStandartCamera::Increment()
{
	EditorStandartSubsystem->Increment();
}

void AEditorStandartCamera::Decrement()
{
	EditorStandartSubsystem->Decrement();
}
