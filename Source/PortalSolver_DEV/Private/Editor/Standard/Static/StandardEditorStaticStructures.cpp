// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Static/StandardEditorStaticStructures.h"

#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "Editor/Standard/StandardEditorUtilities.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void FStandardEditorStaticFace::Create(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis)
{
	if(!CachedStaticMeshComponent.IsValid())
	{
		if(AActor* Actor = FStandardEditorEngineCore::Actor.Get())
		{
			UStaticMeshComponent* StaticMeshComponent = NewObject<UStaticMeshComponent>(Actor);
			StaticMeshComponent->RegisterComponent();
			StaticMeshComponent->SetCollisionProfileName("OverlapAll");
			CachedStaticMeshComponent = StaticMeshComponent;
		}
	}
	
	ResetMeshAndTransform(InLocation, InAxis);
	SetMaterial(Material);
}

void FStandardEditorStaticFace::Destroy()
{
	if(UStaticMeshComponent* StaticMeshComponent = CachedStaticMeshComponent.Get())
		StaticMeshComponent->DestroyComponent();
	
	CachedStaticMeshComponent = nullptr;
}

void FStandardEditorStaticFace::SetRotatedTransform(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis, float InAngle)
{
	CachedTransform = StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 100);
	CachedTransform.ConcatenateRotation(FQuat::MakeFromRotator(FRotator(0.f, InAngle, 0.f)));
	UpdateTransform();
}

void FStandardEditorStaticFace::UpdateMaterial()
{
	if(UStaticMeshComponent* StaticMeshComponent = CachedStaticMeshComponent.Get())
		StaticMeshComponent->SetMaterial(0, FPortalSolverUtilities::GetPortalSolverMaterial(Material));
}

void FStandardEditorStaticFace::UpdateMesh()
{
	if(UStaticMeshComponent* StaticMeshComponent = CachedStaticMeshComponent.Get())
		StaticMeshComponent->SetStaticMesh(FPortalSolverUtilities::GetPortalSolverMesh(Mesh));
}

void FStandardEditorStaticFace::UpdateTransform()
{
	if(UStaticMeshComponent* StaticMeshComponent = CachedStaticMeshComponent.Get())
		StaticMeshComponent->SetWorldTransform(CachedTransform);
}

void FStandardEditorStaticFace::ResetMeshAndTransform(FStandardEditorLocation InLocation, EStandardEditorAxis InAxis)
{
	SetMesh(EPortalSolverMesh::Face);
	SetTransform(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 100));
}

void FStandardEditorStaticBlock::SpawnOutline(FStandardEditorLocation InLocation)
{
	AActor* Actor = FStandardEditorEngineCore::Actor.Get();
	if(!Actor) return;
	
	for(uint8 i = 0; i < 6; ++i)
	{
		OutlineStaticMeshComponents[i] = NewObject<UStaticMeshComponent>(Actor);
		OutlineStaticMeshComponents[i]->RegisterComponent();
		OutlineStaticMeshComponents[i]->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Face.SM_Face"));
		OutlineStaticMeshComponents[i]->SetWorldTransform(StandardEditorUtilities::AxisToTransform(static_cast<EStandardEditorAxis>(i), InLocation, 100));
		OutlineStaticMeshComponents[i]->SetRelativeScale3D(FVector(1, 1, -1));
		OutlineStaticMeshComponents[i]->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		OutlineStaticMeshComponents[i]->SetRenderInMainPass(false);
		OutlineStaticMeshComponents[i]->SetRenderInDepthPass(false);
		OutlineStaticMeshComponents[i]->SetRenderCustomDepth(true);
		OutlineStaticMeshComponents[i]->CustomDepthStencilValue = 200 + i;
	}
}

void FStandardEditorStaticBlock::Destroy()
{
	for(FStandardEditorStaticFace& Face : StaticFaces)
		Face.Destroy();
	
	for(UStaticMeshComponent* OutlineStaticMeshComponent : OutlineStaticMeshComponents)
		OutlineStaticMeshComponent->DestroyComponent();
}
