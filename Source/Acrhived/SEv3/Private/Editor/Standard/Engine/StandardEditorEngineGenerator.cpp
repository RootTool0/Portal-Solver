#include "Editor/Standard/Engine/StandardEditorEngineGenerator.h"

#include "GameCore/PortalSolverStorage.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"
#include "Nagato/NagatoLogicBuilder.h"
#include "Nagato/NagatoMapBuilder.h"
#include "Nagato/Nagato.h"
#include "Nagato/Nodes/NagatoAndNode.h"
#include "Statics/LevelLoaderStatics.h"

void FStandardEditorEngineGenerator::Build()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, "Start Build...");
	
	FNagato::NagatoReadyCallback = &FStandardEditorEngineGenerator::BuildCallback;
	FNagato::MaxUsedGUID.Data = FStandardEditorEngineCore::Map.MaxUsedGUID.Data;
	
	UPortalSolverStorage::LevelType = ELevelType::StandardEditor | ELevelType::Game;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::NagatoWorld);
}

void FStandardEditorEngineGenerator::BuildCallback()
{
	for(const auto& [Location, StandardEditorCoreBlock, Axis, StandardEditorCoreElement] : FStandardEditorEngineCore::Map)
	{
		if(!StandardEditorCoreElement.bCachedVisible) continue;

		const FStandardEditorData& StandardEditorData = FStandardEditorEngineData::GetElementData(StandardEditorCoreElement.Class);
		FNagatoMapBuilder::AddMesh
		(
			StandardEditorCoreElement.CachedBackTransform,
			FNagatoMeshData
			(
				StandardEditorData.Back,
				FStandardEditorEngineData::GetSoftMaterial(StandardEditorCoreElement.WallMaterial)
			)
		);
		
		if(StandardEditorCoreElement.Class != EStandardEditorClass::Wall)
		{
			FNagatoMapBuilder::AddElement
			(
				FNagatoGUID(StandardEditorCoreElement.GUID.Data),
				StandardEditorData.Class.LoadSynchronous(),
				StandardEditorCoreElement.CachedFrontTransform
			);
		}
	}
	
	for(FStandardEditorCoreConnection StandardEditorCoreConnection : FStandardEditorEngineCore::Map.Connections)
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"Connect: From: %llu | To: %llu", StandardEditorCoreConnection.From.Data, StandardEditorCoreConnection.To.Data));
	
	for(auto [T_, T__, T___, TargetElement] : FStandardEditorEngineCore::Map)
	{
		if(!TargetElement.IsValidElement()) continue;
		
		const FStandardEditorData& TargetElementData = FStandardEditorEngineData::GetElementData(TargetElement.Class);
		if(TargetElementData.Direction != EStandardEditorDataDirection::Input) continue;
		
		const FStandardEditorCoreGUID& TargetGUID = TargetElement.GUID;
		
		TArray<FStandardEditorCoreGUID, TInlineAllocator<3>> SourceGUIDs;
		for(auto [S_, S__, S___, SourceElement] : FStandardEditorEngineCore::Map)
		{
			if(!SourceElement.IsValidElement()) continue;
			if(FStandardEditorEngineData::GetElementData(SourceElement.Class).Direction != EStandardEditorDataDirection::Output) continue;
			const FStandardEditorCoreGUID& SourceGUID = SourceElement.GUID;
			
			if(FStandardEditorEngineCore::Map.Connections.Contains(FStandardEditorCoreConnection(SourceGUID, TargetGUID)))
				SourceGUIDs.Add(SourceGUID);
		}
		
		if(SourceGUIDs.Num() == 0)
		{
			// const TWeakObjectPtr<UObject>& TargetObject = FNagatoSubsystem::NagatoObjects[FNagatoGUID(TargetGUID.Data)];
			// Cast<INagatoPinInterface>(TargetObject.Get())->GetSourcePinByIndex(0).Execute(TargetElementData.DefaultState);
			continue;
		}
		
		if(SourceGUIDs.Num() == 1)
		{
			FNagatoLogicBuilder::Connect(FNagatoConnection(SourceGUIDs[0].Data, 0, TargetGUID.Data, 0));
			continue;
		}
		
		FNagatoGUID LastOutput = FNagatoGUID(SourceGUIDs[0].Data);
		
		for(int32 i = 1; i < SourceGUIDs.Num(); ++i)
		{
			FNagatoGUID AndNodeGUID = FNagatoLogicBuilder::CreateNode(UNagatoAndNode::StaticClass());
				
			FNagatoLogicBuilder::Connect(FNagatoConnection(LastOutput, 0, AndNodeGUID, 0));
			FNagatoLogicBuilder::Connect(FNagatoConnection(FNagatoGUID(SourceGUIDs[i].Data), 0, AndNodeGUID, 1));
			LastOutput = AndNodeGUID;
		}
		
		FNagatoLogicBuilder::Connect(FNagatoConnection(LastOutput, 0, FNagatoGUID(TargetGUID.Data), 0));
	}
	
	/*
	if(!bExitElevatorUsed)
		Cast<ABaseElevatorElement>(FNagatoSubsystem::NagatoObjects[FNagatoGUID(0)])->GetDoorElement()->SetDoorState(true);
	*/
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Orange, "Build Finished!");
}
