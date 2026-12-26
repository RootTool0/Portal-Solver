// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "Misc/EnumClassFlags.h"
#include "TriggerElement.generated.h"

class UBoxComponent;

UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ETriggerElementTarget : uint8
{
	None   = 0      UMETA(Hidden),
	Player = 1 << 0 UMETA(DisplayName = "Player"),
	Cubes  = 1 << 1 UMETA(DisplayName = "Cubes")
};
ENUM_CLASS_FLAGS(ETriggerElementTarget);

UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ETriggerElementCondition : uint8
{
    None         = 0      UMETA(Hidden),
	OnOverlapIn  = 1 << 0 UMETA(DisplayName = "On Overlap In"),
	OnOverlapOut = 1 << 1 UMETA(DisplayName = "On Overlap Out")
};
ENUM_CLASS_FLAGS(ETriggerElementCondition);

UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ETriggerElementAction : uint8
{
    None    = 0      UMETA(Hidden),
	Call    = 1 << 0 UMETA(DisplayName = "Call"),
	Destroy = 1 << 1 UMETA(DisplayName = "Kill")
};
ENUM_CLASS_FLAGS(ETriggerElementAction);

UCLASS()
class PORTALSOLVER_DEV_API ATriggerElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	ATriggerElement();
	
	UPROPERTY(EditAnywhere, Category = "Trigger Element|General")
	UBoxComponent* Trigger;
	
#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TObjectPtr<UBillboardComponent> SpriteComponent;
#endif
	
	UPROPERTY(EditAnywhere, Category = "Trigger Element", meta = (Bitmask, BitmaskEnum = "ETriggerElementTarget"))
	uint8 Target = static_cast<uint8>(ETriggerElementTarget::Player);
	
	UPROPERTY(EditAnywhere, Category = "Trigger Element", meta = (Bitmask, BitmaskEnum = "ETriggerElementCondition"))
	uint8 Condition = static_cast<uint8>(ETriggerElementCondition::OnOverlapIn | ETriggerElementCondition::OnOverlapOut);
	
	UPROPERTY(EditAnywhere, Category = "Trigger Element", meta = (Bitmask, BitmaskEnum = "ETriggerElementAction"))
	uint8 Action = static_cast<uint8>(ETriggerElementAction::Call);
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) { HandleOverlap(true, OtherActor); }
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) { HandleOverlap(false, OtherActor); }
	
	virtual void BeginPlay() override;
	
	virtual int8 GetState() override { return State; }
	virtual void SynchronizePropertiesAndRegisters(const bool& bToRegisters) override;

protected:
	void HandleOverlap(bool bOverlapIn, AActor* OtherActor);
};
