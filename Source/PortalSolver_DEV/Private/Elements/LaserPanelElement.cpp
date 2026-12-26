// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/LaserPanelElement.h"

#include "PortalSolverUtilities.h"
#include "NiagaraComponent.h"
#include "PS_AudioComponent.h"
#include "NiagaraSystem.h"
#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Elements/LaserCubeElement.h"
#include "Sound/SoundCue.h"
#include "Statics/LaserElementStatics.h"
#include "Elements/LaserTxElement.h"
#include "Elements/LaserRelayElement.h"

ALaserPanelElement::ALaserPanelElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<USkeletalMeshComponent>("Root");
	SetRootComponent(Root);
	Root->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/Panel/SkM_Panel.SkM_Panel"));
	Root->SetMaterial(2, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/Panel/Materials/AIP_SurfaceReflectable.AIP_SurfaceReflectable"));
	Root->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	Root->AnimationData.AnimToPlay = (PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Objects/Elements/Panel/A_Panel_SolverRotate.A_Panel_SolverRotate"));
	Root->bPauseAnims = true;
	Root->bNoSkeletonUpdate = true;
	Root->SetRenderCustomDepth(true);
	Root->SetCustomDepthStencilValue(0b00000001);
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(FLinearColor(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR)));
	
	Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	Plane->SetupAttachment(Root, L"S_End");
	Plane->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane_Z_Shifted.SM_Plane_Z_Shifted"));
	Plane->SetVisibility(false);
	Plane->SetRenderCustomDepth(true);
	Plane->SetCustomDepthStencilValue(0b00000011);
	
	UNiagaraSystem* NiagaraSystem = PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/LaserBeam/N_LaserNoBase.N_LaserNoBase");
	for(uint8 i = 0; i < LASER_PANEL_ELEMENT_LASERS_NUM; ++i)
	{
		NiagaraComponents[i] = CreateDefaultSubobject<UNiagaraComponent>(*FString::Printf(TEXT("NiagaraComponent_%d"), i));
		NiagaraComponents[i]->SetupAttachment(Plane);
		NiagaraComponents[i]->SetAsset(NiagaraSystem);
		FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponents[i], false);
		
		PS_AU_LaserBeams[i] = CreateDefaultSubobject<UPS_AudioComponent>(*FString::Printf(TEXT("PS_AU_LaserBeam_%d"), i));
		PS_AU_LaserBeams[i]->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
		
		PS_AU_LaserImpacts[i] = CreateDefaultSubobject<UPS_AudioComponent>(*FString::Printf(TEXT("PS_AU_LaserImpact_%d"), i));
		PS_AU_LaserImpacts[i]->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	}
	
	SoundAttenuationLaserBeam = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Lasers/SA_LaserBeam.SA_LaserBeam");
	SoundCueLaserBeam         = PortalSolverTemplates::LoadAsset<USoundCue>(L"/Game/SFX/Lasers/SC_LaserBeam.SC_LaserBeam");
	SoundWaveLaserBeamImpact  = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Lasers/SW_LaserBeam_Impact.SW_LaserBeam_Impact");
}

void ALaserPanelElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		Angle    = RegisterUtilities::GetInt<uint8>(Registers[0],  0);
		MinAngle = RegisterUtilities::GetInt<uint8>(Registers[0],  8);
		MaxAngle = RegisterUtilities::GetInt<uint8>(Registers[0], 16);
		UpdateAngle();
	}
	if((InIndexAsBit & 0b00000110) != 0) UpdateStateColor();
}

void ALaserPanelElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(bToRegisters)
	{
		MinAngle = FMath::Clamp(MinAngle, 0.f, 180.f);
		MaxAngle = FMath::Clamp(MaxAngle, 0.f, 180.f);
		MinAngle = FMath::Min(MinAngle, MaxAngle);
		Angle = FMath::Clamp(Angle, MinAngle, MaxAngle);
	}
	
	RegisterUtilities::Int<uint8>  (bToRegisters, Registers[0],  0, Angle);
	RegisterUtilities::Int<uint8>  (bToRegisters, Registers[0],  8, MinAngle);
	RegisterUtilities::Int<uint8>  (bToRegisters, Registers[0], 16, MaxAngle);
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 24, bBroadcastState);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1],  0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2],  0, ColorDeactivated);
}

