// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "Interfaces/HighlightableObjectInterface.h"
#include "Interfaces/LaserElementInterface.h"
#include "LaserPanelElement.generated.h"

class UPS_AudioComponent;
class UNiagaraComponent;
class USoundCue;

UCLASS()
class PORTALSOLVER_DEV_API ALaserPanelElement : public ABaseElement, public ILaserElementInterface, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:
	ALaserPanelElement();
	
	#define LASER_PANEL_ELEMENT_LASERS_NUM 8
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element|General")
	USkeletalMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element|General")
	UStaticMeshComponent* Plane;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element|General")
	UNiagaraComponent* NiagaraComponents[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element|General")
	UPS_AudioComponent* PS_AU_LaserBeams[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element|General")
	UPS_AudioComponent* PS_AU_LaserImpacts[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element")
	float Angle = 45.f;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element")
	float MinAngle = 0.f;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element")
	float MaxAngle = 90.f;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element")
	bool bBroadcastState = false;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element", meta = (EditCondition = "bBroadcastState"))
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Laser Panel Element", meta = (EditCondition = "bBroadcastState"))
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Root) UpdateAngle(); }
	
	virtual void BeginPlay() override;
	void TickLaser(float DeltaTime);
	virtual void OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection) override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual int8 GetState() override { return State; }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return bIsSolverGun && !bIsFreeze && IsSolverGunAvailable(); }
	virtual void HighlightObject() override   { Plane->SetCustomDepthStencilValue(0b00001001); Root->SetCustomDepthStencilValue(0b00001001); }
	virtual void UnhighlightObject() override { Plane->SetCustomDepthStencilValue(0b00000001); Root->SetCustomDepthStencilValue(0b00000001); }
	
	bool IsSolverGunAvailable() const { return !FMath::IsNearlyEqual(MinAngle, MaxAngle, 0.5f); }
	void UpdateAngle();

private:
	int8 LastState;
	uint8 LaserCounter = 0;
	
	ELaserColor LaserColors[LASER_PANEL_ELEMENT_LASERS_NUM];
	ELaserColor LaserLaserColors[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	FVector CachedImpactPoints[LASER_PANEL_ELEMENT_LASERS_NUM];
	FVector CachedDirections[LASER_PANEL_ELEMENT_LASERS_NUM];
	ILaserElementInterface* CachedLaserElementInterfaces[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	FVector CachedInImpactPoints[LASER_PANEL_ELEMENT_LASERS_NUM];
	FVector CachedInDirections[LASER_PANEL_ELEMENT_LASERS_NUM];
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationLaserBeam;
	UPROPERTY()
	USoundCue* SoundCueLaserBeam;
	UPROPERTY()
	USoundWave* SoundWaveLaserBeamImpact;
	
	void UpdateState();
	void UpdateStateColor();
};
