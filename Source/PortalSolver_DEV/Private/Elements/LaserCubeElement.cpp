// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LaserCubeElement.h"
#include "PortalSolverUtilities.h"
#include "NiagaraComponent.h"
#include "PS_AudioComponent.h"
#include "NiagaraSystem.h"
#include "PortalSolverTemplates.h"
#include "Sound/SoundCue.h"
#include "Statics/LaserElementStatics.h"
#include "Elements/LaserTxElement.h"
#include "Elements/LaserRelayElement.h"

FORCEINLINE bool UpdateSmoothValueMinCheck(float& Current, bool bDirection, float Min, float Max, float Speed)
{
	if (FMath::IsNearlyEqual(Current, bDirection ? Max : Min)) return bDirection;
	Current = FMath::Clamp(Current + (bDirection ? Speed : -Speed), Min, Max);
	return true;
}

ALaserCubeElement::ALaserCubeElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube"));
	SetRootComponent(Root);
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserCube/SM_LaserCube.SM_LaserCube"));
	Root->SetRenderCustomDepth(true);
	// 0 - Time
	// 1 - Direction
	// 2 - Alpha
	
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(Root);
	NiagaraComponent->SetAsset(PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/LaserBeam/N_Laser.N_Laser"));
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
	
	PS_AU_LaserBeam = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_LaserBeam"));
	PS_AU_LaserImpact = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_LaserImpact"));
	PS_AU_Cube = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Cube"));
	
	PS_AU_LaserBeam->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_LaserImpact->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_Cube->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	SoundAttenuationLaserBeam = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/SA_LaserBeam.SA_LaserBeam");
	SoundCueLaserBeam         = PortalSolverTemplates::LoadAsset<USoundCue>(        L"/Game/SFX/Lasers/SC_LaserBeam.SC_LaserBeam");
	SoundWaveLaserBeamImpact  = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/SW_LaserBeam_Impact.SW_LaserBeam_Impact");
}

void ALaserCubeElement::BeginPlay()
{
	Super::BeginPlay();
	
    FCubeElementStatics::BindInterface(TScriptInterface<ICubeElementInterface>(this));
	OnActorHit.AddDynamic(this, &ALaserCubeElement::ActorHit);
	
	FLaserElementStatics::RegisterLaserElement(this);
	
	UnhighlightObject();
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
}

void ALaserCubeElement::TickLaser(float DeltaTime)
{
	if(UpdateSmoothValueMinCheck(CurrentSpeed, State != 0, 0.f, 1.0f, 2.f))
		Root->SetCustomPrimitiveDataFloat(0, CurrentAngle += CurrentSpeed * DeltaTime);
	
	if(State == LastState)
	{
		State = 0;
		LaserColor = ELaserColor::Black;
		bWasHit = false;
		// LastLaserElementInterface = nullptr;
		return;
	}
	
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, State != 0);
	
	if(State == 0)
	{
		PS_AU_LaserBeam->StopSound();
		PS_AU_LaserImpact->StopSound();
	}
	
	LastState = State;
}

void ALaserCubeElement::OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection)
{
	const ELaserColor NewColor = InLaserColor | LaserColor;
	if(NewColor == LaserColor) return;
	
	// const bool bWasHit = State != 0;
	LaserColor = NewColor;
	State = 1;
	NiagaraComponent->SetColorParameter(L"Color", FLaserElementStatics::ToLinearColor(LaserColor));
	
	const FVector Direction = GetActorForwardVector();
	const FVector Start = GetActorLocation();
	const FVector End = Start + Direction * LASER_ELEMENT_INTERFACE_MAX_LASER_DISTANCE;
	
	TArray<FHitResult> Hits;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	
	PS_AU_LaserBeam->PlaySoundCue(SoundCueLaserBeam, Start, true, SoundAttenuationLaserBeam);
	if(GetWorld()->LineTraceMultiByChannel(Hits, Start, End, ECC_GameTraceChannel3, Params))
	{
		for(const FHitResult& Hit : Hits)
		{
			AActor* Actor = Hit.GetActor();
			
			if(ALaserRelayElement* LaserRelayElement = Cast<ALaserRelayElement>(Actor))
			{
				LaserRelayElement->OnLaserHit(LaserColor, Hit.ImpactPoint, Direction);
				continue;
			}
			
			if(bWasHit)
			{
				if(ILaserElementInterface* LaserElementInterface = Cast<ILaserElementInterface>(Actor))
				{
					// Laser Circular fix
					if(ALaserCubeElement* LaserCubeElement = Cast<ALaserCubeElement>(Actor))
						if(LaserCubeElement->GetLaserColor() == LaserColor)
							return;
					
					LaserElementInterface->OnLaserHit(LaserColor, Hit.ImpactPoint, Direction);
				}
				return;
			}
			
			bWasHit = true;
			if(ILaserElementInterface* LaserElementInterface = Cast<ILaserElementInterface>(Actor))
				LaserElementInterface->OnLaserHit(LaserColor, Hit.ImpactPoint, Direction);
			
			const bool bNeedImpactSound = Actor->IsA<ALaserTxElement>();
			
			NiagaraComponent->SetBoolParameter(L"bImpactEnabled", bNeedImpactSound);
			NiagaraComponent->SetVectorParameter(L"BeamEndPoint", Hit.ImpactPoint);
			NiagaraComponent->SetVectorParameter(L"ImpactNormal", Hit.ImpactNormal);
			
			PS_AU_LaserBeam->SetLocationOnLineAtFPS(Start, Hit.ImpactPoint);
			if(bNeedImpactSound)
			{
				PS_AU_LaserImpact->PlaySound(SoundWaveLaserBeamImpact, Hit.ImpactPoint, true, SoundAttenuationLaserBeam);
				PS_AU_LaserImpact->SetLocation(Hit.ImpactPoint);
			}
			else
				PS_AU_LaserImpact->StopSound();
			
			return;
		}
	}
	
	NiagaraComponent->SetBoolParameter(L"bImpactEnabled", false);
	NiagaraComponent->SetVectorParameter(L"BeamEndPoint", End);
	PS_AU_LaserBeam->SetLocationOnLineAtFPS(Start, End);
}
