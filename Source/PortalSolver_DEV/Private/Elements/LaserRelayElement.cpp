// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LaserRelayElement.h"

#include "NiagaraComponent.h"
#include "PS_AudioComponent.h"
#include "PortalSolverUtilities.h"
#include "NiagaraSystem.h"
#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Sound/SoundCue.h"
#include "Statics/LaserElementStatics.h"

ALaserRelayElement::ALaserRelayElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(Root);
	
	PS_AU_ActivateDeactivate = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_ActivateDeactivate"));
	PS_AU_StartLoop = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_StartLoop"));
	
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
	
	PS_AU_ActivateDeactivate->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_StartLoop->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	SoundAttenuationRXActivateDeactivate = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/RX/SA_RX_ActivateDeactivate");
	SoundWaveRXActivate                  = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/RX/SW_RX_Activate.SW_RX_Activate");
	SoundWaveRXDeactivate                = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/RX/SW_RX_Deactivate.SW_RX_Deactivate");
	
	SoundAttenuationRXStartLoop = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/RX/SA_RX_StartLoop.SA_RX_StartLoop");
	SoundCueRXStartLoop         = PortalSolverTemplates::LoadAsset<USoundCue>(        L"/Game/SFX/Lasers/RX/SC_RX_StartLoop.SC_RX_StartLoop");
	
	NiagaraComponent->SetAsset(PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/LaserRelay/N_LaserRelay.N_LaserRelay"));
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserRelay/SM_LaserRelay.SM_LaserRelay"));
	
	NiagaraComponent->SetRelativeLocation(FVector(0.f, 0.f, 28.f));
}

void ALaserRelayElement::BeginPlay()
{
	Super::BeginPlay();
	
	FLaserElementStatics::RegisterLaserElement(this);
	Root->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Overlap);
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
}

void ALaserRelayElement::UpdateRegister(uint8 InIndexAsBit)
{
	
}

void ALaserRelayElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::LaserColor(bToRegisters, Registers[0], 0, OneColor);
	RegisterUtilities::Bit       (bToRegisters, Registers[0], 24, bOnlyOneColor);
	////RegisterUtilities::FColor    (bToRegisters, Registers[1], 0, ColorActivated  .ToFColor(true));
	////RegisterUtilities::FColor    (bToRegisters, Registers[2], 0, ColorDeactivated.ToFColor(true));
}

void ALaserRelayElement::TickLaser(float DeltaTime)
{
	UpdateAngle(DeltaTime);
	
	if(State == LastState)
	{
		State = 0;
		LaserColor = ELaserColor::Black;
		return;
	}
	
	OnElementChanged.Broadcast(State);
	
	PS_AU_ActivateDeactivate->PlaySound(State != 0 ? SoundWaveRXActivate : SoundWaveRXDeactivate, GetActorLocation(), false, SoundAttenuationRXActivateDeactivate);
	
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, State != 0);
	
	if(State != 0) PS_AU_StartLoop->PlaySoundCue(SoundCueRXStartLoop, GetActorLocation(), true, SoundAttenuationRXStartLoop);
	else PS_AU_StartLoop->StopSound();
	
	LastState = State;
}

void ALaserRelayElement::OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection)
{
	ELaserColor NewColor = InLaserColor | LaserColor;
	if(NewColor == LaserColor) return;

	LaserColor = NewColor;
	State = (!RegisterUtilities::GetBit(Registers[0], 24) || RegisterUtilities::GetLaserColor(Registers[0], 0) == LaserColor) ? 1 : 0;
	NiagaraComponent->SetColorParameter(L"Color", FLaserElementStatics::ToLinearColor(LaserColor));
}

void ALaserRelayElement::UpdateAngle(float DeltaTime)
{
	if(State == 0 && CurrentSpeed <= 0.f) return;
	
	CurrentSpeed += State != 0 ? LASER_RELAY_ELEMENT_ROTATION_ACCELERATION : -LASER_RELAY_ELEMENT_ROTATION_ACCELERATION;
	CurrentSpeed = FMath::Clamp(CurrentSpeed, 0.f, LASER_RELAY_ELEMENT_ROTATION_MAX_SPEED);
	CurrentAngle += CurrentSpeed * LASER_RELAY_ELEMENT_ROTATION_SPEED * DeltaTime;
		
	Root->SetCustomPrimitiveDataFloat(0, CurrentAngle);
}
