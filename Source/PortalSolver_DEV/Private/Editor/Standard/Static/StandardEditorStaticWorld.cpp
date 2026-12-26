#include "Editor/Standard/Static/StandardEditorStaticWorld.h"

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/StandardEditorStructures.h"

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

void FStandardEditorStaticWorld::Initialize()
{
	for(auto& [Location, StandardEditorStaticBlock] : FStandardEditorEngineCore::Map.StaticMap.StaticBlocks)
	{
		StandardEditorStaticBlock.SpawnOutline(Location);
		CullBlockRaw(StandardEditorStaticBlock, Location);
	}
	
	// CullAllBlocks();
	/*
	for(auto& [Location, StandardEditorStaticBlock] : FStandardEditorEngineCore::Map.StaticMap.StaticBlocks)
		CullBlockUnsave(Location, StandardEditorStaticBlock, true, true);
	*/
	
	// DrawDebugBox(UPortalSolverStorage::World.Get(), FVector(0), FVector(5), FColor::Green, true);
	// CullAllBlocks();
}

void FStandardEditorStaticWorld::CullBlock(FStandardEditorLocation Location, bool bThisBLock, bool bOtherBlocks)
{
	if(bThisBLock)
		if(FStandardEditorStaticBlock* StandardEditorStatic = FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Find(Location))
			CullBlockRaw(*StandardEditorStatic, Location);
	
	if(bOtherBlocks)
	{
		CullBlock(Location + FStandardEditorLocation( 200,    0,    0), true, false);
		CullBlock(Location + FStandardEditorLocation(-200,    0,    0), true, false);
		CullBlock(Location + FStandardEditorLocation(   0,  200,    0), true, false);
		CullBlock(Location + FStandardEditorLocation(   0, -200,    0), true, false);
		CullBlock(Location + FStandardEditorLocation(   0,    0,  200), true, false);
		CullBlock(Location + FStandardEditorLocation(   0,    0, -200), true, false);
	}
}

void FStandardEditorStaticWorld::CullAllBlocks()
{
	for(auto& [Location, StandardEditorStaticBlock] : FStandardEditorEngineCore::Map.StaticMap.StaticBlocks)
		CullBlockRaw(StandardEditorStaticBlock, Location);
}

void FStandardEditorStaticWorld::ParseHit(const FHitResult& InHit, FStandardEditorLocation& OutLocation, EStandardEditorAxis& OutAxis)
{
	// TODO: Poor method. I know that. You know that. We all know that
	UPrimitiveComponent* TargetComponent = InHit.GetComponent();
	for(auto& [Location, StandardEditorStaticBlock] : FStandardEditorEngineCore::Map.StaticMap.StaticBlocks)
	{
		for(uint8 AxisIndex = 0; AxisIndex < 6; ++AxisIndex)
		{
			const UStaticMeshComponent* StaticMeshComponent = StandardEditorStaticBlock[static_cast<EStandardEditorAxis>(AxisIndex)].CachedStaticMeshComponent.Get();
			if(!StaticMeshComponent || StaticMeshComponent != TargetComponent) continue;

			OutLocation = Location;
			OutAxis = static_cast<EStandardEditorAxis>(AxisIndex);
			return;
		}
	}
}

void FStandardEditorStaticWorld::CullBlockRaw(FStandardEditorStaticBlock& StandardEditorStaticBlock, FStandardEditorLocation Location)
{
	StandardEditorStaticBlock[EStandardEditorAxis::PositiveX].SetVisibility(Location, EStandardEditorAxis::PositiveX, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation( 200,    0,    0)));
	StandardEditorStaticBlock[EStandardEditorAxis::NegativeX].SetVisibility(Location, EStandardEditorAxis::NegativeX, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation(-200,    0,    0)));
	StandardEditorStaticBlock[EStandardEditorAxis::PositiveY].SetVisibility(Location, EStandardEditorAxis::PositiveY, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation(   0,  200,    0)));
	StandardEditorStaticBlock[EStandardEditorAxis::NegativeY].SetVisibility(Location, EStandardEditorAxis::NegativeY, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation(   0, -200,    0)));
	StandardEditorStaticBlock[EStandardEditorAxis::PositiveZ].SetVisibility(Location, EStandardEditorAxis::PositiveZ, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation(   0,    0,  200)));
	StandardEditorStaticBlock[EStandardEditorAxis::NegativeZ].SetVisibility(Location, EStandardEditorAxis::NegativeZ, !FStandardEditorEngineCore::Map.StaticMap.StaticBlocks.Contains(Location + FStandardEditorLocation(   0,    0, -200)));
}

/*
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
	#1#
	
	return bHasErrors;
}
*/
