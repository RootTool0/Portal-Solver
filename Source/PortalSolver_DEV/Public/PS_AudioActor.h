// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PS_AudioActor.generated.h"

class UPS_AudioComponent;

// TODO PS: Fuck and remove this shit.
// Я сожалею, что прошлый я, дал такое тупое имя этому классу... Но ничего не исправить - слишком много зависимости на один квадратный байт
UCLASS()
class PORTALSOLVER_DEV_API APS_AudioActor : public AActor
{
	GENERATED_BODY()
	
public:	
	APS_AudioActor();

#if WITH_EDITORONLY_DATA
	UPROPERTY()
	TObjectPtr<UBillboardComponent> SpriteComponent;
#endif
	
	UPROPERTY(EditAnywhere, Category = "Portal Solver Audio Actor")
	EnumPSAudioComponentType AudioComponentType;

	UPROPERTY(EditAnywhere, Category = "Portal Solver Audio Actor")
	float AudioCoeff = 1.f;

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetAudioType(EnumPSAudioComponentType PSAU_Type);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	EnumPSAudioComponentType GetAudioType() const;

	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetAudioCoeff(float Coeff);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	float GetAudioCoeff() const;

	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySound(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, bool Loop = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySoundCue(USoundCue* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySoundOnce(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySound2D(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying = false, bool Loop = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySound2DCue(USoundCue* SoundToPlay, bool BreakIfAlredyPlaying = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void PlaySound2DOnce(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled);
	
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocation(FVector Location);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnLine(FVector Point1, FVector Point2, FVector TargetPoint);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnTriangle(FVector Point1, FVector Point2, FVector Point3, FVector TargetPoint);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnSquare(FVector Point1, FVector Point2, FVector TargetPoint);

	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationAtFPS();
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnLineAtFPS(FVector Point1, FVector Point2);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnTriangleAtFPS(FVector Point1, FVector Point2, FVector Point3);
	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void SetLocationOnSquareAtFPS(FVector Point1, FVector Point2);

	UFUNCTION(BlueprintCallable, Category="Portal Solver Audio Actor")
	void StopSound();
	
	UPROPERTY(EditAnywhere)
	UPS_AudioComponent* PS_AudioComponent;
};