void ALaserPanelElement::BeginPlay()
{
	Super::BeginPlay();
	
	FLaserElementStatics::RegisterLaserElement(this);
	for(uint8 i = 0; i < LASER_PANEL_ELEMENT_LASERS_NUM; ++i)
	 	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponents[i], false);

	UpdateAngle();
}

void ALaserPanelElement::TickLaser(float DeltaTime)
{
	LaserCounter = 0;
	State = 0;
	
	for(uint8 i = 0; i < LASER_PANEL_ELEMENT_LASERS_NUM; ++i)
	{
		if(LaserColors[i] != ELaserColor::Black)
			State = 1;
		
		if(LaserColors[i] == LaserLaserColors[i])
		{
			LaserColors[i] = ELaserColor::Black;
			continue;
		}
		
		FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponents[i], LaserColors[i] != ELaserColor::Black);
		
		if(LaserColors[i] == ELaserColor::Black)
		{
			PS_AU_LaserBeams[i]->StopSound();
			PS_AU_LaserImpacts[i]->StopSound();
		}
		
		LaserLaserColors[i] = LaserColors[i];
	}
	
	if(State == LastState) return;
	LastState = State;
	UpdateState();
}

void ALaserPanelElement::OnLaserHit(ELaserColor InLaserColor, FVector InImpactPoint, FVector InDirection)
{
	uint8 CurrentLaserCounter = 255;
	
	for(uint8 i = 0; i < LaserCounter; ++i)
		if(InImpactPoint.Equals(CachedInImpactPoints[i], .1f) && InDirection.Equals(CachedInDirections[i], .1f))
		{
			CurrentLaserCounter = i;
			break;
		}
	
	if(CurrentLaserCounter != 255)
	{
		LaserColors[CurrentLaserCounter] |= InLaserColor;
		NiagaraComponents[CurrentLaserCounter]->SetColorParameter(L"Color", FLaserElementStatics::ToLinearColor(LaserColors[CurrentLaserCounter]));
		
		if(CachedLaserElementInterfaces[CurrentLaserCounter])
		{
			// Laser Circular fix
			if(ALaserCubeElement* CachedLaserCubeElement = Cast<ALaserCubeElement>(CachedLaserElementInterfaces[CurrentLaserCounter]))
				if(CachedLaserCubeElement->GetLaserColor() == LaserColors[CurrentLaserCounter]) return;

			CachedLaserElementInterfaces[CurrentLaserCounter]->OnLaserHit(LaserColors[CurrentLaserCounter], CachedImpactPoints[CurrentLaserCounter], CachedDirections[CurrentLaserCounter]);
		}
		
		return;
	}
	
	if(LaserCounter >= LASER_PANEL_ELEMENT_LASERS_NUM) return;
	if(FVector::DotProduct(InDirection, Plane->GetUpVector()) >= 0.f) return;
	CurrentLaserCounter = LaserCounter++;
	
	LaserColors[CurrentLaserCounter] = InLaserColor;
	CachedInImpactPoints[CurrentLaserCounter] = InImpactPoint;
	CachedInDirections[CurrentLaserCounter] = InDirection;
	CachedLaserElementInterfaces[CurrentLaserCounter] = nullptr;
	
	const FVector Start = InImpactPoint;
	const FVector Direction = FMath::GetReflectionVector(InDirection, Plane->GetUpVector());
	const FVector End = Start + Direction * LASER_ELEMENT_INTERFACE_MAX_LASER_DISTANCE;
	
	NiagaraComponents[CurrentLaserCounter]->SetColorParameter(L"Color", FLaserElementStatics::ToLinearColor(LaserColors[CurrentLaserCounter]));
	NiagaraComponents[CurrentLaserCounter]->SetWorldLocation(Start);
	
	TArray<FHitResult> Hits;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	
	PS_AU_LaserBeams[CurrentLaserCounter]->PlaySoundCue(SoundCueLaserBeam, Start, true, SoundAttenuationLaserBeam);
	if(GetWorld()->LineTraceMultiByChannel(Hits, Start, End, ECC_GameTraceChannel3, Params))
	{
		bool bNeedImpactSound = true;
		for(const FHitResult& Hit : Hits)
		{
			if(ILaserElementInterface* LaserElementInterface = Cast<ILaserElementInterface>(Hit.GetActor()))
			{
				LaserElementInterface->OnLaserHit(LaserColors[CurrentLaserCounter], Hit.ImpactPoint, Direction);
				if(Hit.GetActor()->IsA<ALaserRelayElement>()) continue;
				
				CachedLaserElementInterfaces[CurrentLaserCounter] = LaserElementInterface;
				CachedImpactPoints[CurrentLaserCounter] = Hit.ImpactPoint;
				CachedDirections[CurrentLaserCounter] = Direction;
				bNeedImpactSound = Hit.GetActor()->IsA<ALaserTxElement>();
			}
			
			NiagaraComponents[CurrentLaserCounter]->SetBoolParameter(L"bImpactEnabled", bNeedImpactSound);
			NiagaraComponents[CurrentLaserCounter]->SetVectorParameter(L"BeamEndPoint", Hit.ImpactPoint);
			NiagaraComponents[CurrentLaserCounter]->SetVectorParameter(L"ImpactNormal", Hit.ImpactNormal);
			
			PS_AU_LaserBeams[CurrentLaserCounter]->SetLocationOnLineAtFPS(Start, Hit.ImpactPoint);
			if(bNeedImpactSound)
			{
				PS_AU_LaserImpacts[CurrentLaserCounter]->PlaySound(SoundWaveLaserBeamImpact, Hit.ImpactPoint, true, SoundAttenuationLaserBeam);
				PS_AU_LaserImpacts[CurrentLaserCounter]->SetLocation(Hit.ImpactPoint);
			}
			else
				PS_AU_LaserImpacts[CurrentLaserCounter]->StopSound();
			
			return;
		}
	}
	
	NiagaraComponents[CurrentLaserCounter]->SetBoolParameter(L"bImpactEnabled", false);
	NiagaraComponents[CurrentLaserCounter]->SetVectorParameter(L"BeamEndPoint", End);
	PS_AU_LaserBeams[CurrentLaserCounter]->SetLocationOnLineAtFPS(Start, End);
}

