// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

namespace PortalSolverTemplates
{
	template<typename T>
	T* LoadAsset(const TCHAR* InPath)
	{
		if(UObject* LoadedObject = StaticLoadObject(T::StaticClass(), nullptr, InPath))
			return Cast<T>(LoadedObject);
		
		UE_LOG(LogTemp, Warning, TEXT("[PortalSolverTemplates] Can't load asset from: %s"), InPath);
		
		#if WITH_EDITOR
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Magenta, FString::Printf(TEXT("Can't load asset from: %s"), InPath));
		#endif
		
		return nullptr;
	}
	
	template<typename T>
	void LoadAssets(TArray<T*>& OutArray, std::initializer_list<const TCHAR*> InPaths)
	{
		OutArray.Reset(InPaths.size());
		for(const TCHAR* Path : InPaths)
			OutArray.Add(LoadAsset<T>(Path));
	}
	
	template<typename T>
	TSubclassOf<T> LoadClass(const TCHAR* InPath)
	{
		return TSubclassOf<T>(StaticLoadClass(T::StaticClass(), nullptr, InPath));
	}
	
	template<typename T>
	FORCEINLINE TScriptInterface<T> GetInterfaceFromActor(AActor* InActor)
	{
		return InActor && InActor->GetClass()->ImplementsInterface(T::UClassType::StaticClass()) ? TScriptInterface<T>(InActor) : nullptr;
	}
	
	template<typename T>
	FORCEINLINE bool GetInterfaceFromActor(TScriptInterface<T>& OutScriptInteface, AActor* InActor)
	{
		return static_cast<bool>(OutScriptInteface = GetInterfaceFromActor<T>(InActor));
	}
	
	template<typename T>
	FORCEINLINE const T GetRandomElementFromArray(const TArray<T>& InArray)
	{
		return InArray.IsEmpty() ? nullptr : InArray[FMath::RandRange(0, InArray.Num() - 1)];
	}
}
