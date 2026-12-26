// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "LampElement.generated.h"

class UStaticMeshComponent;

UCLASS()
class PORTALSOLVER_DEV_API ALampElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	ALampElement();
	
	UPROPERTY(EditAnywhere, Category = "Lamp Element|General")
	UStaticMeshComponent* Root;
	
	UPROPERTY(EditAnywhere, Category = "Lamp Element")
	FLinearColor ColorActivated = FLinearColor(0.886481, 0.859375, 1, 1);
	
	UPROPERTY(EditAnywhere, Category = "Lamp Element")
	FLinearColor ColorDeactivated = FLinearColor(0, 0, 0, 1);
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override { if((InIndexAsBit & 0b00000011) != 0) Update(); }
	virtual void SetState(int8 InState) override { if(InState == State) return; State = InState; Update(); }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	void Update();
};
