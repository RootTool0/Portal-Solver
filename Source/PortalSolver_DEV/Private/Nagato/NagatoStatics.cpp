// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Nagato/NagatoStatics.h"

#include "PortalSolverUtilities.h"
#include "Base/BaseElement.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "GameCore/PortalSolver.h"

void FNagatoStatics::InitializeToWorld()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "[FNagatoStatics] Initialize!" );
	// if(World->GetName() != ULevelLoaderSubsystem::GetLevelName(ELevelName::NagatoWorld)) return;
	
	StaticActor = GPortalSolver->GetWorld()->SpawnActor<AActor>();
	DynamicObjects.Empty();
	MaxUsedGUID = 0;
	HISMs.Empty();
	// AnyElementChangedCallback = nullptr;
	
	if(ReadyCallback) ReadyCallback();
	// ReadyCallback = nullptr;
}

void FNagatoStatics::DeinitializeFromWorld()
{
	StaticActor = nullptr;
	DynamicObjects.Empty();
	MaxUsedGUID = 0;
	HISMs.Empty();
	// AnyElementChangedCallback = nullptr;
	// ReadyCallback = nullptr;
}

void FNagatoStatics::CreateStaticMesh(const FTransform& InTransform, EPortalSolverMesh InPortalSolverMesh, EPortalSolverMaterial InPortalSolverMaterial)
{
	AActor* Actor = StaticActor.Get();
	if(!Actor) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "[FNagatoStatics] StaticActor not found!"); return; }
	
	UHierarchicalInstancedStaticMeshComponent* HISM = HISMs.FindOrAdd({InPortalSolverMesh, InPortalSolverMaterial}).Get();
    
	if(!HISM)
	{
		HISM = NewObject<UHierarchicalInstancedStaticMeshComponent>(Actor);
		HISM->SetStaticMesh(FPortalSolverUtilities::GetPortalSolverMesh(InPortalSolverMesh));
		HISM->SetMaterial(0, FPortalSolverUtilities::GetPortalSolverMaterial(InPortalSolverMaterial));
		HISM->RegisterComponent();
	}
    
	HISM->AddInstance(InTransform);
}

ABaseElement* FNagatoStatics::CreateElement(FNagatoGUID InNagatoGUID, EPortalSolverClass InClass, const FTransform& InTransform)
{
	UClass* Class = FPortalSolverUtilities::GetPortalSolverClass(InClass);
	if(!Class) return nullptr;
	
	ABaseElement* BaseElement = GPortalSolver->GetWorld()->SpawnActor<ABaseElement>(Class, InTransform);
#if WITH_EDITOR
	BaseElement->SetActorLabel(FString::Printf(TEXT("%lld"), InNagatoGUID));
#endif
	
	BaseElement->NagatoGUID = InNagatoGUID;
	BaseElement->PseClass = InClass;
	
	if(AnyElementChangedCallback)
	{
		TWeakObjectPtr<ABaseElement> WeakBaseElement(BaseElement);
		BaseElement->OnElementChanged.AddLambda([WeakBaseElement](int8 State)
		{
			if(AnyElementChangedCallback)
				if(ABaseElement* BaseElement = WeakBaseElement.Get())
					AnyElementChangedCallback(BaseElement, State);
		});
	}
	
	DynamicObjects.Add(InNagatoGUID, BaseElement);
	
	return BaseElement;
}

void FNagatoStatics::ConnectElements(FNagatoGUID InSourceNagatoGUID, FNagatoGUID InTargetNagatoGUID)
{
	TWeakObjectPtr<AActor>* SourceActorPtr = FNagatoStatics::DynamicObjects.Find(InSourceNagatoGUID);
	TWeakObjectPtr<AActor>* TargetActorPtr = FNagatoStatics::DynamicObjects.Find(InTargetNagatoGUID);
	if(!SourceActorPtr || !TargetActorPtr) return;
	
	AActor* SourceActor = SourceActorPtr->Get();
	AActor* TargetActor = TargetActorPtr->Get();
	if(!SourceActor || !TargetActor) return;
	
	ABaseElement* Source = Cast<ABaseElement>(SourceActor);
	ABaseElement* Target = Cast<ABaseElement>(TargetActor);
	if(!Source || !Target) return;
	
	Source->OnElementChanged.AddUObject(Target, &ABaseElement::SetState);
}
