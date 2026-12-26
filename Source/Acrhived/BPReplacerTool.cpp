// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.




#include "Editor/BPReplacerTool.h"

/*
#include "Editor/CullingRoom.h"
#include "Elements/AntiExpropriationFieldElement.h"
#include "Elements/CubeDropperElement.h"
#include "Elements/DoorElement.h"
#include "Elements/FaithPlateElement.h"
#include "Elements/HintElement.h"
#include "Elements/LaserRelayElement.h"
#include "Elements/PanelElement.h"
#include "Elements/PedestalButtonElement.h"
#include "Elements/ScreenBoardElement.h"
#include "Elements/SolverButtonElement.h"
#include "Elements/TriggerElement.h"
#include "Elements/WeightCubeElement.h"
#include "Elements/WindowElement.h"
#include "Elements/WireElement.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "FileHelpers.h"
*/


/*
void ABPReplacerTool::ReplaceClass()
{
	if (!CppClass) return;

	UWorld* World = GetWorld();
	ULevel* Level = World->GetCurrentLevel();

	TArray<AActor*> ToReplace;
	for (TActorIterator<AActor> It(World, CppClass); It; ++It)
		ToReplace.Add(*It);

	for (AActor* Old : ToReplace)
	{
		/* 1. Сохраняем общие данные #1#
		FTransform    T     = Old->GetActorTransform();
		FString       Name  = Old->GetName();
		FString       Label = Old->GetActorLabel();
		TArray<FName> M_Tags  = Old->Tags;

		/* 2. Сохраняем user-переменные #1#
		TMap<FName, FString> Saved;
		for (TFieldIterator<FProperty> It(CppClass); It; ++It)
		{
			FProperty* Prop = *It;
			if (!Prop->HasAnyPropertyFlags(CPF_Edit | CPF_BlueprintVisible))
				continue;

			FString V;
			// экспортируем, передаём сам объект как контейнер
			Prop->ExportTextItem_InContainer(V, Old, nullptr, Old, PPF_None);
			Saved.Add(Prop->GetFName(), V);
		}

		/* 3. Удаляем старый #1#
		Old->Destroy();

		/* 4. Спавним новый #1#
		FActorSpawnParameters SP;
		SP.Name        = *Name;
		SP.NameMode    = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		SP.bCreateActorPackage = true;

		AActor* New = World->SpawnActor<AActor>(CppClass, T, SP);
		if (!New) continue;

		/* 5. Восстанавливаем label / tags #1#
		New->SetActorLabel(Label);
		New->Tags = M_Tags;

		/* 6. Восстанавливаем переменные #1#
		for (const auto& KV : Saved)
			if (FProperty* Prop = FindFProperty<FProperty>(New->GetClass(), KV.Key))
				Prop->ImportText_InContainer(*KV.Value, New, New, PPF_None);
	}

	GEngine->ForceGarbageCollection(true);
	
	/* 7. Сохраняем карту #1#
	if(!Level->MarkPackageDirty()) UE_LOG(LogTemp, Warning, TEXT("Failed to mark level package dirty"));
	FEditorFileUtils::SaveCurrentLevel();
}
*/

