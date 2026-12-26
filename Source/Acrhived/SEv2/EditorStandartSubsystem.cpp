#include "EditorStandartSubsystem.h"

#include "EditorStandartBlock.h"
#include "EditorStandartSelector.h"

// TODO: JUST TEST
#include "CurveTableEditorUtils.h"
#include "PortalSolverUtilities.h"
#include "Elements/ButtonElement.h"
#include "Elements/DoorElement.h"
#include "NagatoCore/NagatoSubsystem.h"
#include "NagatoCore/Nodes/NagatoAndNode.h"
#include "NagatoCore/Nodes/NagatoNotNode.h"
#include "Subsystems/LevelLoaderSubsystem.h"
// TODO: JUST TEST

bool UEditorStandartSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if(UWorld* World = Cast<UWorld>(Outer))
		return World->GetName() == TEXT("StandartEditor");
	return false;
}

UEditorStandartSubsystem* UEditorStandartSubsystem::Get(const UObject* WorldContextObject)
{
	if(WorldContextObject)
		if(const UWorld* World = WorldContextObject->GetWorld())
			return World->GetSubsystem<UEditorStandartSubsystem>();
	return nullptr;
}

void UEditorStandartSubsystem::Init()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Initializing EditorStandartSubsystem");
	CurrentWorld = GetWorld();
	
	EditorStandartSelector = GetWorld()->SpawnActor<AEditorStandartSelector>();
	EditorStandartSelector->SetActorHiddenInGame(true);
}

void UEditorStandartSubsystem::Increment()
{
	FIntVector IntLocation = GetSelectLocation(true);
	// DrawDebugPoint(GetWorld(), FVector(IntLocation), 16, FColor::Green, true);
	
	if(!Blocks.Contains(IntLocation))
	{
		Blocks.Add(IntLocation) = GetWorld()->SpawnActor<AEditorStandartBlock>();
		Blocks[IntLocation]->SetActorLocation(FVector(IntLocation));
		// TODO: И здесь мы можем сделать параллельный перенос элементов. Ну точно же! Емае, красотень
		Reculling();
	}
}

void UEditorStandartSubsystem::Decrement()
{
	if(Blocks.Num() <= 1) return;
	
	FIntVector IntLocation = GetSelectLocation(false);
	// DrawDebugPoint(GetWorld(), FVector(IntLocation), 16, FColor::Red, true);
	
	if(AEditorStandartBlock** BlockPtr = Blocks.Find(IntLocation))
	{
		if (AEditorStandartBlock* Block = *BlockPtr) Block->Destroy();
		Blocks.Remove(IntLocation);
		// TODO: И здесь мы можем сделать параллельный перенос элементов. Ну точно же! Емае, красотень
		Reculling();
	}
}

void UEditorStandartSubsystem::Reculling()
{
	// TODO: Использовать bMarkDirty для более адаптивного куллинга. Но пока - можно и так
	/*for(auto& [Location, EditorStandartBlock] : Blocks)
	{
		EditorStandartBlock->Up      ->SetHiddenInGame(Blocks.Contains(Location + FIntVector(   0,    0,  200)));
		EditorStandartBlock->Down    ->SetHiddenInGame(Blocks.Contains(Location + FIntVector(   0,    0, -200)));
		EditorStandartBlock->Left    ->SetHiddenInGame(Blocks.Contains(Location + FIntVector(   0, -200,    0)));
		EditorStandartBlock->Right   ->SetHiddenInGame(Blocks.Contains(Location + FIntVector(   0,  200,    0)));
		EditorStandartBlock->Forward ->SetHiddenInGame(Blocks.Contains(Location + FIntVector( 200,    0,    0)));
		EditorStandartBlock->Backward->SetHiddenInGame(Blocks.Contains(Location + FIntVector(-200,    0,    0)));
	}*/
}

void UEditorStandartSubsystem::Build()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Calling Nagato");

	UNagatoSubsystem* NagatoSubsystem = UNagatoSubsystem::Get(this);
	if(!NagatoSubsystem) return;

	FNagatoMap NagatoMap = FNagatoMap();

	for(auto& [Location, EditorStandartBlock] : Blocks)
	{
		for(FEditorStandartFace* EditorStandartFace : EditorStandartBlock->GetFaces())
		{
			FEditorStandartElement* Element = EditorStandartFace->GetElement();
			
			// 0 - Generate Static Meshes (FNagatoStaticMeshs)
			if(Element->ElementClass == nullptr)
			{
				NagatoMap.NagatoStaticMeshs.Emplace(
					EditorStandartFace->FaceTransform * EditorStandartBlock->GetTransform(),
					Element->Front,
					PortalSolverUtilities::LoadAsset<UMaterialInstance>(L"/Game/Materials/Wall/Black/M_Wall_Small.M_Wall_Small") // TODO: Тестовый материал
				);
			}
			// 1 - Generate Element (FNagatoElement)
			else
			{
				NagatoMap.NagatoElements.Emplace(EditorStandartFace->GetUniqueID(),
					{
						Element->ElementClass,
						EditorStandartFace->FaceTransform * EditorStandartBlock->GetTransform(),
						Element->GetProperties()
					}
				);
			}

		}
	}
	
	// 2 - Generate Connection (FNagatoNodeConnection)
	for(const FEditorStandartElementConnection& EditorStandartElementConnection : EditorStandartElementConnections)
	{
		if(EditorStandartElementConnection.ElementFrom && EditorStandartElementConnection.ElementTo)
			NagatoMap.NagatoNodeConnections.Emplace(FNagatoNodeConnection(
				EditorStandartElementConnection.ElementFrom->GetUniqueIDString(),
				EditorStandartElementConnection.ElementFrom->GetElement()->DefaultPin,
				EditorStandartElementConnection.ElementTo->GetUniqueIDString(),
				EditorStandartElementConnection.ElementTo->GetElement()->DefaultPin
			));
	}
	
	NagatoSubsystem->NagatoMap = NagatoMap;
	
	if(ULevelLoaderSubsystem* LevelLoaderSubsystem = ULevelLoaderSubsystem::Get(this))
		LevelLoaderSubsystem->LoadLevelShort("NagatoWorld");
}

FIntVector UEditorStandartSubsystem::GetSelectLocation(bool bIncrement) const
{
	return FIntVector((EditorStandartSelector->GetActorLocation() + EditorStandartSelector->GetActorUpVector() * (bIncrement ? -100 : 100)).GridSnap(100));
}
