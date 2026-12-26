// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/CubeElementStatics.h"

#include "NiagaraComponent.h"
#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "PS_AudioComponent.h"
#include "Elements/CubeDropperElement.h"
#include "Interfaces/CubeElementInterface.h"
#include "NiagaraSystem.h"
#include "GameCore/PortalSolver.h"
#include "Statics/SolverGunStatics.h"

void FCubeElementStatics::Initialize()
{
	GPortalSolver->CubePhysicsSoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/CubePhysics/SA_CubePhysics.SA_CubePhysics");
	
	PortalSolverTemplates::LoadAssets<USoundWave>(GPortalSolver->CubePhysicsSoundsHitSoft,
	{
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_01.physics_cube_impact_soft_01",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_02.physics_cube_impact_soft_02",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_03.physics_cube_impact_soft_03",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_04.physics_cube_impact_soft_04",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_05.physics_cube_impact_soft_05",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_06.physics_cube_impact_soft_06",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_07.physics_cube_impact_soft_07",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_08.physics_cube_impact_soft_08",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_09.physics_cube_impact_soft_09",
		L"/Game/SFX/CubePhysics/Impact_Soft/physics_cube_impact_soft_10.physics_cube_impact_soft_10"
	});
	
	PortalSolverTemplates::LoadAssets<USoundWave>(GPortalSolver->CubePhysicsSoundsHitHard,
	{
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_01.physics_cube_impact_hard_01",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_02.physics_cube_impact_hard_02",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_03.physics_cube_impact_hard_03",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_04.physics_cube_impact_hard_04",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_05.physics_cube_impact_hard_05",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_06.physics_cube_impact_hard_06",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_07.physics_cube_impact_hard_07",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_08.physics_cube_impact_hard_08",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_09.physics_cube_impact_hard_09",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_10.physics_cube_impact_hard_10",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_11.physics_cube_impact_hard_11",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_12.physics_cube_impact_hard_12",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_13.physics_cube_impact_hard_13",
		L"/Game/SFX/CubePhysics/Impact_Hard/physics_cube_impact_hard_14.physics_cube_impact_hard_14"
	});
	
	GPortalSolver->CubePhysicsDestroySound    = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/CubePhysics/SW_CubePhysics_Destroy.SW_CubePhysics_Destroy");
	GPortalSolver->CubePhysicsDestroyMaterial = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/Destroy/M_Destroy.M_Destroy");
	GPortalSolver->CubePhysicsDestroyNiagara  = PortalSolverTemplates::LoadAsset<UNiagaraSystem>(L"/Game/VFX/Destroy/N_Destroy.N_Destroy");
}

void FCubeElementStatics::BindInterface(const TScriptInterface<ICubeElementInterface>& InCubeInterface)
{
	const AActor* Actor = Cast<AActor>(InCubeInterface.GetObject());
	UStaticMeshComponent* StaticMeshComponent = Cast<UStaticMeshComponent>(Actor->GetRootComponent());
	
	StaticMeshComponent->SetSimulatePhysics(true);
	StaticMeshComponent->BodyInstance.SetInstanceNotifyRBCollision(true);
	StaticMeshComponent->SetCollisionProfileName(L"CP_Cube");
	
	InCubeInterface->bCubeDestroying = false;
}

void FCubeElementStatics::ActorHit(const TScriptInterface<ICubeElementInterface>& InCubeInterface)
{
	AActor* Actor = Cast<AActor>(InCubeInterface.GetObject());
	
	float vel = Actor->GetVelocity().Size();
	if(vel > CUBE_ELEMENT_STATICS_HIT_SOFT_VELOCITY)
	{
		USoundWave* SW = PortalSolverTemplates::GetRandomElementFromArray<USoundWave*>(vel > CUBE_ELEMENT_STATICS_HIT_HARD_VELOCITY ? GPortalSolver->CubePhysicsSoundsHitHard : GPortalSolver->CubePhysicsSoundsHitSoft);
		InCubeInterface->GetAudioComponent()->PlaySound(SW, Actor->GetActorLocation(), true, GPortalSolver->CubePhysicsSoundAttenuation);
	}
}

void FCubeElementStatics::Destroy(const TScriptInterface<ICubeElementInterface>& InCubeInterface)
{
	if(InCubeInterface->bCubeDestroying) return;
	InCubeInterface->bCubeDestroying = true;
	
	if(ACubeDropperElement* CubeDropperElement = InCubeInterface->BindedCubeDropper.Get()) CubeDropperElement->OnBindedCubeDestroyed();
	FSolverGunStatics::Release(false, true, InCubeInterface.GetObject());
	
	AActor* Actor = Cast<AActor>(InCubeInterface.GetObject());
	UStaticMeshComponent* StaticMeshComponent = Cast<UStaticMeshComponent>(Actor->GetRootComponent());
	UNiagaraComponent* NiagaraComponent = Actor->GetComponentByClass<UNiagaraComponent>();
	
	InCubeInterface->GetAudioComponent()->PlaySound(GPortalSolver->CubePhysicsDestroySound, Actor->GetActorLocation(), false, GPortalSolver->CubePhysicsSoundAttenuation);
	
	StaticMeshComponent->SetEnableGravity(false);
	StaticMeshComponent->SetCollisionProfileName(L"CP_DestroyedCube");
	StaticMeshComponent->SetAllPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	StaticMeshComponent->SetPhysicsLinearVelocity(
	StaticMeshComponent->GetPhysicsLinearVelocity().GetClampedToSize(-CUBE_ELEMENT_STATICS_DESTROY_MAX_VELOCITY, CUBE_ELEMENT_STATICS_DESTROY_MAX_VELOCITY));
	
	for(int i = 0; i < StaticMeshComponent->GetMaterials().Num(); i++)
		StaticMeshComponent->SetMaterial(i, GPortalSolver->CubePhysicsDestroyMaterial);
	StaticMeshComponent->SetCustomPrimitiveDataFloat(0, InCubeInterface.GetObject()->GetWorld()->GetTimeSeconds());
	
	NiagaraComponent->SetAsset(GPortalSolver->CubePhysicsDestroyNiagara);
	NiagaraComponent->SetActive(true);
	FPortalSolverUtilities::SetNiagaraComponentVisibility(NiagaraComponent, true);
	
	TWeakObjectPtr<AActor> WeakThis = Actor;
	FTimerHandle TimerHandle;
	InCubeInterface.GetObject()->GetWorld()->GetTimerManager().SetTimer(TimerHandle, [WeakThis]
	{
		if(AActor* Actor = WeakThis.Get()) Actor->Destroy();
	}, CUBE_ELEMENT_STATICS_DESTROY_SECONDS, false);
}

UPrimitiveComponent* FCubeElementStatics::GetRootComponent(const TScriptInterface<ICubeElementInterface>& InGrabbedInterface)
{
	return Cast<UPrimitiveComponent>(Cast<AActor>(InGrabbedInterface.GetObject())->GetRootComponent());
}