/*
void ABPReplacerTool::ReplaceClass()
{
	if(!BpClass || !CppClass || !GetWorld()) return;
	
	const FScopedTransaction Transaction(NSLOCTEXT("BPReplacerTool", "ReplaceBPWithCPP", "Replace BP with C++"));
	
	TArray<AActor*> ActorsToReplace;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), BpClass, ActorsToReplace);

	for (AActor* OldActor : ActorsToReplace)
	{
		if (!OldActor) continue;

		OldActor->Modify();
		
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		AActor* NewActor = GetWorld()->SpawnActor<AActor>(CppClass, OldActor->GetActorTransform(), SpawnParams);
		if (!NewActor) continue;
		
        NewActor->Modify();

		/*
		ASolverButtonElement* OldButtonElement = Cast<ASolverButtonElement>(OldActor);
		ASolverButtonElement* NewButtonElement = Cast<ASolverButtonElement>(NewActor);

		NewButtonElement->ColorActivated = OldButtonElement->ColorActivated;
		NewButtonElement->ColorDeactivated = OldButtonElement->ColorDeactivated;
		NewButtonElement->bState = OldButtonElement->bState;
		NewButtonElement->ButtonType = OldButtonElement->ButtonType;
		NewButtonElement->TimerSeconds = OldButtonElement->TimerSeconds;
		NewButtonElement->bCallbackPingGreen = OldButtonElement->bCallbackPingGreen;
		#1#
		
		/*
		ATriggerElement* OldTrigger = Cast<ATriggerElement>(OldActor);
		ATriggerElement* NewTrigger = Cast<ATriggerElement>(NewActor);

		NewTrigger->bOnlyPlayer = OldTrigger->bOnlyPlayer;
		NewTrigger->bOnlyObjects = OldTrigger->bOnlyObjects;
		NewTrigger->bObjectDestroy = OldTrigger->bObjectDestroy;
		NewTrigger->bPlayerDeath = OldTrigger->bPlayerDeath;
		#1#

		
		/*
		AWireElement* OldWireElement = Cast<AWireElement>(OldActor);
		AWireElement* NewWireElement = Cast<AWireElement>(NewActor);

		NewWireElement->CornerPoints       = OldWireElement->CornerPoints;
		NewWireElement->FirstDot           = OldWireElement->FirstDot;
		NewWireElement->LastDot            = OldWireElement->LastDot;
		NewWireElement->IndicatorPosition  = OldWireElement->IndicatorPosition;
		NewWireElement->IndicatorWithFrame = OldWireElement->IndicatorWithFrame;
		#1#

		/*
		AFaithPlateElement* OldFaithPlateElement = Cast<AFaithPlateElement>(OldActor);
		AFaithPlateElement* NewFaithPlateElement = Cast<AFaithPlateElement>(NewActor);

		NewFaithPlateElement->TargetPoint = OldFaithPlateElement->TargetPoint;
		NewFaithPlateElement->TopPoint    = OldFaithPlateElement->TopPoint;
		#1#

		/*
		APedestalButtonElement* OldPedestalButtonElement = Cast<APedestalButtonElement>(OldActor);
		APedestalButtonElement* NewPedestalButtonElement = Cast<APedestalButtonElement>(NewActor);

		NewPedestalButtonElement->ColorActivated = OldPedestalButtonElement->ColorActivated;
		NewPedestalButtonElement->ColorDeactivated    = OldPedestalButtonElement->ColorDeactivated;
		NewPedestalButtonElement->TimerDelay    = OldPedestalButtonElement->TimerDelay;
		NewPedestalButtonElement->Indicator = OldPedestalButtonElement->Indicator;
		NewPedestalButtonElement->bWithTimer = OldPedestalButtonElement->bWithTimer;
		#1#
		
		
		/*
		AWindowElement* OldWindowElement = Cast<AWindowElement>(OldActor);
		AWindowElement* NewWindowElement = Cast<AWindowElement>(NewActor);

		NewWindowElement->Corner = OldWindowElement->Corner;
		NewWindowElement->bPassLasers = OldWindowElement->PassLasers;
		NewWindowElement->bPassSolverGun = OldWindowElement->PassSolverGun;
		
		NewWindowElement->bCenterVisible = OldWindowElement->CenterVisible;
		NewWindowElement->CenterMaterial = OldWindowElement->CenterMaterial;
		
		NewWindowElement->bCornerUL = OldWindowElement->CornerUL;
		NewWindowElement->bCornerUR = OldWindowElement->CornerUR;
		NewWindowElement->bCornerDL = OldWindowElement->CornerDL;
		NewWindowElement->bCornerDR = OldWindowElement->CornerDR;
		
		NewWindowElement->bSideU = OldWindowElement->SideU;
		NewWindowElement->bSideD = OldWindowElement->SideD;
		NewWindowElement->bSideL = OldWindowElement->SideL;
		NewWindowElement->bSideR = OldWindowElement->SideR;
		#1#
		
		/*
		AScreenBoardElement* Old = Cast<AScreenBoardElement>(OldActor);
		AScreenBoardElement* New = Cast<AScreenBoardElement>(NewActor);

		New->TextTitle = Old->TextTitle;
		New->TextUp = Old->TextUp;
		New->TextDown = Old->TextDown;
		New->ScreenNumber = Old->ScreenNumber;
		#1#
		
		/*
		ACullingRoom* Old = Cast<ACullingRoom>(OldActor);
		ACullingRoom* New = Cast<ACullingRoom>(NewActor);

		New->ActorsInZone = Old->ActorsInZone;
		New->TriggerToShow = Old->TriggerToShow;
		New->TriggerToHide = Old->TriggerToHide;
		New->CullingRoomNumber = Old->CullingRoomNumber;
		#1#
		
		
		/*
		AAntiExpropriationFieldElement* Old = Cast<AAntiExpropriationFieldElement>(OldActor);
		AAntiExpropriationFieldElement* New = Cast<AAntiExpropriationFieldElement>(NewActor);

		New->bEnabled = Old->bEnabled;
		New->Type = Old->Type;
		New->CornerPoint = Old->CornerPoint;
		#1#
		
		/*
		AHintElement* Old = Cast<AHintElement>(OldActor);
		AHintElement* New = Cast<AHintElement>(NewActor);

		New->OnlyType = Old->Only;
		New->OnlyType = Old->OnlyType;
		New->ObjectType = Old->ObjectType;
		New->bSolverHandRequired = Old->SolverHandRequired;
		New->HintTitle = Old->HintTitle;
		New->HintText = Old->HintText;
		New->HintTexture = Old->HintTexture;
		New->bOnlyPresence = Old->OnlyPresence;
		New->bHintCustomColor = Old->HintCustomColor;
		New->HintTimer = Old->HintTimer;
		New->HintColor = Old->HintColor;
		New->bDoOnce = Old->DoOnce;
		#1#
		
		/*
		AWireElement* Old = Cast<AWireElement>(OldActor);
		AWireElement* New = Cast<AWireElement>(NewActor);

		New->CornerPoints = Old->CornerPoints;
		New->FirstDotType = Old->FirstDotType;
		New->LastDotType = Old->LastDotType;
		#1#
		
		/*
		APanelElement* Old = Cast<APanelElement>(OldActor);
		APanelElement* New = Cast<APanelElement>(NewActor);

		New->PanelAnimationType = Old->PanelAnimationType;
		New->bState = Old->State;
		New->SurfaceMaterial = Old->SurfaceMaterial;
		#1#
		
		OldActor->Destroy();
	}

	RenameClass();
}
*/

