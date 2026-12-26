// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "GameCore/AbsoluteSolverActor.h"

#include "PortalSolverTemplates.h"
#include "Components/DecalComponent.h"
#include "GameCore/PortalSolver.h"

AAbsoluteSolverActor::AAbsoluteSolverActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	AbsoluteSolverBasePlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AbsoluteSolverBasePlane"));
	SetRootComponent(AbsoluteSolverBasePlane);
	
	AbsoluteSolverSolverRingHorz = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AbsoluteSolverSolverRingHorz"));
	AbsoluteSolverSolverRingHorz->SetupAttachment(AbsoluteSolverBasePlane);
	
	AbsoluteSolverSolverRingVert = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AbsoluteSolverSolverRingVert"));
	AbsoluteSolverSolverRingVert->SetupAttachment(AbsoluteSolverBasePlane);
	
	AbsoluteSolverSolverRingCursor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AbsoluteSolverSolverRingCursor"));
	AbsoluteSolverSolverRingCursor->SetupAttachment(AbsoluteSolverBasePlane);
	
	AbsoluteSolverSolverTarget = CreateDefaultSubobject<UDecalComponent>(TEXT("AbsoluteSolverSolverTarget"));
	AbsoluteSolverSolverTarget->SetupAttachment(AbsoluteSolverBasePlane);

	AbsoluteSolverSolverTarget->SetWorldRotation(FRotator(0, 90, 0));
	AbsoluteSolverSolverTarget->DecalSize = FVector(10, 50, 50);
	
	AbsoluteSolverBasePlane       ->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	AbsoluteSolverSolverRingHorz  ->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/VFX/AbsoluteSolver/Meshes/SM_RingHorizontal.SM_RingHorizontal"));
	AbsoluteSolverSolverRingVert  ->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/VFX/AbsoluteSolver/Meshes/SM_RingSide.SM_RingSide"));
	AbsoluteSolverSolverRingCursor->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/VFX/AbsoluteSolver/Meshes/SM_Cursor.SM_Cursor"));
	
	AbsoluteSolverSolverTarget->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/AbsoluteSolver/Materials/M_Target.M_Target"));
	
	if(UMaterial* Material = PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/VFX/AbsoluteSolver/Materials/M_AS_Ring.M_AS_Ring"))
	{
		AbsoluteSolverSolverRingHorz  ->SetMaterial(0, Material);
		AbsoluteSolverSolverRingVert  ->SetMaterial(0, Material);
		AbsoluteSolverSolverRingCursor->SetMaterial(0, Material);
	}
	
	AbsoluteSolverBasePlane       ->SetCastShadow(false);
	AbsoluteSolverSolverRingHorz  ->SetCastShadow(false);
	AbsoluteSolverSolverRingVert  ->SetCastShadow(false);
	AbsoluteSolverSolverRingCursor->SetCastShadow(false);
}

void AAbsoluteSolverActor::BeginPlay()
{
	Super::BeginPlay();

	AbsoluteSolverBasePlane       ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AbsoluteSolverSolverRingHorz  ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AbsoluteSolverSolverRingVert  ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AbsoluteSolverSolverRingCursor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AAbsoluteSolverActor::SetupAbsoluteSolver(float ScaleBase, float ScaleRing)
{
	AbsoluteSolverBasePlane       ->SetWorldScale3D(FVector(ScaleBase));
	AbsoluteSolverSolverRingHorz  ->SetWorldScale3D(FVector(ScaleRing));
	AbsoluteSolverSolverRingVert  ->SetWorldScale3D(FVector(ScaleRing));
	AbsoluteSolverSolverRingCursor->SetWorldScale3D(FVector(ScaleRing));
}

void AAbsoluteSolverActor::SetAbsoluteSolverIsRotating(bool bIsRotating)
{
	AbsoluteSolverBasePlane->SetMaterial(0, bIsRotating ? GPortalSolver->SolverGunMaterialRotate : GPortalSolver->SolverGunMaterialTranslate);
}

void AAbsoluteSolverActor::SetAbsoluteSolverShiftVisible(bool bVisible)
{
	AbsoluteSolverSolverRingHorz  ->SetVisibility(bVisible);
	AbsoluteSolverSolverRingVert  ->SetVisibility(bVisible);
	AbsoluteSolverSolverRingCursor->SetVisibility(bVisible);
	AbsoluteSolverSolverTarget    ->SetVisibility(bVisible);
}

void AAbsoluteSolverActor::UpdateAbsoluteSolverShift()
{
	const FVector Location = GetActorLocation();
	FHitResult Hit;
	FCollisionQueryParams CollisionParams;
	if(AActor* ParentActor = GetAttachParentActor()) CollisionParams.AddIgnoredActor(ParentActor);
	
	if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Location + FVector(0, 0, -ABSOLUTE_SOLVER_ACTOR_TARGET_DISTANCE), ECC_Visibility, CollisionParams))
		AbsoluteSolverSolverTarget->SetWorldLocationAndRotation(Hit.Location + FVector(0, 0, 5), FRotator(90, 0, 0));
}

void AAbsoluteSolverActor::SetAbsoluteSolverRotation(float bHorz, float bVert)
{
	AbsoluteSolverSolverRingHorz  ->SetWorldRotation(FRotator(   0,    0, 0));
	AbsoluteSolverSolverRingVert  ->SetWorldRotation(FRotator(   0, bHorz, 0));
	AbsoluteSolverSolverRingCursor->SetWorldRotation(FRotator(bVert, bHorz, 0));
}

void AAbsoluteSolverActor::AttachToObject(AActor* Actor)
{
	if(!Actor) return;
	AttachToActor(Actor, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, false));
	SetActorRelativeRotation(FRotator(0, 90, 0));
}

void AAbsoluteSolverActor::DetachFromObject()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
}
