// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include <PortalSolverEnums.h>

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "Interfaces/LaserElementInterface.h"
#include "LaserRxElement.generated.h"

class UPS_AudioComponent;
class UNiagaraComponent;
class USoundCue;

UCLASS()
class PORTALSOLVER_DEV_API ALaserRxElement : public ABaseElement, public ILaserElementInterface
{
	GENERATED_BODY()
	
public:	
	ALaserRxElement();
	
	#define LASER_RX_ELEMENT_ROTATION_ACCELERATION .001f
	#define LASER_RX_ELEMENT_ROTATION_SPEED 6.f
	#define LASER_RX_ELEMENT_ROTATION_MAX_SPEED .075f
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element|General")
	UNiagaraComponent* NiagaraComponent;

	UPROPERTY(EditAnywhere, Category = "Laser Rx Element|General")
	UPS_AudioComponent* PS_AU_ActivateDeactivate;

	UPROPERTY(EditAnywhere, Category = "Laser Rx Element|General")
	UPS_AudioComponent* PS_AU_StartLoop;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element")
	bool bShifted = false;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element")
	bool bOnlyOneColor = false;
	
	UPROPERTY(EditAnywhere, Category = "Laser Rx Element", meta=(EditCondition="bOnlyOneColor"))
	ELaserColorEditor OneColor = ELaserColorEditor::Red;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Root) UpdateRegister(0b00001111); }
	
	virtual void BeginPlay() override;
	void TickLaser(float DeltaTime);
	virtual void OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection) override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual int8 GetState() override { return State; }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	int8 LastState;
	ELaserColor LaserColor = ELaserColor::Black;
	float CurrentSpeed;
	float CurrentAngle;
	
	void Update();
	void UpdateAngle(float DeltaTime);
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationRxActivateDeactivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRxActivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRxDeactivate;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationRxStartLoop;
	
	UPROPERTY()
	USoundCue* SoundCueRxStartLoop;
};
