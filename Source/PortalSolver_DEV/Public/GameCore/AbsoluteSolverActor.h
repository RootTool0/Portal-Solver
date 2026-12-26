// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "AbsoluteSolverActor.generated.h"


UCLASS()
class PORTALSOLVER_DEV_API AAbsoluteSolverActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AAbsoluteSolverActor();
	
	#define ABSOLUTE_SOLVER_ACTOR_TARGET_DISTANCE 1200
	
	UPROPERTY(EditAnywhere, Category = "Absolute Solver|General")
	UStaticMeshComponent* AbsoluteSolverBasePlane;
	
	UPROPERTY(EditAnywhere, Category = "Absolute Solver|General")
	UStaticMeshComponent* AbsoluteSolverSolverRingHorz;
	
	UPROPERTY(EditAnywhere, Category = "Absolute Solver|General")
	UStaticMeshComponent* AbsoluteSolverSolverRingVert;
	
	UPROPERTY(EditAnywhere, Category = "Absolute Solver|General")
	UStaticMeshComponent* AbsoluteSolverSolverRingCursor;
	
	UPROPERTY(EditAnywhere, Category = "Absolute Solver|General")
	UDecalComponent* AbsoluteSolverSolverTarget;
	
	virtual void BeginPlay() override;
	
	void SetupAbsoluteSolver(float ScaleBase, float ScaleRing);
	void SetAbsoluteSolverIsRotating(bool bIsRotating);
	void SetAbsoluteSolverShiftVisible(bool bVisible);
	void UpdateAbsoluteSolverShift();
	void SetAbsoluteSolverRotation(float bHorz, float bVert);
	
	void AttachToObject(AActor* Actor);
	void DetachFromObject();
};
