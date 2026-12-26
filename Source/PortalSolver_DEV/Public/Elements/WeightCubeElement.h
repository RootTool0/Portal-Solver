// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "RegisterUtilities.h"
#include "Base/BaseElement.h"
#include "Interfaces/CubeElementInterface.h"
#include "Interfaces/HighlightableObjectInterface.h"
#include "Statics/CubeElementStatics.h"
#include "WeightCubeElement.generated.h"

class UNiagaraComponent;
class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API AWeightCubeElement : public ABaseElement, public ICubeElementInterface, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:
	AWeightCubeElement();

	UPROPERTY(EditAnywhere, Category = "Weight Cube Element|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Weight Cube Element|General")
	UNiagaraComponent* NiagaraComponent;
	
	UPROPERTY(EditAnywhere, Category = "Weight Cube Element|General")
	UPS_AudioComponent* PS_AU_Cube;
	
	UPROPERTY(EditAnywhere, Category = "Weight Cube Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Weight Cube Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Weight Cube Element")
	bool bCallbackPingEasterEgg = false;
	
	UFUNCTION()
	void ActorHit(AActor* SelfActor, AActor* OtherActor, FVector NormalImpulse, const FHitResult& Hit) { FCubeElementStatics::ActorHit(TScriptInterface<ICubeElementInterface>(this)); }
	
	virtual void BeginPlay() override;
	
	virtual float GetMaxVelocity() override { return 500.f; };
	virtual float GetAbsoluteSolverBaseScale() override { return 1.3f; };
	virtual float GetAbsoluteSolverRingScale() override { return 1.f; };
	virtual bool GetIsMultiTake() override { return true; };
	virtual void Destroy() override { FCubeElementStatics::Destroy(TScriptInterface<ICubeElementInterface>(this)); }
	virtual UPS_AudioComponent* GetAudioComponent() override { return PS_AU_Cube; }
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return !bIsFreeze; }
	virtual void HighlightObject() override   { Root->SetCustomDepthStencilValue(RegisterUtilities::GetBit(Registers[0], 0) ? 0b00001101 : 0b00001001); }
	virtual void UnhighlightObject() override { Root->SetCustomDepthStencilValue(RegisterUtilities::GetBit(Registers[0], 0) ? 0b00000101 : 0b00000001); }
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override { if((InIndexAsBit & 0b00000110) != 0) SetState(State); }
	virtual void SetState(int8 InState) override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
};
