// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "AntiExpropriationFieldElement.generated.h"

class UPS_AudioComponent;
class USoundCue;

/*
UENUM()
enum class EAntiExpropriationFieldElementPlayer : uint8
{
	DestroyPlayer          = 0 UMETA(DisplayName = "Destroy: Player"),
	DestroyObject          = 1 UMETA(DisplayName = "Destroy: Object"),
	DestroyPlayerAndObject = 2 UMETA(DisplayName = "Destroy: Player & Object"),
	
	SolverGunSwitcher = 3 UMETA(DisplayName = "Solver Gun Switcher"),
	SolverGunEnabler  = 4 UMETA(DisplayName = "Solver Gun Enabler"),
	SolverGunDisabler = 5 UMETA(DisplayName = "Solver Gun Disabler")
};
*/

UENUM()
enum class EAntiExpropriationFieldElementSolverGunAction : uint8
{
	None    = 0 UMETA(DisplayName = "None"),
	Switch  = 1 UMETA(DisplayName = "Switch"),
	Enable  = 2 UMETA(DisplayName = "Enable"),
	Disable = 3 UMETA(DisplayName = "Disable"),
	Release = 4 UMETA(DisplayName = "Release")
};

UCLASS()
class PORTALSOLVER_DEV_API AAntiExpropriationFieldElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	AAntiExpropriationFieldElement();
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element|General")
	UInstancedStaticMeshComponent* Emmiter;
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element|General")
	UStaticMeshComponent* Field;

	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element|General")
	UPS_AudioComponent* PS_AU_Fizzler;
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element")
	FLinearColor Color = FLinearColor(.34902f, 1.f, 1.f);
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element")
	bool bDestroyObjects = true;
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element")
	bool bKillPlayer = false;
	
	UPROPERTY(EditAnywhere, Category = "Anti Expropriation Field Element")
	EAntiExpropriationFieldElementSolverGunAction SolverGunAction = EAntiExpropriationFieldElementSolverGunAction::Release;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anti Expropriation Field Element", meta = (ExposeOnSpawn = "true", MakeEditWidget = true))
	FVector Corner = FVector(100, 0, 100);
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	virtual void OnConstruction(const FTransform& Transform) override { Corner.Y = 0; Corner.Z = FMath::GridSnap(Corner.Z, 200); Super::OnConstruction(Transform); if(Emmiter && Field) UpdateRegister(0b00000110); }
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	virtual void UpdateRegister(uint8 InIndexAsBit) override;
	virtual void SetState(int8 InState) override { if(State == InState) return; State = InState; UpdateState(); }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

private:
	void UpdateState();
	void HandleDestroyActor(AActor* Actor);
	
	UPROPERTY()
	TArray<AActor*> CachedActors;
	
	UPROPERTY()
	USoundAttenuation* SoundAttenuation;
	
	UPROPERTY()
	USoundCue* SoundCue;
	
	UPROPERTY()
	USoundWave* SoundEnd;
};
