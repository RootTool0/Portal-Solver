// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LaserTxElement.h"

#include "NiagaraComponent.h"
#include "PS_AudioComponent.h"
#include "NiagaraSystem.h"
#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "RegisterUtilities.h"
#include "Sound/SoundCue.h"
#include "Statics/LaserElementStatics.h"
#include "Elements/LaserRelayElement.h"

ALaserTxElement::ALaserTxElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	Root->SetRenderCustomDepth(true);
	Root->SetCustomDepthStencilValue(0b00000011);

	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(Root);
	
	PS_AU_LaserBeam = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_LaserBeam"));
	PS_AU_LaserImpact = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_LaserImpact"));
	PS_AU_ActivateDeactivate = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_ActivateDeactivate"));
	
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
	
	PS_AU_LaserBeam->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_LaserImpact->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_ActivateDeactivate->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	SoundAttenuationRXActivateDeactivate = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/RX/SA_RX_ActivateDeactivate");
	SoundWaveRXActivate                  = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/RX/SW_RX_Activate.SW_RX_Activate");
	SoundWaveRXDeactivate                = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/RX/SW_RX_Deactivate.SW_RX_Deactivate");
	
	SoundAttenuationLaserBeam = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/SA_LaserBeam.SA_LaserBeam");
	SoundCueLaserBeam         = PortalSolverTemplates::LoadAsset<USoundCue>(        L"/Game/SFX/Lasers/SC_LaserBeam.SC_LaserBeam");
	SoundWaveLaserBeamImpact  = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/SW_LaserBeam_Impact.SW_LaserBeam_Impact");
	
	NiagaraComponent->SetAsset(PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/LaserBeam/N_Laser.N_Laser"));
}

void ALaserTxElement::BeginPlay()
{
	Super::BeginPlay();

	FLaserElementStatics::RegisterLaserElement(this);
	
	Update();
}

void ALaserTxElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		bool bShiftedBit = RegisterUtilities::GetBit(Registers[0], 0);
		NiagaraComponent->SetRelativeLocation(FVector(40.f, 0.f, bShiftedBit ? -21.6667f : 0.f));
		Root->SetCustomPrimitiveDataFloat(8, bShiftedBit ? 21.6667f : 0.f);
		Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(bShiftedBit ? L"/Game/Objects/Elements/LaserTx/SM_LaserTx_Shifted.SM_LaserTx_Shifted" : L"/Game/Objects/Elements/LaserTx/SM_LaserTx_Center.SM_LaserTx_Center"));
	}
	if((InIndexAsBit & 0b00000010) != 0)
	{
		FLinearColor LinearColor = FLaserElementStatics::ToLinearColor(RegisterUtilities::GetLaserColor(Registers[1], 0));
		NiagaraComponent->SetColorParameter(L"Color", LinearColor);
		Root->SetCustomPrimitiveDataVector3(0, FVector(LinearColor));
#if WITH_EDITOR
		Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(LinearColor));
#endif
	}
}

void ALaserTxElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::Bit       (bToRegisters, Registers[0], 0, bShifted);
	RegisterUtilities::LaserColor(bToRegisters, Registers[1], 0, LaserColor);
}

void ALaserTxElement::TickLaser(float DeltaTime)
{
	if(State == 0) return;
	
	TArray<FHitResult> Hits;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	
	const FVector Start = GetActorTransform().TransformPosition(FVector(40.f, 0.f, RegisterUtilities::GetBit(Registers[0], 0) ? -21.6667f : 0.f));
	const FVector Direction = GetActorForwardVector();
	const FVector End = Start + Direction * LASER_ELEMENT_INTERFACE_MAX_LASER_DISTANCE;
	
	PS_AU_LaserBeam->PlaySoundCue(SoundCueLaserBeam, Start, true, SoundAttenuationLaserBeam);
	if(GetWorld()->LineTraceMultiByChannel(Hits, Start, End, ECC_GameTraceChannel3, Params))
	{
		bool bNeedImpactSound = true;
		for(const FHitResult& Hit : Hits)
		{
			if(ILaserElementInterface* LaserElementInterface = Cast<ILaserElementInterface>(Hit.GetActor()))
			{
				LaserElementInterface->OnLaserHit(RegisterUtilities::GetLaserColor(Registers[1], 0), Hit.ImpactPoint, Direction);
				if(Hit.GetActor()->IsA<ALaserRelayElement>()) continue;
				
				bNeedImpactSound = Hit.GetActor()->IsA<ALaserTxElement>();
			}
			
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

void ALaserTxElement::Update()
{
	PS_AU_ActivateDeactivate->PlaySound(State != 0 ? SoundWaveRXActivate : SoundWaveRXDeactivate, GetActorLocation(), false, SoundAttenuationRXActivateDeactivate);
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, State != 0);
	
	if(State != 0) return;
	
	PS_AU_LaserBeam->StopSound();
	PS_AU_LaserImpact->StopSound();
}
