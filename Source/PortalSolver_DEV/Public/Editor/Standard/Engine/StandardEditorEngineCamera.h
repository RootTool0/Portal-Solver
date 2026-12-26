// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseCharacter.h"
#include "StandardEditorEngineCamera.generated.h"

class UCameraComponent;
class UWidgetInteractionComponent;

UCLASS()
class PORTALSOLVER_DEV_API AStandardEditorEngineCamera : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AStandardEditorEngineCamera();
	static AStandardEditorEngineCamera* Get();
	
	UPROPERTY(EditAnywhere)
	UCameraComponent* Camera;
    
	UPROPERTY(EditAnywhere)
	UWidgetInteractionComponent* WidgetInteraction;
	
	#define STANDARD_EDITOR_CAMERA_ROTATION_SPEED 4.f
	#define STANDARD_EDITOR_CAMERA_MOVE_MIN_SPEED 0.5f
	#define STANDARD_EDITOR_CAMERA_MOVE_MAX_SPEED 3.0f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_MIN 100.f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_MAX 2000.f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_SPEED 200.f
	#define STANDARD_EDITOR_CAMERA_HIT_DISTANCE 16000.f
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
#pragma region Input
	void Look_UD(float Value);
	void Look_LR(float Value);
	void Look_Distance(float Value);
	
	void OnLeftMouseButtonPress();
	void OnLeftMouseButtonRelease();
	void OnRightMouseButtonPress();
	void OnRightMouseButtonRelease();
	void OnMiddleMouseButtonPress();
	void OnMiddleMouseButtonRelease();

	void OnShiftPress();
	void OnShiftRelease();
	
	void Increment();
	void Decrement();
	void Delete();
#pragma endregion
	
	bool Cast(FHitResult& OutHit, bool bIncludeElements, AActor* IgnoreActor = nullptr);
	bool IsCastWidget();
	
	bool bCameraRotating = false;
	bool bCameraTranslating = false;
	
private:
	float Distance = 1000.f;
	float Speed = 250.f;
	FVector PivotPoint;
	FRotator PivotRotation = FRotator(-45, -45, 0);
	
	void RotateCamera(FVector2D MouseOffset);
	void MoveCamera();
};
