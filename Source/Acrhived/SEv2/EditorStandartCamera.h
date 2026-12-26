#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EditorStandartCamera.generated.h"

class UEditorStandartSubsystem;
class UCameraComponent;

UCLASS()
class AEditorStandartCamera : public APawn
{
    GENERATED_BODY()
	
public:
	AEditorStandartCamera();
	
	#define EDITOR_STANDART_CAMERA_ROTATION_SPEED 4.f
	#define EDITOR_STANDART_CAMERA_DISTANCE_SPEED 250.f
	
    UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;
    
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
#pragma region Input
	void Look_UD(float Value)  { MoveCamera(FVector2D(Value * EDITOR_STANDART_CAMERA_ROTATION_SPEED, 0)); }
	void Look_LR(float Value)  { MoveCamera(FVector2D(0, Value * EDITOR_STANDART_CAMERA_ROTATION_SPEED)); }
	void Look_Distance(float Value) { Distance -= Value * EDITOR_STANDART_CAMERA_DISTANCE_SPEED; MoveCamera(); }
	
	void OnLeftMouseButton_Press()    { OnMouseButton(true, true);   }
	void OnLeftMouseButton_Release()  { OnMouseButton(true, false);  }
	void OnRightMouseButton_Press()   { OnMouseButton(false, true);  }
	void OnRightMouseButton_Release() { OnMouseButton(false, false); }
#pragma endregion
	
private:
	float Distance = 1000;
	bool bLeftMouse = false;
	bool bRightMouse = false;
	bool bCameraRotating = false;
	bool bCameraTranslating = false;
	
	FVector PivotPoint;
	FRotator PivotRotation = FRotator(-45, -45, 0);
	
	void MoveCamera(FVector2D MouseOffset = FVector2D::ZeroVector);
	void OnMouseButton(bool bIsLeftMouse, bool bNewState);
	
	UPROPERTY()
	APlayerController* PlayerController;
	
	UPROPERTY()
	UEditorStandartSubsystem* EditorStandartSubsystem;
	FVector CachedHitLocation;
	FVector CachedActorLocation;
	FVector CachedDragDirection;
	FVector CachedDragPlane;
	int CachedDragDistance;
	bool bIsDragging = false;
	
	bool OnDragging(bool& bWasHit);
	void UpdateDragging();
	
	void Increment();
	void Decrement();
};
