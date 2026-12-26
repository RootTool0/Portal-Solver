#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "KismetPortalSolverLibrary.generated.h"

class ALaserTxElement;

UCLASS()
class PORTALSOLVER_DEV_API UKismetPortalSolverLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "GameJolt")
	static void SetGameJoltTrophie(int32 TrophieID, bool bIsAdd = true);
	
	UFUNCTION(BlueprintPure, Category = "Element", meta = (DisplayName = "And State", CompactNodeTitle = "&", Keywords = "and state element", CommutativeAssociatedPins = "A,B"))
	static uint8 AndState(const uint8 A, const uint8 B);
	
	UFUNCTION(BlueprintPure, Category = "Element", meta = (DisplayName = "Or State", CompactNodeTitle = "|", Keywords = "or state element", CommutativeAssociatedPins = "A,B"))
	static uint8 OrState(const uint8 A, const uint8 B);
	
	UFUNCTION(BlueprintPure, Category = "Element", meta = (DisplayName = "Not State", CompactNodeTitle = "~", Keywords = "not state element"))
	static uint8 NotState(const uint8 A);
	
	UFUNCTION(BlueprintCallable, Category = "Element")
	static void SetLaserTxElementRandomColor(ALaserTxElement* LaserTxElement);
};