void ALaserPanelElement::UpdateAngle()
{
	MinAngle = FMath::Clamp(MinAngle, 0.f, 180.f);
	MaxAngle = FMath::Clamp(MaxAngle, 0.f, 180.f);
	MinAngle = FMath::Min(MinAngle, MaxAngle);
	Angle = FMath::Clamp(Angle, MinAngle, MaxAngle);
	
	const float Time = (1.f - Angle / 90.f) * 1.5f;
	Root->SetPosition(Time);
	Root->TickAnimation(0.f, false);
	Root->RefreshBoneTransforms();
	Root->AnimationData.SavedPosition = Time;
}

void ALaserPanelElement::UpdateState()
{
	UpdateStateColor();
	OnElementChanged.Broadcast(State);
}

void ALaserPanelElement::UpdateStateColor()
{
	bBroadcastState = RegisterUtilities::GetBit(Registers[0], 24);
	Root->SetCustomPrimitiveDataVector3(0, /*                  */ FVector(RegisterUtilities::GetFLinearColor(Registers[bBroadcastState && State != 0 ? 1 : 2], 0)));
	Root->SetCustomPrimitiveDataVector3(4, bBroadcastState ? FVector(RegisterUtilities::GetFLinearColor(Registers[/*              */ State != 0 ? 1 : 2], 0)) : FVector::ZeroVector);
}
