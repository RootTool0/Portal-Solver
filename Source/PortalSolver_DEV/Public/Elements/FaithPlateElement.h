// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "FaithPlateElement.generated.h"

class UPS_AudioComponent;
class UBoxComponent;

UCLASS()
class PORTALSOLVER_DEV_API AFaithPlateElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	AFaithPlateElement();
	
	#define FAITH_PLATE_ELEMENT_DEBUG_NUM_SEGMENTS 25
	#define FAITH_PLATE_ELEMENT_UP_ANGLE 0.95f
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element|General")
	USkeletalMeshComponent* FaithPlate;

	UPROPERTY(EditAnywhere, Category = "Faith Plate Element|General")
	UBoxComponent* Trigger;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element|General")
	UBoxComponent* Collision;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element|General")
	UPS_AudioComponent* PS_AU_FaithPlate;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faith Plate Element",  meta = (ExposeOnSpawn = "true", MakeEditWidget = true))
	FVector TargetPoint = FVector(0, 200, 0);
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element")
	int16 VertexZ = 0;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element")
	bool bGlobalCoordinates = false;
	
	UPROPERTY(EditAnywhere, Category = "Faith Plate Element")
	bool bReleaseObjectOnLaunch = true;
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
#if WITH_EDITOR
	virtual void OnConstruction(const FTransform& Transform) override;
#endif
	
	virtual void BeginPlay() override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	FVector Velocity3D = FVector::ZeroVector;
	
	UPROPERTY()
	TArray<AActor*> CachedActors;
	
	UPROPERTY()
	UAnimSequence* AnimSequence;
	
	UPROPERTY()
	USoundWave* SoundLaunch;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
	
	void CalculateVelocity(FVector2D& Velocity, float& TimeTotal) {}
	void RecalculateVelocity();
	void ThrowActor(AActor* Actor);
	void PlayAnimation();
	
	FVector TransformPosition       (bool bInGlobalCoordinates, FVector InPosition) { return bInGlobalCoordinates ? GetActorTransform().       TransformPosition(InPosition) : InPosition; }
	FVector InverseTransformPosition(bool bInGlobalCoordinates, FVector InPosition) { return bInGlobalCoordinates ? GetActorTransform().InverseTransformPosition(InPosition) : InPosition; }
};
