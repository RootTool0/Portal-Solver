// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/BaseElement.h"
#include "HintElement.generated.h"

class ASingleplayerCharacter;
struct FUserInterfaceStatics;
class UBoxComponent;

UENUM()
enum class EHintElementTarget : uint8
{
	Objects  UMETA(DisplayName = "Only Objects"),
	Player   UMETA(DisplayName = "Only Player"),
	Both     UMETA(DisplayName = "Only Objects & Player"),
	Anything UMETA(DisplayName = "Anything")
};

UENUM()
enum class EHintElementTargetObject : uint8
{
	WeightCube UMETA(DisplayName = "Weight Cube"),
	LaserCube  UMETA(DisplayName = "Laser Cube"),
	Anything   UMETA(DisplayName = "Anything"),
};

UCLASS()
class PORTALSOLVER_DEV_API AHintElement : public ABaseElement
{
	GENERATED_BODY()
	
public:
	AHintElement();

#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TObjectPtr<UBillboardComponent> SpriteComponent;
#endif
	
	UPROPERTY(EditAnywhere, Category = "Hint Element|General")
	UBoxComponent* Trigger;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element")
	EHintElementTarget Target = EHintElementTarget::Objects;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta=(EditCondition = "OnlyType == EHintOnlyType::HOT_Objects || OnlyType == EHintOnlyType::HOT_Both"))
	EHintElementTargetObject TargetObject = EHintElementTargetObject::LaserCube;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (ToolTip = "Supports loc_stringtable.csv"))
	FString HintTitle = "";
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (ToolTip = "Supports loc_stringtable.csv"))
	FString HintText = "";
	
	UPROPERTY(EditAnywhere, Category = "Hint Element")
	UTexture2D* HintTexture;

	UPROPERTY(EditAnywhere, Category = "Hint Element", meta=(EditCondition = "OnlyType == EHintOnlyType::HOT_Player || OnlyType == EHintOnlyType::HOT_Both"))
	bool bSolverHandRequired = false;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (ToolTip = "Trigger will work as long, as player inside it"))
	bool bOnlyPresence = false;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element")
	bool bHintCustomColor = false;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (ToolTip = "How much time hint will be on screen", EditCondition = "!bOnlyPresence"))
	float HintTimer = 3;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (EditCondition = "bHintCustomColor"))
	FLinearColor HintColor = FLinearColor::White;
	
	UPROPERTY(EditAnywhere, Category = "Hint Element", meta = (ToolTip = "Destroys itself after the hint is successfully displayed"))
	bool bDoOnce = false;
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) { HandleActor(true, OtherActor); }
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) { HandleActor(false, OtherActor); }
	
	virtual void BeginPlay() override;

private:
	bool bBlocked = false;
	bool bTriggerOverlapIn = false;
	
	bool bPlayerInTrigger = false;
	bool bWeightCubeInTrigger = false;
	bool bLaserCubeInTrigger = false;
	
	uint8 Changed = 255;
	// Сорри, что тогда я не прописал условия для всех GrabbableObjectClass - Романов из 28.06.2025 (0:21)
	
	void HandleActor(bool bOverlapIn, AActor* OtherActor);
	void UpdateTrigger();
	
	void CallPresenceIn();
	void CallPresenceOut();
	void CallHint();
};
