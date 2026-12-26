// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "PS_AudioComponent.h"

#include "Settings/PortalSolverSettings.h"
#include "Components/AudioComponent.h"
#include "GameCore/PortalSolver.h"
#include "Base/BaseCharacter.h"
#include "EngineUtils.h"
#include "Sound/SoundCue.h"

UPS_AudioComponent::UPS_AudioComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
#if WITH_EDITOR
	bVisualizeComponent = false;
#endif
	
	bShouldRemainActiveIfDropped = true;
	bAutoDestroy = false;
	bAllowSpatialization = true;
}

void UPS_AudioComponent::BeginPlay()
{
	Super::BeginPlay();

	OnAudioFinished.AddDynamic(this, &UPS_AudioComponent::StopSound);
	SetComponentTickEnabled(false);
	UpdateVolume();
}

void UPS_AudioComponent::UpdateVolume()
{
	SetVolumeMultiplier(GetVolume());
}

void UPS_AudioComponent::UpdateVolumeAll(UWorld* World)
{
	for (TActorIterator<AActor> ActorIt(World); ActorIt; ++ActorIt)
	{
		if(AActor* Actor = *ActorIt)
			for(UActorComponent* ActorComponent : Actor->GetComponents())
				if(UPS_AudioComponent* PS_AudioComponent = Cast<UPS_AudioComponent>(ActorComponent))
					PS_AudioComponent->UpdateVolume();
	}
}

/*
void UPS_AudioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                       FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	SetVolumeMultiplier(GetVolume());
}
*/

float UPS_AudioComponent::GetVolume() const
{
	float Result = AudioCoeff * FPortalSolverSettings::Volume_Master;
	
	switch(AudioType)
	{
	default: break;
	case EnumPSAudioComponentType::PSAUT_Music:    Result *= FPortalSolverSettings::Volume_Music; break;
	case EnumPSAudioComponentType::PSAUT_SFX:      Result *= FPortalSolverSettings::Volume_SFX; break;
	case EnumPSAudioComponentType::PSAUT_Dialogue: Result *= FPortalSolverSettings::Volume_Dialogue; break;
	case EnumPSAudioComponentType::PSAUT_UI:       Result *= FPortalSolverSettings::Volume_UI; break;
	}
	
	return Result;
}

void UPS_AudioComponent::PlaySoundWaveUniversal(bool Is2D, USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying, USoundAttenuation* SoundAttenuation, bool Loop, EVirtualizationMode VirtualizationMode)
{
	if (!SoundToPlay) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No SoundToPlay !"); return; }
	SetLocation(Location);
	if(BreakIfAlredyPlaying && IsPlaying()) return;
	
	SoundToPlay->VirtualizationMode = VirtualizationMode;
	
	AttenuationSettings = SoundAttenuation;
	bAllowSpatialization = !Is2D;
	SoundToPlay->bLooping = Loop;
	SetVolumeMultiplier(GetVolume());
	
	SetSound(SoundToPlay);
	Play();
	
	SetComponentTickEnabled(true);
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(L"Now Playing: %s", *Sound->GetName()));
}

void UPS_AudioComponent::PlaySoundCueUniversal(bool Is2D, USoundCue* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying, USoundAttenuation* SoundAttenuation, EVirtualizationMode VirtualizationMode)
{
	if (!SoundToPlay) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "No SoundToPlay !"); return; }
	SetLocation(Location);
	if(BreakIfAlredyPlaying && IsPlaying()) return;
	
	SoundToPlay->VirtualizationMode = VirtualizationMode;
	
	AttenuationSettings = SoundAttenuation;
	bAllowSpatialization = !Is2D;
	SetVolumeMultiplier(GetVolume());
	
	SetSound(SoundToPlay);
	Play();
	
	SetComponentTickEnabled(true);
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(L"Now Playing: %s", *Sound->GetName()));
}

void UPS_AudioComponent::StopSound()
{
	Stop();
	Sound = nullptr;
	SetComponentTickEnabled(false);
}

FVector UPS_AudioComponent::GetFPSLocation()
{
	if(ABaseCharacter* BaseCharacter = UPortalSolver::BaseCharacter.Get())
		return BaseCharacter->GetActorLocation();
	return FVector::ZeroVector;
}
