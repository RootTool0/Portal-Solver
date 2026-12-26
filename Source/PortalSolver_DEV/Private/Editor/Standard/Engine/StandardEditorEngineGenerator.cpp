// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineGenerator.h"

#include "Base/BaseCharacter.h"
#include "GameCore/PortalSolver.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Elements/EntryElevatorElement.h"
#include "Elements/ExitElevatorElement.h"
#include "Nagato/NagatoAndNode.h"
#include "Nagato/NagatoStatics.h"
#include "Statics/LevelLoaderStatics.h"

void FStandardEditorEngineGenerator::Build()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "[FStandardEditorEngineGenerator] Pse Start Build...");
	
	FNagatoStatics::ReadyCallback = &FStandardEditorEngineGenerator::BuildCallback;
	FNagatoStatics::MaxUsedGUID = FStandardEditorEngineCore::Map.MaxUsedGUID;
	
	UPortalSolver::LevelType = ELevelType::StandardEditor | ELevelType::Game;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::NagatoWorld);
}

void FStandardEditorEngineGenerator::BuildCallback()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "[FStandardEditorEngineGenerator] Start Build...");
	
	for(const auto& [Location, StandardEditorStaticBlock] : FStandardEditorEngineCore::Map.StaticMap.StaticBlocks)
		for(const FStandardEditorStaticFace& Face : StandardEditorStaticBlock.StaticFaces)
			if(Face.bCachedVisibility)
				FNagatoStatics::CreateStaticMesh(Face.CachedTransform, Face.Mesh, Face.Material);
	
	for(const auto& [GUID, StandardEditorElement] : FStandardEditorEngineCore::Map.ElementMap.Elements)
	{
		ABaseElement* BaseElement = FNagatoStatics::CreateElement(GUID, StandardEditorElement.Class, StandardEditorElement.CachedTransform);
		FMemory::Memcpy(BaseElement->Registers, StandardEditorElement.Registers, sizeof(BaseElement->Registers));
		BaseElement->SynchronizePropertiesAndRegisters(false);
		BaseElement->UpdateRegister(0b11111111);
		BaseElement->SetState(StandardEditorElement.State);
	}
	
	/*
	for(const auto& [SourceGUID, TargetGUID] : FStandardEditorEngineCore::Map.Connections)
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"[FStandardEditorEngineGenerator::BuildCallback] Connect: From: %llu | To: %llu", SourceGUID, TargetGUID));
	*/
	
	bool bExitElevatorUsed = false;
	for(const auto& [TargetGUID, TargetElement] : FStandardEditorEngineCore::Map.ElementMap.Elements)
	{
		if(TargetElement.GetConnectionDirection() != EStandardEditorConnectionDirection::Input) continue;
		
		TArray<FStandardEditorGUID, TInlineAllocator<3>> SourceGUIDs;
		for(const auto& [SourceGUID, SourceElement] : FStandardEditorEngineCore::Map.ElementMap.Elements)
		{
			if(SourceGUID == TargetGUID) continue;
			if(SourceElement.GetConnectionDirection() != EStandardEditorConnectionDirection::Output) continue;
			
			if(FStandardEditorEngineCore::Map.Connections.Contains({SourceGUID, TargetGUID}))
				SourceGUIDs.Add(SourceGUID);
		}
		
		if(SourceGUIDs.Num() == 0) continue;
		if(TargetGUID == 1) bExitElevatorUsed = true;
		
		if(SourceGUIDs.Num() == 1)
		{
			FNagatoStatics::ConnectElements(SourceGUIDs[0], TargetGUID);
			continue;
		}
		
		UNagatoAndNode* LastNode = nullptr;
		
		for(int32 i = 1; i < SourceGUIDs.Num(); ++i)
		{
			/*
			FNagatoGUID AndNodeGUID = FNagatoLogicBuilder::CreateNode(UNagatoAndNode::StaticClass());
				
			FNagatoLogicBuilder::Connect(FNagatoConnection(LastOutput, AndNodeGUID));
			FNagatoLogicBuilder::Connect(FNagatoConnection(FNagatoGUID(SourceGUIDs[i]), AndNodeGUID, 1));
			
			LastOutput = AndNodeGUID;
			*/
			
			TWeakObjectPtr<AActor>* ActorPtr = FNagatoStatics::DynamicObjects.Find(SourceGUIDs[i]);
			if(!ActorPtr || !ActorPtr->IsValid()) continue;
			
			ABaseElement* CurrentElement = Cast<ABaseElement>(ActorPtr->Get());
			if(!CurrentElement) continue;
			
			if(i == 0) continue;
			
			UNagatoAndNode* NewNode = UNagatoAndNode::Create();
			
			if(i == 1)
				Cast<ABaseElement>(FNagatoStatics::DynamicObjects.Find(SourceGUIDs[0])->Get())->OnElementChanged.AddUObject(NewNode, &UNagatoAndNode::SetStateA);
			else
				LastNode->OnElementChanged.AddUObject(NewNode, &UNagatoAndNode::SetStateA);
			
			CurrentElement->OnElementChanged.AddUObject(NewNode, &UNagatoAndNode::SetStateB);
			LastNode = NewNode;
		}
		
		if(LastNode)
			LastNode->OnElementChanged.AddUObject(Cast<ABaseElement>(FNagatoStatics::DynamicObjects.Find(TargetGUID)->Get()), &ABaseElement::SetState);
		
		// FNagatoStatics::ConnectElements(LastOutput, FNagatoGUID(TargetGUID));
	}
	
	if(TWeakObjectPtr<AActor>* Actor = FNagatoStatics::DynamicObjects.Find(0))
		if(AEntryElevatorElement* EntryElevatorElement = Cast<AEntryElevatorElement>(Actor->Get()))
			GPortalSolver->BaseCharacter->SetActorTransform(EntryElevatorElement->GetStartTransform());
	
	if(!bExitElevatorUsed)
		if(TWeakObjectPtr<AActor>* Actor = FNagatoStatics::DynamicObjects.Find(1))
			if(AExitElevatorElement* ExitElevatorElement = Cast<AExitElevatorElement>(Actor->Get()))
				ExitElevatorElement->SetState(1);
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "[FStandardEditorEngineGenerator] Build Finished!");
}
