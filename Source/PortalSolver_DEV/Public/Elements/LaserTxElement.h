// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once


#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "PortalSolverEnums.h"
#include "Interfaces/LaserElementInterface.h"
#include "LaserTxElement.generated.h"

class UPS_AudioComponent;
class UNiagaraComponent;
class USoundCue;

UCLASS()
class PORTALSOLVER_DEV_API ALaserTxElement : public ABaseElement, public ILaserElementInterface
{
	GENERATED_BODY()
	
public:
	ALaserTxElement();
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx|General")
	UNiagaraComponent* NiagaraComponent;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx|General")
	UPS_AudioComponent* PS_AU_LaserBeam;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx|General")
	UPS_AudioComponent* PS_AU_LaserImpact;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx|General")
	UPS_AudioComponent* PS_AU_ActivateDeactivate;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx")
	bool bShifted = false;
	
	UPROPERTY(EditAnywhere, Category = "Laser Tx")
	ELaserColorEditor LaserColor = ELaserColorEditor::Red;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Root) UpdateRegister(0b00000011); }
	
	virtual void BeginPlay() override;
	void TickLaser(float DeltaTime);
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override { if(InState == State) return; State = InState; Update(); }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	void Update();
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationRXActivateDeactivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRXActivate;
	
	UPROPERTY()
	USoundWave* SoundWaveRXDeactivate;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationLaserBeam;
	
	UPROPERTY()
	USoundCue* SoundCueLaserBeam;
	
	UPROPERTY()
	USoundWave* SoundWaveLaserBeamImpact;
};
