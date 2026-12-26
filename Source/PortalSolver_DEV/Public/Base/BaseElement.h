// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nagato/NagatoAliases.h"
#include "BaseElement.generated.h"

enum class EPortalSolverClass : uint8;

DECLARE_MULTICAST_DELEGATE_OneParam(FElementChanged, int8 /* State */);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FK2_ElementChanged, uint8, State);

UCLASS()
class PORTALSOLVER_DEV_API ABaseElement : public AActor
{
	GENERATED_BODY()
	
public:
	ABaseElement();
	
	virtual void BeginPlay() override;
	
	// C++
	FElementChanged OnElementChanged;
	
	UPROPERTY(EditAnywhere, Category = "Base Element")
	int8 State = 0;
	
	UPROPERTY(EditAnywhere, Category = "Base Element")
	uint32 Registers[8];
	
	virtual void SetState(int8 InState) {};
	virtual int8 GetState() { return State; };
	
	// virtual void UpdateState() {}
	virtual void UpdateRegister(uint8 InIndexAsBit) {} // 8 regiters = 8 bits
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) {} // true = Properties -> Registers, false = Registers -> Properties
	
	virtual void OnConstruction(const FTransform& Transform) override { Super::OnConstruction(Transform); SynchronizePropertiesAndRegisters(true); }
	
#if WITH_EDITOR
	UFUNCTION(CallInEditor, Category = "Base Element", DisplayName="Update Registers")
	void EditorUpdateRegisters() { SynchronizePropertiesAndRegisters(true); UpdateRegister(0b11111111); }
#endif
	
	// Blueprint
	UPROPERTY(BlueprintAssignable, Category = "Base Element", meta = (DisplayName = "On Element Changed"))
	FK2_ElementChanged K2_OnElementChanged;
	
	UFUNCTION(BlueprintCallable, meta = (DisplayName = "Set State"))
	void K2_SetState(uint8 InState) { SetState(static_cast<int8>(InState)); }
	
	UFUNCTION(BlueprintPure, meta = (DisplayName = "Get State"))
	uint8 K2_GetState() { return static_cast<uint8>(State); }
	
	// Nagato
	FNagatoGUID NagatoGUID;
	
	// PSE
	uint64 PseCallback;
	EPortalSolverClass PseClass;
};
