// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverEnums.h"
#include "Base/BaseElement.h"
#include "Interfaces/CubeElementInterface.h"
#include "Interfaces/HighlightableObjectInterface.h"
#include "Interfaces/LaserElementInterface.h"
#include "Statics/CubeElementStatics.h"
#include "LaserCubeElement.generated.h"

class UPS_AudioComponent;
class UNiagaraComponent;
class USoundCue;

UCLASS()
class PORTALSOLVER_DEV_API ALaserCubeElement : public ABaseElement, public ICubeElementInterface, public ILaserElementInterface, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:
	ALaserCubeElement();

	UPROPERTY(EditAnywhere, Category = "Laser Cube Element|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Laser Cube Element|General")
	UNiagaraComponent* NiagaraComponent;

	UPROPERTY(EditAnywhere, Category = "Laser Cube Element|General")
	UPS_AudioComponent* PS_AU_LaserBeam;
	
	UPROPERTY(EditAnywhere, Category = "Laser Cube Element|General")
	UPS_AudioComponent* PS_AU_LaserImpact;
	
	UPROPERTY(EditAnywhere, Category = "Laser Cube Element|General")
	UPS_AudioComponent* PS_AU_Cube;
	
	virtual void BeginPlay() override;
	void TickLaser(float DeltaTime);
	
	virtual float GetMaxVelocity() override { return 500.f; };
	virtual float GetAbsoluteSolverBaseScale() override { return 1.3f; };
	virtual float GetAbsoluteSolverRingScale() override { return 1.f; };
	virtual bool GetIsMultiTake() override { return false; };
	virtual void Destroy() override { FCubeElementStatics::Destroy(TScriptInterface<ICubeElementInterface>(this)); }
	virtual UPS_AudioComponent* GetAudioComponent() override { return PS_AU_Cube; }
	
	virtual void OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection) override;
	ELaserColor GetLaserColor() const { return LaserColor; };
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return !bIsFreeze; }
	virtual void HighlightObject() override   { Root->SetCustomDepthStencilValue(0b00001001); }
	virtual void UnhighlightObject() override { Root->SetCustomDepthStencilValue(0b00000001); }
	
	UFUNCTION()
	void ActorHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit) { FCubeElementStatics::ActorHit(TScriptInterface<ICubeElementInterface>(this)); }

private:
	int8 LastState;
	ELaserColor LaserColor = ELaserColor::Black;
	bool bWasHit = false;
	
	float CurrentSpeed = 0.f;
	float CurrentAngle = 0.f;
	
	// ILaserElementInterface* LastLaserElementInterface = nullptr;
	// FVector LastImpactPoint;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuationLaserBeam;
	
	UPROPERTY()
	USoundCue* SoundCueLaserBeam;
	
	UPROPERTY()
	USoundWave* SoundWaveLaserBeamImpact;
};
