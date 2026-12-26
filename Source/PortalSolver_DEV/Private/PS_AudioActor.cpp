// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "PS_AudioActor.h"

#include "PS_AudioComponent.h"
#include "Components/BillboardComponent.h"

APS_AudioActor::APS_AudioActor()
{
 	PrimaryActorTick.bCanEverTick = false;

	PS_AudioComponent = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AudioComponent"));
	SetRootComponent(PS_AudioComponent);

	/*
#if WITH_EDITORONLY_DATA
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
	SpriteComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Engine/EditorResources/AudioIcons/S_AudioComponent"));
	if (IconTexture.Succeeded())
	{
		SpriteComponent->SetSprite(IconTexture.Object);
		SpriteComponent->bIsScreenSizeScaled = true;
	}
#endif
	*/
}

void APS_AudioActor::BeginPlay()
{
	Super::BeginPlay();
	PS_AudioComponent->SetAudioType(AudioComponentType);
	PS_AudioComponent->SetAudioCoeff(AudioCoeff);
}

void APS_AudioActor::SetAudioType(EnumPSAudioComponentType PSAU_Type)
{
	PS_AudioComponent->SetAudioType(PSAU_Type);
}

EnumPSAudioComponentType APS_AudioActor::GetAudioType() const
{
	return (EnumPSAudioComponentType)PS_AudioComponent->GetAudioType();
}

void APS_AudioActor::SetAudioCoeff(float Coeff)
{
	PS_AudioComponent->SetAudioCoeff(Coeff);
}

float APS_AudioActor::GetAudioCoeff() const
{
	return PS_AudioComponent->GetAudioCoeff();
}

// 3D //
void APS_AudioActor::PlaySound(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying,
	USoundAttenuation* SoundAttenuation, bool Loop, EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySound(SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, Loop, VirtualizationMode);
}

void APS_AudioActor::PlaySoundCue(USoundCue* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying,
	USoundAttenuation* SoundAttenuation, EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySoundCue(SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, VirtualizationMode);
}

void APS_AudioActor::PlaySoundOnce(USoundWave* SoundToPlay, FVector Location, bool BreakIfAlredyPlaying,
	USoundAttenuation* SoundAttenuation, EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySoundOnce(SoundToPlay, Location, BreakIfAlredyPlaying, SoundAttenuation, VirtualizationMode);
}

// 2D //
void APS_AudioActor::PlaySound2D(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying, bool Loop,
	EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySound2D(SoundToPlay, BreakIfAlredyPlaying, Loop, VirtualizationMode);
}

void APS_AudioActor::PlaySound2DCue(USoundCue* SoundToPlay, bool BreakIfAlredyPlaying,
	EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySound2DCue(SoundToPlay, BreakIfAlredyPlaying, VirtualizationMode);
}

void APS_AudioActor::PlaySound2DOnce(USoundWave* SoundToPlay, bool BreakIfAlredyPlaying,
	EVirtualizationMode VirtualizationMode)
{
	PS_AudioComponent->PlaySound2DOnce(SoundToPlay, BreakIfAlredyPlaying, VirtualizationMode);
}

// Location //
void APS_AudioActor::SetLocation(FVector Location)
{
	PS_AudioComponent->SetLocation(Location);
}

void APS_AudioActor::SetLocationOnLine(FVector Point1, FVector Point2, FVector TargetPoint)
{
	PS_AudioComponent->SetLocationOnLine(Point1, Point2, TargetPoint);
}

void APS_AudioActor::SetLocationOnTriangle(FVector Point1, FVector Point2, FVector Point3, FVector TargetPoint)
{
	PS_AudioComponent->SetLocationOnTriangle(Point1, Point2, Point3, TargetPoint);
}

void APS_AudioActor::SetLocationOnSquare(FVector Point1, FVector Point2, FVector TargetPoint)
{
	PS_AudioComponent->SetLocationOnSquare(Point1, Point2, TargetPoint);
}

// Location At FPS //
void APS_AudioActor::SetLocationAtFPS()
{
	PS_AudioComponent->SetLocationAtFPS();
}

void APS_AudioActor::SetLocationOnLineAtFPS(FVector Point1, FVector Point2)
{
	PS_AudioComponent->SetLocationOnLineAtFPS(Point1, Point2);
}

void APS_AudioActor::SetLocationOnTriangleAtFPS(FVector Point1, FVector Point2, FVector Point3)
{
	PS_AudioComponent->SetLocationOnTriangleAtFPS(Point1, Point2, Point3);
}

void APS_AudioActor::SetLocationOnSquareAtFPS(FVector Point1, FVector Point2)
{
	PS_AudioComponent->SetLocationOnSquareAtFPS(Point1, Point2);
}

void APS_AudioActor::StopSound()
{
	PS_AudioComponent->StopSound();
}

