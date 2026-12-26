// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "PortalSolverMacros.h"
#include "Base/BaseElement.h"
#include "CubeDropperElement.generated.h"

class ICubeElementInterface;
class UPS_AudioComponent;
class UBoxComponent;

UENUM()
enum class ECubeDropperElementType : uint8
{
	WeightCube = 0 UMETA(DisplayName = "Weight Cube"),
	LaserCube  = 1 UMETA(DisplayName = "Laser Cube")
};

UCLASS()
class PORTALSOLVER_DEV_API ACubeDropperElement : public ABaseElement
{
	GENERATED_BODY()
	
public:	
	ACubeDropperElement();

	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	USkeletalMeshComponent* Root;

	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	UStaticMeshComponent* CollisionRoot;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	UStaticMeshComponent* CollisionUp;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	UStaticMeshComponent* CollisionDown;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	UBoxComponent* Trigger;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element|General")
	UPS_AudioComponent* PS_AU_CubeDropper;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	FLinearColor ColorActivated = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	FLinearColor ColorDeactivated = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	ECubeDropperElementType CubeType = ECubeDropperElementType::WeightCube;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	bool bRespawnCube = true;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	bool bDropCubeOnStart = false;
	
	UPROPERTY(EditAnywhere, Category = "Cube Dropper Element")
	AActor* BindedActorCube;
	
	virtual void BeginPlay() override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override;
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;
	
	void OnBindedCubeDestroyed();

private:
	bool bTriggered = true;
	bool bNeedRespawn = false;
	
	TScriptInterface<ICubeElementInterface> BindedCube = nullptr;
	TScriptInterface<ICubeElementInterface> CubeInDroppper = nullptr;
	
	UPROPERTY()
	USoundWave* SoundOpen;
	UPROPERTY()
	USoundWave* SoundClose;
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	AActor* SpawnCube(int32 ZOffset = 100);
	void SetCubeDropperDoorState(bool bToOpen, TFunction<void()> Callback);
};
