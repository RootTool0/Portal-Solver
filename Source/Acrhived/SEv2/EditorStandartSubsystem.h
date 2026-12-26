#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EditorStandartSubsystem.generated.h"

struct FEditorStandartElementConnection;

class AEditorStandartSelector;
class AEditorStandartBlock;

UCLASS()
class PORTALSOLVER_DEV_API UEditorStandartSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	static UEditorStandartSubsystem* Get(const UObject* WorldContextObject);
	void Init();
	
	TMap<FIntVector, AEditorStandartBlock*> Blocks;
	
	UPROPERTY()
	AEditorStandartSelector* EditorStandartSelector;
	
	void Increment();
	void Decrement();
	void Reculling();

	void Build();

	TArray<FEditorStandartElementConnection> EditorStandartElementConnections;
	
private:
	UPROPERTY()
	UWorld* CurrentWorld;
	
	FIntVector GetSelectLocation(bool bIncrement) const;
};
