// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include <Interfaces/HighlightableObjectInterface.h>

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "GameFramework/Actor.h"
#include "SolverButtonElement.generated.h"

class UPS_AudioComponent;

UENUM()
enum class ESolverButtonElementType : uint8
{
	Switch = 0 UMETA(DisplayName = "Switch"),
	Click  = 1 UMETA(DisplayName = "Click"),
	Timer  = 2 UMETA(DisplayName = "Timer"),
	Once   = 3 UMETA(DisplayName = "Once")
};

UCLASS()
class PORTALSOLVER_DEV_API ASolverButtonElement : public ABaseElement, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:
	ASolverButtonElement();
	
	#define SOLVER_BUTTON_ELEMENT_CLICK_DELAY 0.1
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Solver Button Element|General")
	UStaticMeshComponent* Root;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Solver Button Element|General")
	UPS_AudioComponent* PS_AU_SolverButton;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element")
	ESolverButtonElementType Type;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element", meta=(EditCondition="Type == ESolverButtonElementType::Timer"))
	uint8 TimerSeconds = 5.f;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element")
	bool bPlane = false;
	
	UPROPERTY(EditAnywhere, Category = "Solver Button Element")
	bool bCallbackPingGreen = false;
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); if(Root) UpdateRegister(0b00000001); }
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return !bBlocked && bIsSolverGun; }
	virtual void HighlightObject() override;
	virtual void UnhighlightObject() override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual int8 GetState() override { return State; };
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
	
	void Click();
	bool GetBlocked() { return bBlocked; }

private:
	bool bBlocked = false;
	FTimerHandle TimerHandle;
	
	UPROPERTY()
	USoundWave* SoundPress;
	UPROPERTY()
	USoundWave* SoundRelease;
	UPROPERTY()
	USoundWave* SoundTick;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
	
	void OnTimer();
	void UpdateState();
};
