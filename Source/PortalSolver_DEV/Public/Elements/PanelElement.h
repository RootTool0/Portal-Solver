// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "PanelElement.generated.h"

UENUM()
enum class EPanelElementAnimation : uint8
{
	None       = 0 UMETA(DisplayName = "None"),
	
	Front      = 1 UMETA(DisplayName = "Front"),
	FrontFront = 2 UMETA(DisplayName = "Front Front"),
	FrontBack  = 3 UMETA(DisplayName = "Front Back"),
	
	Up         = 4 UMETA(DisplayName = "Up"),
	UpFront    = 5 UMETA(DisplayName = "Up Front"),
	UpBack     = 6 UMETA(DisplayName = "Up Back")
};

class UPS_AudioComponent;

UCLASS()
class PORTALSOLVER_DEV_API APanelElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	APanelElement();
	
	#define PANEL_ELEMENT_SPEED 1.71
	
	UPROPERTY(EditAnywhere, Category = "Panel Element|General")
	USkeletalMeshComponent* Panel;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element|General")
	UStaticMeshComponent* PanelCollision;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element|General")
	UPS_AudioComponent* PS_AU_Panel;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element")
	EPanelElementAnimation Animation;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Panel Element")
	UMaterialInterface* SurfaceMaterial;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override { Super::BeginPlay(); UpdateState(); }
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override { if(State == InState) return; State = InState; UpdateState(); }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
	
	/*
	UFUNCTION(BlueprintCallable)
	void SetState(bool bNewState, EPanelAnimationType NewPanelAnimationType);
	*/

private:
	void UpdateState();
	void UpdateStateColor();
	
	UPROPERTY()
	UAnimSequence* CachedAnimation;
	UPROPERTY()
	USoundWave* SoundOpen;
	UPROPERTY()
	USoundWave* SoundClose;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
};
