// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "Interfaces/HighlightableObjectInterface.h"
#include "PedestalButtonElement.generated.h"

class UStaticMeshComponent;
class UPS_AudioComponent;

UENUM()
enum class EPedestalButtonElementType : uint8
{
	Switch = 0 UMETA(DisplayName = "Switch"),
	Click  = 1 UMETA(DisplayName = "Click"),
	Timer  = 2 UMETA(DisplayName = "Timer"),
	Once   = 3 UMETA(DisplayName = "Once")
};

UCLASS()
class PORTALSOLVER_DEV_API APedestalButtonElement : public ABaseElement, public IHighlightableObjectInterface
{
	GENERATED_BODY()
	
public:	
	APedestalButtonElement();
	
	#define PEDESTAL_BUTTON_ELEMENT_DELAY_TO_AVAILABLE .15f
	#define PEDESTAL_BUTTON_ELEMENT_DELAY_CLICK .80f
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element|General")
	UPS_AudioComponent* PS_AU_Pedestal_Button;
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element")
	EPedestalButtonElementType Type = EPedestalButtonElementType::Click;
	
	UPROPERTY(EditAnywhere, Category = "Pedestal Button Element", meta = (editCondition = "Type == EPedestalButtonElementType::Timer"))
	uint8 TimerSeconds = 1;
	
	virtual bool IsInteractable(bool bIsSolverGun, bool bPlayerDistance, bool bIsFreeze) const override { return bPlayerDistance; }
	virtual void HighlightObject() override   { Root->SetCustomDepthStencilValue(0b00001011); }
	virtual void UnhighlightObject() override { Root->SetCustomDepthStencilValue(0b00000011); }
	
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
	void UpdateStateColor();
};
