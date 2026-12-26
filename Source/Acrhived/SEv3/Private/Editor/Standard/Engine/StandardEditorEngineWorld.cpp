#include "Editor/Standard/Static/StandardEditorEngineWorld.h"

#include "Editor/Standard/StandardEditorUtilities.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"
#include "GameCore/PortalSolverStorage.h"

/*
void FStandardEditorEngineWorld::PrepareToBuild()
{
	for(auto& [Location, StandardEditorCoreBlock] : FStandardEditorEngineCore::Map.Blocks)
	{
		StandardEditorCoreBlock[EStandardEditorAxis::PositiveX].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(180,    0, 180), Location.ToWorldLocation() + FVector( 100,    0,    0)));
		StandardEditorCoreBlock[EStandardEditorAxis::NegativeX].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(180, -180, 180), Location.ToWorldLocation() + FVector(-100,    0,    0)));
		StandardEditorCoreBlock[EStandardEditorAxis::PositiveY].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(  0,  -90,   0), Location.ToWorldLocation() + FVector(   0,  100,    0)));
		StandardEditorCoreBlock[EStandardEditorAxis::NegativeY].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(  0,   90,   0), Location.ToWorldLocation() + FVector(   0, -100,    0)));
		StandardEditorCoreBlock[EStandardEditorAxis::PositiveZ].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(-90,  -90,   0), Location.ToWorldLocation() + FVector(   0,    0,  100)));
		StandardEditorCoreBlock[EStandardEditorAxis::NegativeZ].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator( 90,  -90,   0), Location.ToWorldLocation() + FVector(   0,    0, -100)));
	}
	
	RecullingAllBlocks();
}
*/

void FStandardEditorStaticWorld::LoadMapToWorld()
{
	for(auto& [Location, StandardEditorCoreBlock] : FStandardEditorEngineCore::Map.Blocks)
		SetupBlock(Location, StandardEditorCoreBlock);
	
	DrawDebugBox(UPortalSolverStorage::World.Get(), FVector(0), FVector(5), FColor::Green, true);
	
	RecullingAllBlocks();
}

void FStandardEditorStaticWorld::RecullingOneBlock(FStandardEditorCoreLocation Location)
{
	if(FStandardEditorCoreBlock* StandardEditorCoreBlockPtr = FStandardEditorEngineCore::Map.Blocks.Find(Location))
		RecullBlock(Location, *StandardEditorCoreBlockPtr);
}

void FStandardEditorStaticWorld::RecullingOtherBlocks(FStandardEditorCoreLocation Location)
{
	for(const FIntVector& Offset : StandardEditorUtilities::AxisToDirectionTable)
		RecullingOneBlock(FStandardEditorCoreLocation::FromIntLocation(Location.ToIntLocation() + Offset));
}

void FStandardEditorStaticWorld::RecullingThisAndOtherBlocks(FStandardEditorCoreLocation Location)
{
	RecullingOneBlock(Location);
	RecullingOtherBlocks(Location);
}

void FStandardEditorStaticWorld::RecullingAllBlocks()
{
	for(auto& [Location, StandardEditorCoreBlock] : FStandardEditorEngineCore::Map.Blocks)
		RecullBlock(Location, StandardEditorCoreBlock);
}

void FStandardEditorStaticWorld::UpdateBlock(FStandardEditorCoreLocation Location)
{
	UpdateBlock(Location, FStandardEditorEngineCore::Map.Blocks[Location]);
}

void FStandardEditorStaticWorld::ParseHit(const FHitResult& InHit, FStandardEditorCoreLocation& OutLocation, EStandardEditorAxis& OutAxis, bool& bOutIsElement)
{
	// TODO: Poor method. I know that. You know that. We all know that
	UPrimitiveComponent* Target = InHit.GetComponent();
	for(auto& [Location, StandardEditorCoreBlock] : FStandardEditorEngineCore::Map.Blocks)
	{
		for(uint8 AxisIndex = 0; AxisIndex < 6; ++AxisIndex)
		{
			FStandardEditorCoreElement& Face = StandardEditorCoreBlock.Elements[AxisIndex];
			if(Target == Face.Front || Target == Face.Back)
			{
				OutLocation = Location;
				OutAxis = static_cast<EStandardEditorAxis>(AxisIndex);
				bOutIsElement = Target == Face.Front;
				return;
			}
		}
	}
	
	/*
	UStaticMeshComponent* StaticMeshComponent = Cast<UStaticMeshComponent>(Hit.GetComponent());
	if(!StaticMeshComponent) return;
	
	IntLocation = FIntVector(StaticMeshComponent->GetComponentLocation() + StaticMeshComponent->GetUpVector() * 100);
	if(FStandardEditorCoreBlock* StandardEditorCoreBlockPtr = FStandardEditorEngineCore::Map.Blocks.Find(IntLocation))
	{
		FStandardEditorCoreBlock& StandardEditorCoreBlock = *StandardEditorCoreBlockPtr;
		Axis = StandardEditorCoreBlock.GetAxisByDirection(StaticMeshComponent->GetForwardVector());
		bIsElement = StandardEditorCoreBlock[Axis].VisualFront == StaticMeshComponent && StandardEditorCoreBlock[Axis].CheckIsFace();
	}
	*/
	
}

