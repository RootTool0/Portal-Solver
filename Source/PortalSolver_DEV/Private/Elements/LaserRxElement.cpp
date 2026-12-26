// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LaserRxElement.h"

#include "NiagaraComponent.h"
#include "PS_AudioComponent.h"
#include "NiagaraSystem.h"
#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "RegisterUtilities.h"
#include "Sound/SoundCue.h"
#include "Statics/LaserElementStatics.h"

ALaserRxElement::ALaserRxElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	Root->SetRenderCustomDepth(true);
	Root->SetCustomDepthStencilValue(0b00000011);
	
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(Root);
	
	PS_AU_ActivateDeactivate = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_ActivateDeactivate"));
	PS_AU_StartLoop = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_StartLoop"));
	
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
	PS_AU_ActivateDeactivate->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_StartLoop->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	SoundAttenuationRxActivateDeactivate = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/Rx/SA_Rx_ActivateDeactivate");
	SoundWaveRxActivate                  = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/Rx/SW_Rx_Activate.SW_Rx_Activate");
	SoundWaveRxDeactivate                = PortalSolverTemplates::LoadAsset<USoundWave>(       L"/Game/SFX/Lasers/Rx/SW_Rx_Deactivate.SW_Rx_Deactivate");

	SoundAttenuationRxStartLoop = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/Rx/SA_Rx_StartLoop.SA_Rx_StartLoop");
	SoundCueRxStartLoop         = PortalSolverTemplates::LoadAsset<USoundCue>(        L"/Game/SFX/Lasers/Rx/SC_Rx_StartLoop.SC_Rx_StartLoop");
	
	NiagaraComponent->SetAsset(PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/LaserRelay/N_LaserRelay.N_LaserRelay"));
}

void ALaserRxElement::BeginPlay()
{
	Super::BeginPlay();
	
	FLaserElementStatics::RegisterLaserElement(this);
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
}

void ALaserRxElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		const bool bShiftedBit = RegisterUtilities::GetBit(Registers[0], 0);
		NiagaraComponent->SetRelativeLocation(FVector(0.f, 0.f, bShiftedBit ? -21.6667f : 0.f));
		Root->SetCustomPrimitiveDataFloat(8, bShiftedBit ? 21.6667f : 0.f);
		Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(bShiftedBit ? L"/Game/Objects/Elements/LaserRx/SM_LaserRx_Shifted.SM_LaserRx_Shifted" : L"/Game/Objects/Elements/LaserRx/SM_LaserRx_Center.SM_LaserRx_Center"));
	}
	if((InIndexAsBit & 0b00001110) != 0) Update();
}

void ALaserRxElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::Bit         (bToRegisters, Registers[0],  0, bShifted);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1],  0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2],  0, ColorDeactivated);
	RegisterUtilities::LaserColor  (bToRegisters, Registers[3],  0, OneColor);
	RegisterUtilities::Bit         (bToRegisters, Registers[3], 24, bOnlyOneColor);
}

void ALaserRxElement::TickLaser(float DeltaTime)
{
	UpdateAngle(DeltaTime);
	
	if(State == LastState)
	{
		State = 0;
		LaserColor = ELaserColor::Black;
		return;
	}
	
	OnElementChanged.Broadcast(State);
	PS_AU_ActivateDeactivate->PlaySound(State != 0 ? SoundWaveRxActivate : SoundWaveRxDeactivate, GetActorLocation(), false, SoundAttenuationRxActivateDeactivate);
	Update();
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, State != 0);
	
	if(State != 0) PS_AU_StartLoop->PlaySoundCue(SoundCueRxStartLoop, GetActorLocation(), true, SoundAttenuationRxStartLoop);
	else PS_AU_StartLoop->StopSound();
	
	LastState = State;
}

void ALaserRxElement::OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection)
{
	const ELaserColor NewColor = InLaserColor | LaserColor;
	if(NewColor == LaserColor) return;
	LaserColor = NewColor;
	
	State = (!RegisterUtilities::GetBit(Registers[3], 24) || RegisterUtilities::GetLaserColor(Registers[3], 0) == LaserColor) ? 1 : 0;
	/*if(State != 0)*/ NiagaraComponent->SetColorParameter(L"Color", FLaserElementStatics::ToLinearColor(LaserColor));
}

void ALaserRxElement::Update()
{
	const FLinearColor LinearMiddleColor = FLaserElementStatics::ToLinearColor(RegisterUtilities::GetLaserColor(Registers[State != 0 ? 1 : 2], 0));
	
	Root->SetCustomPrimitiveDataVector3(0, FVector(LinearMiddleColor));
#if WITH_EDITOR
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(LinearMiddleColor));
#endif
	
	const FLinearColor LinearCornerColor = RegisterUtilities::GetBit(Registers[3], 24) ? FLaserElementStatics::ToLinearColor(RegisterUtilities::GetLaserColor(Registers[3], 0)) : LinearMiddleColor;
	
	Root->SetCustomPrimitiveDataVector3(3, FVector(LinearCornerColor));
#if WITH_EDITOR
	Root->SetDefaultCustomPrimitiveDataVector3(3, FVector(LinearCornerColor));
#endif
}

void ALaserRxElement::UpdateAngle(float DeltaTime)
{
	if(State == 0 && CurrentSpeed <= 0.f) return;
	
	CurrentSpeed += State != 0 ? LASER_RX_ELEMENT_ROTATION_ACCELERATION : -LASER_RX_ELEMENT_ROTATION_ACCELERATION;
	CurrentSpeed = FMath::Clamp(CurrentSpeed, 0.f, LASER_RX_ELEMENT_ROTATION_MAX_SPEED);
	CurrentAngle += CurrentSpeed * LASER_RX_ELEMENT_ROTATION_SPEED * DeltaTime;
	
	Root->SetCustomPrimitiveDataFloat(6,  CurrentAngle);
	Root->SetCustomPrimitiveDataFloat(7, -CurrentAngle);
}
