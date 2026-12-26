#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/LevelStreamingDynamic.h"
#include "LevelTransitionSubsystem.generated.h"

class UUserInterfaceSubsystem;

UENUM()
enum class EnumPSAlphaLevelName : uint8 {
	PSALN_alp1 = 1 UMETA(DisplayName = "Alpha: Intro"),
	PSALN_alp2 = 2 UMETA(DisplayName = "Alpha: Timer"),
	PSALN_alp3 = 3 UMETA(DisplayName = "Alpha: Chain"),
	PSALN_alp4 = 4 UMETA(DisplayName = "Alpha: Dual"),
	PSALN_alp5 = 5 UMETA(DisplayName = "Alpha: Final"),
	PSALN_end = 6 UMETA(DisplayName = "Alpha: Main Menu")
};

const FString AlphaLevelNames[6] = {
	L"sp_alp1_intro",
	L"sp_alp2_timer",
	L"sp_alp3_chain",
	L"sp_alp4_dual",
	L"sp_alp5_final",
	L"Main_Menu"
};

UCLASS()
class PORTALSOLVER_DEV_API ULevelStreamSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	static ULevelStreamSubsystem* Get(const UObject* WorldContextObject);
	
	/** Инициализация подсистемы и проверка уровня */
	void InitFPS();

	/** Начало загрузки уровня через "безопасный" переход */
	UFUNCTION(BlueprintCallable)
	void AsyncStartLevel(FString LevelName);
	void AsyncStartLevel(EnumPSAlphaLevelName PSALN) { AsyncStartLevel(GetAlphaLevelName(PSALN)); };

	/** Плавная загрузка нового уровня */
	UFUNCTION(BlueprintCallable)
	void AsyncLoadLevel(FString LevelName);
	void AsyncLoadLevel(EnumPSAlphaLevelName PSALN) { AsyncLoadLevel(GetAlphaLevelName(PSALN)); };
	
	/** Рестарт текущего уровня (с Fade) */
	UFUNCTION(BlueprintCallable)
	void AsyncRestartLevel();

	/** Выгрузка уровня (ручная) */
	UFUNCTION(BlueprintCallable)
	void AsyncUnloadLevel();

	/*
	/** Перемещение объекта в PersistentLevel (если создан в стриминговом) #1#
	void MoveActorToPersistentLevel(AActor* ActorToMove);
	*/

	/** Утилита: получить загруженный уровень */
	ULevel* GetLoadedLevel() const { return CurrentStreamingLevel ? CurrentStreamingLevel->GetLoadedLevel() : nullptr; }

private:
	UPROPERTY()
	UUserInterfaceSubsystem* UserInterfaceSubsystem;

	/** Текущее имя уровня */
	FString CurrentLevel;

	/** Стриминговый уровень */
	UPROPERTY()
	ULevelStreamingDynamic* CurrentStreamingLevel;

	/** Флаги завершения таймера и загрузки */
	bool bTimerReady = false;
	bool bLevelReady = false;

	// ====================
	// Служебные функции
	// ====================

	/** Обработка события загрузки */
	UFUNCTION()
	void OnLevelLoaded() { bLevelReady = true; ShowLoadedLevel(); }

	/** Отработка пред-появления UI */
	//UFUNCTION()
	//void PreFadeToShowUI(bool State);

	/** Fade завершён → показать UI */
	//UFUNCTION()
	//void FadeToShowUI(bool State);

	/** Fade завершён → скрыть UI и активировать уровень */
	//UFUNCTION()
	//void FadeToHideUI(bool State);

	/** Показать загруженный уровень */
	void ShowLoadedLevel();

	/** Выгрузка старых уровней */
	void UnloadPreviousLevel();

	/** Асинхронная загрузка текущего уровня */
	void LoadLevel();

	void MoveFPSToElevator();

	/** Fade-завершение → рестарт уровня */
	//UFUNCTION()
	//void FadeToRestartLevel(bool State);

	FString GetAlphaLevelName(EnumPSAlphaLevelName PSALN) { return AlphaLevelNames[(uint8_t)PSALN-1]; }
};
