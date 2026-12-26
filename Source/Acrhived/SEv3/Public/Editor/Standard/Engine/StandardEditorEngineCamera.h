// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameCore/Characters/BaseCharacter.h"
#include "GameFramework/Pawn.h"
#include "StandardEditorEngineCamera.generated.h"

class UCameraComponent;

UCLASS()
class PORTALSOLVER_DEV_API AStandardEditorEngineCamera : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AStandardEditorEngineCamera();
	static AStandardEditorEngineCamera* Get(const UObject* WorldContextObject);
	
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* Camera;
    
	#define STANDARD_EDITOR_CAMERA_ROTATION_SPEED 4.f
	#define STANDARD_EDITOR_CAMERA_MOVE_MIN_SPEED 0.5f
	#define STANDARD_EDITOR_CAMERA_MOVE_MAX_SPEED 3.0f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_MIN 100.f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_MAX 2000.f
	#define STANDARD_EDITOR_CAMERA_DISTANCE_SPEED 200.f
	#define STANDARD_EDITOR_CAMERA_HIT_DISTANCE 10000.f
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
#pragma region Input
	void Look_UD(float Value);
	void Look_LR(float Value);
	void Look_Distance(float Value);
	
	void OnLeftMouseButton_Press();
	void OnLeftMouseButton_Release();
	void OnRightMouseButton_Press();
	void OnRightMouseButton_Release();
	
	void Increment();
	void Decrement();
	void Delete();
	
	void Test();
#pragma endregion
	
	bool MakeCast(FHitResult& Hit);
	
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
