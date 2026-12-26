// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "ModLoader.generated.h"


// Загруженный блюпринт
struct FModBlueprint
{
	FString AssetPath;
	FString BlueprintName;
	UBlueprint* Blueprint = nullptr;
	UClass* GeneratedClass = nullptr;

	explicit FModBlueprint(FString InAssetPath, FString InBlueprintName) : AssetPath(InAssetPath) {}
};

// Загруженный мод
USTRUCT(BlueprintType)
struct FMod
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString Name = "-";

	UPROPERTY(BlueprintReadOnly)
	FString Author = "-";
	
	TArray<FModBlueprint> ModBlueprints;
};

UCLASS()
class PORTALSOLVER_DEV_API UModLoader : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// Загружает все моды из Content/PAKs/
	UFUNCTION(BlueprintCallable, Category="Mods")
	void LoadMods();

	// Возвращает все загруженные моды
	UFUNCTION(BlueprintCallable, Category="Mods")
	const TArray<FMod>& GetLoadedMods() const { return LoadedMods; }

	// Спавнит блюпринт из мода и возвращает AActor*
	UFUNCTION(BlueprintCallable, Category="Mods")
	AActor* SpawnBPActor(UClass* BPClass, const FTransform& Transform);

	UFUNCTION(BlueprintCallable, Category="Mods")
	AActor* SpawnActorFromModBlueprint(const FString& BlueprintName, const FTransform& Transform);

	// Вызов функции блюпринта по имени
	UFUNCTION(BlueprintCallable, Category="Mods")
	bool CallBlueprintFunction(UObject* BPObject, const FString& FunctionName);

	// Вызов функции для всех блюпринтов мода
	UFUNCTION(BlueprintCallable, Category="Mods")
	void CallBPFunctionInMod(const FMod& Mod, const FString& FunctionName);

private:
	TArray<FMod> LoadedMods;

	// Чтение config.txt мода
	void SetupMod(const FString& ModPath, FMod& Mod);
};