// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "ModLoader.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Engine/World.h"

void UModLoader::LoadMods()
{
    GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Loading mods..");
    
    
    FString ModsRoot = FPaths::ProjectContentDir() / TEXT("PAKs/");
    if (!FPaths::DirectoryExists(ModsRoot))
    {
        UE_LOG(LogTemp, Warning, TEXT("PAKs folder not found: %s"), *ModsRoot);
    }
    
    TArray<FString> ModFolders;
    IFileManager::Get().IterateDirectory(*ModsRoot, [&ModFolders](const TCHAR* FilenameOrDirectory, bool bIsDirectory)
    {
        if (bIsDirectory)
            ModFolders.Add(FPaths::GetCleanFilename(FilenameOrDirectory));
        return true;
    });
    
    for (const FString& ModFolderName : ModFolders)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, ModFolderName);
        FString FullModPath = ModsRoot / ModFolderName;
        FMod Mod;
        SetupMod(FullModPath, Mod);
        
        for (FModBlueprint& ModBlueprint : Mod.ModBlueprints)
            if (UPackage* LoadedPackage = LoadPackage(nullptr, *ModBlueprint.AssetPath, LOAD_None))
            {
                if (UBlueprint* BP = FindObject<UBlueprint>(LoadedPackage, *FPaths::GetBaseFilename(ModBlueprint.AssetPath)))
                {
                    ModBlueprint.Blueprint = BP;
                    ModBlueprint.GeneratedClass = BP->GeneratedClass;
                    
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Loaded Blueprint: %s from the Mod: %s"), *FPaths::GetBaseFilename(ModBlueprint.AssetPath), *Mod.Name));
                }
            }
        LoadedMods.Add(Mod);
    }
    GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "All Mods loaded!..");
}

AActor* UModLoader::SpawnBPActor(UClass* BPClass, const FTransform& Transform)
{
    if (!BPClass) return nullptr;
    UWorld* World = GEngine->GetWorldFromContextObjectChecked(BPClass);
    return World->SpawnActor<AActor>(BPClass, Transform);
}

AActor* UModLoader::SpawnActorFromModBlueprint(const FString& BlueprintName, const FTransform& Transform)
{/*
    AActor* UModLoader::SpawnActorFromModBlueprint(const FString& BlueprintName, const FTransform& Transform)
    {
        if (!GEngine) return nullptr;

        for (const FMod& Mod : LoadedMods) // перебираем все загруженные моды
        {
            for (const FModBlueprint& ModBP : Mod.ModBlueprints)
            {
                if (FPaths::GetBaseFilename(ModBP.AssetPath) == BlueprintName)
                {
                    UClass* SpawnClass = ModBP.GeneratedClass;
                    if (!SpawnClass)
                    {
                        UE_LOG(LogTemp, Warning, TEXT("GeneratedClass is null for Blueprint: %s"), *BlueprintName);
                        return nullptr;
                    }

                    UWorld* World = GEngine->GetWorldFromContextObjectChecked(this);
                    if (!World) return nullptr;

                    //AActor* Actor = World->SpawnActor<AActor>(SpawnClass, Transform);
                    return Actor;
                }
            }
        }

        //UE_LOG(LogTemp, Warning, TEXT("Blueprint %s not found in any loaded mod"), *BlueprintName);
        return nullptr;
    }*/
    return nullptr;
}

bool UModLoader::CallBlueprintFunction(UObject* BPObject, const FString& FunctionName)
{
    if (!BPObject) return false;

    UFunction* Func = BPObject->FindFunction(FName(*FunctionName));
    if (!Func)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Function %s not found in %s"), *FunctionName, *BPObject->GetName()));
        return false;
    }

    BPObject->ProcessEvent(Func, nullptr);
    return true;
}

void UModLoader::CallBPFunctionInMod(const FMod& Mod, const FString& FunctionName)
{
    for (const FModBlueprint& ModBlueprint : Mod.ModBlueprints)
    {
        if(!ModBlueprint.GeneratedClass) continue;
        
        if(AActor* ActorInstance = SpawnBPActor(ModBlueprint.GeneratedClass, FTransform::Identity))
            CallBlueprintFunction(ActorInstance, FunctionName);
    }
}

void UModLoader::SetupMod(const FString& ModPath, FMod& Mod)
{
    FString ConfigContent;
    if (!FFileHelper::LoadFileToString(ConfigContent, *(ModPath / TEXT("config.txt")))) return;

    TArray<FString> Lines;
    ConfigContent.ParseIntoArrayLines(Lines);
    for (const FString& Line : Lines)
    {
        FString Left, Right;
        if (Line.Split(TEXT("="), &Left, &Right))
        {
                 if(Left == "Name")       Mod.Name = Right;
            else if(Left == "Author")     Mod.Author = Right;
            else if(Left == "Blueprints")
            {
                TArray<FString> BlueprintPaths;
                Right.ParseIntoArray(BlueprintPaths, TEXT(","), true);

                //for (const FString& BlueprintPath : BlueprintPaths)
                    //Mod.ModBlueprints.Add(FModBlueprint(ModPath / BlueprintPath + TEXT(".uasset")));
            }
        }
    }
}