bool FStandardEditorStaticWorld::CheckCollisionErrors()
{
	bool bHasErrors = false;
	
	for(auto [LocationA, _A, AxisA, ElementA] : FStandardEditorEngineCore::Map)
	{
		if(!ElementA.bCachedVisible || ElementA.Class == EStandardEditorClass::Wall) continue;
		FStandardEditorDataSizeBox SizeBoxA = FStandardEditorEngineData::GetElementData(ElementA.Class).SizeBox;
		
		for(auto [LocationB, _B, AxisB, ElementB] : FStandardEditorEngineCore::Map)
		{
			if(!ElementB.bCachedVisible || ElementB.Class == EStandardEditorClass::Wall) continue;
			if(&ElementA == &ElementB) continue;
			FStandardEditorDataSizeBox SizeBoxB = FStandardEditorEngineData::GetElementData(ElementB.Class).SizeBox;
			
			if(FStandardEditorDataSizeBox::Intersects(LocationA, AxisA, SizeBoxA, LocationB, AxisB, SizeBoxB))
			{
				FStandardEditorEngineCore::OnCollisionErrorCallback(LocationB, AxisB);
				bHasErrors = true;
			}
		}
	}
	
	/*
	const FStandardEditorCoreElement& InElement = FStandardEditorEngineCore::Map[InLocation][InAxis];
	if(!InElement.bVisible || InElement.Class == EStandardEditorClass::Wall) return false;
	const FStandardEditorDataSizeBox& InSizeBox = FStandardEditorEngineData::GetElementData(InElement.Class).SizeBox;
	
	for(auto [Location, _, Axis, Element] : FStandardEditorEngineCore::Map)
	{
		if(!Element.bVisible || Element.Class == EStandardEditorClass::Wall || &InElement == &Element) continue;
		FStandardEditorDataSizeBox SizeBox = FStandardEditorEngineData::GetElementData(Element.Class).SizeBox;
		
		if(FStandardEditorDataSizeBox::Intersects(InLocation, InAxis, InSizeBox, Location, Axis, SizeBox))
		{
			FStandardEditorEngineCore::OnCollisionErrorCallback(Location, Axis);
			bHasError = true;
		}
	}
	*/
	
	return bHasErrors;
}

void FStandardEditorStaticWorld::SetupBlock(FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock)
{
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveX].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(180,    0, 180), Location.ToWorldLocation() + FVector( 100,    0,    0)));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeX].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(180, -180, 180), Location.ToWorldLocation() + FVector(-100,    0,    0)));
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveY].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(  0,  -90,   0), Location.ToWorldLocation() + FVector(   0,  100,    0)));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeY].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(  0,   90,   0), Location.ToWorldLocation() + FVector(   0, -100,    0)));
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveZ].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator(-90,  -90,   0), Location.ToWorldLocation() + FVector(   0,    0,  100)));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeZ].VisualSetup(CreateStaticMeshComponent(), CreateStaticMeshComponent(), FTransform(FRotator( 90,  -90,   0), Location.ToWorldLocation() + FVector(   0,    0, -100)));
}

void FStandardEditorStaticWorld::UpdateBlock(FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock)
{
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveX].VisualUpdate();
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeX].VisualUpdate();
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveY].VisualUpdate();
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeY].VisualUpdate();
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveZ].VisualUpdate();
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeZ].VisualUpdate();
}

void FStandardEditorStaticWorld::RecullBlock(FStandardEditorCoreLocation Location, FStandardEditorCoreBlock& StandardEditorCoreBlock)
{
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveX].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector( 1,  0,  0))));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeX].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector(-1,  0,  0))));
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveY].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector( 0,  1,  0))));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeY].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector( 0, -1,  0))));
	StandardEditorCoreBlock[EStandardEditorAxis::PositiveZ].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector( 0,  0,  1))));
	StandardEditorCoreBlock[EStandardEditorAxis::NegativeZ].VisualUpdateVisibility(!FStandardEditorEngineCore::Map.Blocks.Contains(Location + FStandardEditorCoreLocation::FromIntLocation(FIntVector( 0,  0, -1))));
}

UStaticMeshComponent* FStandardEditorStaticWorld::CreateStaticMeshComponent()
{
	UStaticMeshComponent* StaticMeshComponent = NewObject<UStaticMeshComponent>(FStandardEditorEngineCore::WorldActor.Get());
	StaticMeshComponent->RegisterComponent();
	// StaticMeshComponent->AttachToComponent(EmptyRoot, FAttachmentTransformRules::SnapToTargetIncludingScale);
	return StaticMeshComponent;
}