/*
void ABPReplacerTool::RenameClass()
{
	if(!CppClass || !GetWorld()) return;
	
	const FScopedTransaction Transaction(NSLOCTEXT("BPReplacerTool", "RenameBPToCPP", "Rename BP to C++"));
	
	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), CppClass, Actors);
	
	FString ClassName = CppClass->GetDisplayNameText().ToString(); //.Replace(TEXT(" "), TEXT(""));
	ClassName += " ";
	uint16_t Count = 0;
	
	for (AActor* Actor : Actors)
	{
		if (!Actor) continue;

		Actor->Modify();
		Actor->SetActorLabel(ClassName + FString::FromInt(Count));
		++Count;
	}
}*/

/*
void ABPReplacerTool::ArrayRenameClasses()
{
	if(CppClasses.IsEmpty()) return;
	
	const FScopedTransaction Transaction(NSLOCTEXT("BPReplacerTool", "RenameBPToCPPMany", "Rename BP to C++ (many)"));
	
	for(const TSubclassOf<AActor>& ForCppClass : CppClasses)
	{
		if (!ForCppClass) continue;

		TArray<AActor*> Actors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ForCppClass, Actors);
	
		FString ClassName = ForCppClass->GetDisplayNameText().ToString(); //.Replace(TEXT(" "), TEXT(""));
		ClassName += " ";
		uint16_t Count = 0;
	
		for (AActor* Actor : Actors)
		{
			if (!Actor) continue;

			Actor->Modify();
			Actor->SetActorLabel(ClassName + FString::FromInt(Count));
			++Count;
		}
	}
}
*/

/*
void ABPReplacerTool::ReloadClass()
{
	if(!CppClass || !GetWorld()) return;

	const FScopedTransaction Transaction(NSLOCTEXT("BPReplacerTool", "ReloadClass", "ReloadClass"));
	
	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), CppClass, Actors);
	
	for (AActor* OldActor : Actors)
	{
		if (!OldActor) continue;

		OldActor->Modify();
		
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		AActor* NewActor = GetWorld()->SpawnActor<AActor>(CppClass, OldActor->GetActorTransform(), SpawnParams);
		if (!NewActor) continue;
		
        NewActor->Modify();

		/*
		AWeightCubeElement* Old = Cast<AWeightCubeElement>(OldActor);
		AWeightCubeElement* New = Cast<AWeightCubeElement>(NewActor);

		New->ColorActivated = Old->ColorActivated;
		New->ColorDeactivated = Old->ColorDeactivated;
		New->bCallbackPingEasterEgg = Old->bEasterEgg;
		#1#
		
		
		/*
		ACubeDropperElement* Old = Cast<ACubeDropperElement>(OldActor);
		ACubeDropperElement* New = Cast<ACubeDropperElement>(NewActor);

		New->ObjectType = Old->ObjectType;
		New->bRespawnObject = Old->bRespawnObject;
		New->bDropCubeOnStart = Old->bDropCubeOnStart;
		New->BindedActorCube = Old->BindedActorCube;
		#1#

		/*
		AFaithPlateElement* OldFaithPlateElement = Cast<AFaithPlateElement>(OldActor);
		AFaithPlateElement* NewFaithPlateElement = Cast<AFaithPlateElement>(NewActor);

		NewFaithPlateElement->TargetPoint = OldFaithPlateElement->TargetPoint;
		NewFaithPlateElement->TopPoint    = OldFaithPlateElement->TopPoint;
		#1#
		
		/*
		ASolverButtonElement* Old = Cast<ASolverButtonElement>(OldActor);
		ASolverButtonElement* New = Cast<ASolverButtonElement>(NewActor);

		New->ColorActivated = Old->ColorActivated;
		New->ColorDeactivated = Old->ColorDeactivated;
		New->bState = Old->bState;
		New->Type = Old->ButtonType;
		New->TimerSeconds = Old->TimerSeconds;
		New->bCallbackPingGreen = Old->bCallbackPingGreen;
		#1#
		
		OldActor->Destroy();
	}
}
*/
