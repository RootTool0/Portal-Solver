// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Components/AudioComponent.h"
#include "PS_AudioComponent.generated.h"

class USoundCue;

// Я сожалею, что прошлый я, дал такое тупое имя этому енуму
UENUM()
enum class EnumPSAudioComponentType : uint8 {
	PSAUT_Master    = 0 UMETA(DisplayName = "PSAUT_Master"),
	PSAUT_Music     = 1 UMETA(DisplayName = "PSAU_Music"),
	PSAUT_SFX       = 2 UMETA(DisplayName = "PSAU_SFX"),
	PSAUT_Dialogue  = 3 UMETA(DisplayName = "PSAU_Dialogue"),
	PSAUT_UI        = 4 UMETA(DisplayName = "PSAU_UI")
};

/*
 * 0 (default) - Master Volume
 * 1 - Music Volume
 * 2 - SFX (Effects) Volume
 * 3 - Dialogue Volume
 * 4 - UI Volume
 */

// TODO PS: Fuck and remove this shit.
// Я сожалею, что прошлый я, дал такое тупое имя этому классу... Но ничего не исправить - слишком много зависимости на один квадратный байт
UCLASS(meta=(BlueprintSpawnableComponent))
class PORTALSOLVER_DEV_API UPS_AudioComponent : public UAudioComponent
{
	GENERATED_BODY()
	
public:
	UPS_AudioComponent();

	void SetAudioType(EnumPSAudioComponentType PSAU_Type) { AudioType = PSAU_Type; }
	EnumPSAudioComponentType GetAudioType() const { return AudioType; }
	
	void SetAudioCoeff(float Coeff) { AudioCoeff = Coeff; }
	float GetAudioCoeff() const { return AudioCoeff; }
	
	void PlaySound(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, bool Loop = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { PlaySoundWaveUniversal(false, SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, Loop, VirtualizationMode); }
	void PlaySoundCue(USoundCue* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { PlaySoundCueUniversal(false, SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, VirtualizationMode); }
	void PlaySoundOnce(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying = false, USoundAttenuation* SoundAttenuation = nullptr, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { if(Sound != SoundToPlay) PlaySoundWaveUniversal(false, SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, false, VirtualizationMode); }
	
	void PlaySound2D(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying = false, bool Loop = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { PlaySoundWaveUniversal(true, SoundToPlay, FVector::ZeroVector, BreakIfAlredyPlaying, nullptr, Loop, VirtualizationMode); }
	void PlaySound2DCue(USoundCue* SoundToPlay, bool BreakIfAlredyPlaying = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { PlaySoundCueUniversal(true, SoundToPlay, FVector::ZeroVector, BreakIfAlredyPlaying, nullptr, VirtualizationMode); }
	void PlaySound2DOnce(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying = false, EVirtualizationMode VirtualizationMode = EVirtualizationMode::Disabled) { if(Sound != SoundToPlay) PlaySoundWaveUniversal(true, SoundToPlay, FVector::ZeroVector, BreakIfAlredyPlaying, nullptr, false, VirtualizationMode); }
	
	void SetLocation(FVector Location) { /* DrawDebugPoint(GetWorld(), Location, 16, FColor::Magenta); */ SetWorldLocation(Location); }
	void SetLocationOnLine(FVector Point1, FVector Point2, FVector TargetPoint) { SetLocation(FMath::ClosestPointOnLine(Point1, Point2, TargetPoint)); }
	void SetLocationOnTriangle(FVector Point1, FVector Point2, FVector Point3, FVector TargetPoint) { SetLocation(FMath::ClosestPointOnTriangleToPoint(TargetPoint, Point1, Point2, Point3)); }
	void SetLocationOnSquare(FVector Point1, FVector Point2, FVector TargetPoint) { SetLocation(FMath::ClosestPointOnLine(FMath::ClosestPointOnLine(Point1, FVector(Point2.X, Point2.Y, Point1.Z), TargetPoint), FMath::ClosestPointOnLine( FVector(Point1.X, Point1.Y, Point2.Z), Point2, TargetPoint), TargetPoint)); }

	void SetLocationAtFPS() { SetLocation(GetFPSLocation()); }
	void SetLocationOnLineAtFPS(FVector Point1, FVector Point2) { SetLocationOnLine(Point1, Point2, GetFPSLocation()); }
	void SetLocationOnTriangleAtFPS(FVector Point1, FVector Point2, FVector Point3) { SetLocationOnTriangle(Point1, Point2, Point3, GetFPSLocation()); }
	void SetLocationOnSquareAtFPS(FVector Point1, FVector Point2) { SetLocationOnSquare(Point1, Point2, GetFPSLocation()); }

	UFUNCTION()
	void StopSound();
	
	virtual void BeginPlay() override;
	// virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void UpdateVolume();
	
	static void UpdateVolumeAll(UWorld* World);
	
private:
	EnumPSAudioComponentType AudioType = EnumPSAudioComponentType::PSAUT_Master;
	float AudioCoeff = 1.f;
	
	float GetVolume() const;
	void PlaySoundWaveUniversal(bool Is2D, USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying, USoundAttenuation* SoundAttenuation, bool Loop, EVirtualizationMode VirtualizationMode);
	void PlaySoundCueUniversal(bool Is2D, USoundCue* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying, USoundAttenuation* SoundAttenuation, EVirtualizationMode VirtualizationMode);
	
	FVector GetFPSLocation();
};
