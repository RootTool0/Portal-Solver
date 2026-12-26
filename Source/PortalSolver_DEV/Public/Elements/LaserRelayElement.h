// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Base/BaseElement.h"
#include "Interfaces/LaserElementInterface.h"
#include "LaserRelayElement.generated.h"

class UPS_AudioComponent;
class UNiagaraComponent;
class USoundCue;

UCLASS()
class PORTALSOLVER_DEV_API ALaserRelayElement : public ABaseElement, public ILaserElementInterface
{
	GENERATED_BODY()
	
public:
	ALaserRelayElement();
	
	#define LASER_RELAY_ELEMENT_ROTATION_ACCELERATION .001f
	#define LASER_RELAY_ELEMENT_ROTATION_SPEED 8.f
	#define LASER_RELAY_ELEMENT_ROTATION_MAX_SPEED .075f
	
	UPROPERTY(EditAnywhere, Category = "Laser Relay Element|General")
	UStaticMeshComponent* Root;

	UPROPERTY(EditAnywhere, Category = "Laser Relay Element|General")
	UNiagaraComponent* NiagaraComponent;
	
	UPROPERTY(EditAnywhere, Category = "Laser Relay Element|General")
	UPS_AudioComponent* PS_AU_ActivateDeactivate;

	UPROPERTY(EditAnywhere, Category = "Laser Relay Element|General")
	UPS_AudioComponent* PS_AU_StartLoop;
	
	UPROPERTY(EditAnywhere, Category = "Laser Relay Element")
	bool bOnlyOneColor = false;
	
	UPROPERTY(EditAnywhere, Category = "Laser Relay Element", meta=(EditCondition = "bOnlyOneColor"))
	ELaserColorEditor OneColor = ELaserColorEditor::Red;
	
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

	void UpdateAngle(float DeltaTime);
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationRXActivateDeactivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRXActivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRXDeactivate;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationRXStartLoop;
	
	UPROPERTY()
	USoundCue* SoundCueRXStartLoop;
};
