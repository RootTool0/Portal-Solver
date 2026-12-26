// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/WeightCubeElement.h"

#include "NiagaraComponent.h"
#include "PortalSolverMacros.h"
#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"

AWeightCubeElement::AWeightCubeElement()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(Root);
	
	PS_AU_Cube = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Cube"));
	
	Root->SetRenderCustomDepth(true);
	Root->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
	
	NiagaraComponent->SetActive(false);
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, false);
	PS_AU_Cube->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/WeightCube/SM_WeightCube.SM_WeightCube"));
}

void AWeightCubeElement::BeginPlay()
{
	Super::BeginPlay();
	
	FCubeElementStatics::BindInterface(TScriptInterface<ICubeElementInterface>(this));
	OnActorHit.AddDynamic(this, &AWeightCubeElement::ActorHit);

	UnhighlightObject();
}

void AWeightCubeElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::Bit         (bToRegisters, Registers[0], 0, bCallbackPingEasterEgg);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void AWeightCubeElement::SetState(int8 InState)
{
	Root->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[(State = InState) != 0 ? 1 : 2], 0))));
}
