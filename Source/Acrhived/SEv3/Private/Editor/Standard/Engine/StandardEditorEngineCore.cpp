#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

#include "Editor/Standard/Engine/StandardEditorEngineCamera.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"
#include "Editor/Standard/Engine/StandardEditorEngineIO.h"
#include "Editor/Standard/Engine/StandardEditorEngineWorld.h"
#include "Editor/Standard/Engine/StandardEditorEngineGenerator.h"
#include "Editor/Standard/StandardEditorUtilities.h"
#include "EngineUtils.h"
#include "Components/TextBlock.h"
#include "Editor/Standard/Engine/StandardEditorEngineUI.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/UI_SE_HUD.h"
#include "GameCore/PortalSolverStorage.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"

/*
FStandardEditorEngineCore* FStandardEditorEngineCore::GetOrCreate(const UObject* WorldContextObject)
{
    if(!WorldContextObject) return nullptr;

	UPortalSolverGameInstance* GameInstance = UPortalSolverGameInstance::Get(WorldContextObject);
    if(!GameInstance) return nullptr;
	
	if(!GameInstance->StandardEditorEngineCore)
	{
		GameInstance->StandardEditorEngineCore = NewObject<FStandardEditorEngineCore>(GameInstance);
		GameInstance->FStandardEditorEngineCore::InitializeOnce();
	}
	return GameInstance->StandardEditorEngineCore;
}

void FStandardEditorEngineCore::Destroy(const UObject* WorldContextObject)
{
	if(!WorldContextObject) return;

	UPortalSolverGameInstance* GameInstance = UPortalSolverGameInstance::Get(WorldContextObject);
	if(!GameInstance || !GameInstance->StandardEditorEngineCore) return;
	
	GameInstance->FStandardEditorEngineCore::DestroyOnce();
	GameInstance->FStandardEditorEngineCore::MarkAsGarbage();
	GameInstance->StandardEditorEngineCore = nullptr;
}
*/

void FStandardEditorEngineCore::TravelToLevel()
{
	UPortalSolverStorage::LevelType = ELevelType::StandardEditor;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::StandardEditor);
}

void FStandardEditorEngineCore::BackToMainMenu()
{
	if(FPortalSolverSettings::StandardEditor_Autosave)
		FStandardEditorEngineCore::Save();
	else
		if(FStandardEditorEngineCore::bMapChanged)
		{
			FUserInterfaceStatics::PushMenu(EUserMenu::SE_ESC_UnsaveWarning, false);
			return;
		}
	
	// FStandardEditorEngineCore::Deinitialize();
	UPortalSolverStorage::LevelType = ELevelType::MainMenu;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::MainMenu);
}

void FStandardEditorEngineCore::Initialize()
{
	FStandardEditorEngineUI::Initialize();
	
	WorldActor = UPortalSolverStorage::World->SpawnActor<AActor>();
	SetMapChanged(false);
	
	FStandardEditorEngineData::Initialize();
	FStandardEditorStaticWorld::Initialize();
	FStandardEditorStaticWorld::LoadMapToWorld();
	UpdateConnections();
	
	if(TActorIterator<AStandardEditorEngineCamera> It(UPortalSolverStorage::World.Get()); It) StandardEditorEngineCamera = *It;
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "[UStandardEditorEngineCore]" "Failed to get AStandardEditorCamera!");
		return;
	};
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "[UStandardEditorEngineCore]" "All Good!");
}

#pragma region StandardEditorCamera
void FStandardEditorEngineCore::OnMouseMove(FVector2D MouseOffset)
{
	if(!MouseOffset.IsNearlyZero()) bMouseMoved = true;
	// if(SelectionMode == EStandardEditorSelectionMode::ContextMenu) return;
	
	/*
	if(SelectionMode == EStandardEditorSelectionMode::Element || SelectionMode == EStandardEditorSelectionMode::Face)
		StandardEditorWorld->SelectBlock(SelectedBlockLocation, SelectedFaceIndex, false);
		*/
	
	/*
	if(SelectionMode != EStandardEditorSelectionMode::None)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, SelectionMode == EStandardEditorSelectionMode::Face ? "Dragging Face..." : "Dragging Element...");
	}*/
	
	if(SelectionMode == EStandardEditorSelectionMode::SpawnElement)
	{
		FHitResult Hit;
		if(!StandardEditorEngineCamera->MakeCast(Hit)) return;
		
		FStandardEditorCoreLocation Location; EStandardEditorAxis Axis; bool bElementSelected;
		FStandardEditorStaticWorld::ParseHit(Hit, Location, Axis, bElementSelected);
		
		FStandardEditorCoreElement* TargetElement = &Map[Location][Axis];
		if(TargetElement->Class != EStandardEditorClass::Wall) return;

		TargetElement->SetClass(SelectedClass);
		TargetElement->GUID = Map.GetUniqueGUID();
		TargetElement->VisualUpdate();
		TargetElement->VisualSetSelected(true);
		
		SelectedElement = TargetElement;
		SelectedLocation = Location;
		SelectedAxis = Axis;
		SelectedGUID = TargetElement->GUID;
		SelectionMode = EStandardEditorSelectionMode::Element;
		OnWorldChanged();
		
		return;
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::Element && SelectedElement)
	{
		FHitResult Hit;
		if(!StandardEditorEngineCamera->MakeCast(Hit)) return;
		
		FStandardEditorCoreLocation Location; EStandardEditorAxis Axis; bool bElementSelected;
		FStandardEditorStaticWorld::ParseHit(Hit, Location, Axis, bElementSelected);
		if((SelectedElement->Class == EStandardEditorClass::EntryElevatorElement || SelectedElement->Class == EStandardEditorClass::ExitElevatorElement) && (Axis == EStandardEditorAxis::PositiveZ || Axis == EStandardEditorAxis::NegativeZ)) return;
		
		FStandardEditorCoreElement* TargetElement = &Map[Location][Axis];
		if(TargetElement == SelectedElement || TargetElement->Class != EStandardEditorClass::Wall) return;
		
		FStandardEditorCoreElement::Swap(SelectedElement, TargetElement);
		
		SelectedElement->VisualUpdate();
		TargetElement  ->VisualUpdate();
		
		SelectedElement->VisualSetSelected(false);
		TargetElement  ->VisualSetSelected(true);
		
		SelectedElement = TargetElement;
		SelectedLocation = Location;
		SelectedAxis = Axis;
		OnWorldChanged();
		
		return;
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::Face)
	{
		FVector RayOrigin, RayDirection;
		UPortalSolverStorage::PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection);
		
		FVector ClosestPointOnRay, ClosestPointOnAxis;
		constexpr float Delta = 105;
		FVector AxisIncrement = SelectedLocation.ToWorldLocation() + FVector(StandardEditorUtilities::AxisToDirection(SelectedAxis)) * (100 - Delta);
		FVector AxisDecrement = SelectedLocation.ToWorldLocation() + FVector(StandardEditorUtilities::AxisToDirection(SelectedAxis)) * (100 + Delta);
		
		FMath::SegmentDistToSegment(
			RayOrigin, RayOrigin + (RayDirection * STANDARD_EDITOR_CAMERA_HIT_DISTANCE),
			AxisIncrement, AxisDecrement,
			ClosestPointOnRay,
			ClosestPointOnAxis
		);
		
		DrawDebugLine(UPortalSolverStorage::World.Get(), AxisIncrement, AxisDecrement, FColor::Yellow);
		DrawDebugPoint(UPortalSolverStorage::World.Get(), ClosestPointOnAxis, 16, FColor::Yellow);
		DrawDebugPoint(UPortalSolverStorage::World.Get(), AxisIncrement, 16, FColor::Red);
		DrawDebugPoint(UPortalSolverStorage::World.Get(), AxisDecrement, 16, FColor::Blue);
		
		if(ClosestPointOnAxis.Equals(AxisIncrement, 0.1f)) { Increment(); GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "AxisIncrement"); return; }
		if(ClosestPointOnAxis.Equals(AxisDecrement, 0.1f)) { Decrement(); GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "AxisDecrement"); return; }
		return;
	}
}

void FStandardEditorEngineCore::OnMouseButton(bool bLeft, bool bPressed)
{
	if(SelectionMode == EStandardEditorSelectionMode::ContextMenu)
	{
		if(bPressed && !FStandardEditorEngineUI::UI_SE_ContextMenu->IsCursorInside())
		{
			FStandardEditorEngineUI::HideContextMenu();
			SelectionMode = EStandardEditorSelectionMode::None;
		}
		else return;
	}
	
	if(bPressed) bMouseMoved = false;
	
	     if( bLeft &&  bPressed) OnLeftMouseButton_Press();
	else if( bLeft && !bPressed) OnLeftMouseButton_Release();
	else if(!bLeft &&  bPressed) OnRightMouseButton_Press();
	else if(!bLeft && !bPressed) OnRightMouseButton_Release();
}

void FStandardEditorEngineCore::Increment()
{
	if(SelectionMode != EStandardEditorSelectionMode::Face) return;
	if(!Map.Blocks.Contains(SelectedLocation)) return;
	
	FStandardEditorCoreLocation NextLocation = SelectedLocation - FStandardEditorCoreLocation::FromIntLocation(StandardEditorUtilities::AxisToDirection(SelectedAxis));
	if(Map[SelectedLocation].HasElevatorClass() && (!Map[SelectedLocation][SelectedAxis].IsElevatorClass() || !Map.Blocks.Contains(NextLocation))) return;
	
	if(!Map.Blocks.Contains(NextLocation))
	{
		Map.Blocks.Remove(SelectedLocation);
		FStandardEditorStaticWorld::RecullingOtherBlocks(SelectedLocation);
		SelectionMode = EStandardEditorSelectionMode::None;
		return;
	}
	
	FStandardEditorCoreElement::Swap(&Map[SelectedLocation][SelectedAxis], &Map[NextLocation][SelectedAxis]);
	
	// CurrentData[SelectedAxis].SetClass(EStandardEditorClass::Wall);
	
	Map.Blocks.Remove(SelectedLocation);
	FStandardEditorStaticWorld::UpdateBlock(NextLocation);
	
	FStandardEditorStaticWorld::RecullingOtherBlocks(SelectedLocation);
	FStandardEditorStaticWorld::RecullingThisAndOtherBlocks(NextLocation);
	
	Map.Blocks[NextLocation][SelectedAxis].VisualSetSelected(true);
	
	SelectedLocation = NextLocation;
	
	GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("Increment"));
	OnWorldChanged();
}

void FStandardEditorEngineCore::Decrement()
{
	if(SelectionMode != EStandardEditorSelectionMode::Face) return;
	if(!Map.Blocks.Contains(SelectedLocation)) return;
	
	FStandardEditorCoreLocation NextLocation = SelectedLocation + FStandardEditorCoreLocation::FromIntLocation(StandardEditorUtilities::AxisToDirection(SelectedAxis));
	
	DrawDebugBox(UPortalSolverStorage::World.Get(), NextLocation.ToWorldLocation(), FVector(5), FColor::Yellow, true);
	
	if(!Map.Blocks.Contains(NextLocation))
	{
		for(EStandardEditorAxis AdjacentAxis : StandardEditorUtilities::AxisToAdjacent(SelectedAxis))
		{
			FStandardEditorCoreLocation AdjacentLocation = NextLocation + FStandardEditorCoreLocation::FromIntLocation(StandardEditorUtilities::AxisToDirection(AdjacentAxis));
			auto* BlockPtr = Map.Blocks.Find(AdjacentLocation);
			if(BlockPtr && BlockPtr->operator[](StandardEditorUtilities::AxisToInverted(AdjacentAxis)).IsElevatorClass()) return;
		}
		
		FStandardEditorStaticWorld::SetupBlock(NextLocation, Map.Blocks.Add(NextLocation));
	}
	else if(Map[NextLocation].HasElevatorClass()) return;
	
	FStandardEditorCoreBlock& CurrentBlock = Map.Blocks[SelectedLocation];
	FStandardEditorCoreBlock& NextBlock    = Map.Blocks[NextLocation];
	FStandardEditorCoreElement::Swap(&Map[SelectedLocation][SelectedAxis], &Map[NextLocation][SelectedAxis]);
	
	for(EStandardEditorAxis AdjacentAxis : StandardEditorUtilities::AxisToAdjacentTable[static_cast<uint8>(SelectedAxis)])
		if(NextBlock[AdjacentAxis].bCachedVisible)
			NextBlock[AdjacentAxis].WallMaterial = CurrentBlock[AdjacentAxis].WallMaterial;
	
	FStandardEditorStaticWorld::UpdateBlock(SelectedLocation);
	FStandardEditorStaticWorld::UpdateBlock(NextLocation);
	
	FStandardEditorStaticWorld::RecullingThisAndOtherBlocks(SelectedLocation);
	FStandardEditorStaticWorld::RecullingThisAndOtherBlocks(NextLocation);
	
	Map.Blocks[SelectedLocation][SelectedAxis].VisualSetSelected(false);
	Map.Blocks[NextLocation][SelectedAxis].VisualSetSelected(true);
	
	SelectedLocation = NextLocation;
	
	GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("Decrement"));
	OnWorldChanged();
}

void FStandardEditorEngineCore::Delete()
{
	if(SelectionMode != EStandardEditorSelectionMode::None) return;
	
	FHitResult Hit;
	if(!StandardEditorEngineCamera->MakeCast(Hit)) return;
	
	FStandardEditorCoreLocation Location; EStandardEditorAxis Axis; bool bElementSelected;
	FStandardEditorStaticWorld::ParseHit(Hit, Location, Axis, bElementSelected);
	
	FStandardEditorCoreElement* TargetElement = &Map[Location][Axis];
	if(TargetElement->Class == EStandardEditorClass::Wall) return;
	
	TargetElement->SetClass(EStandardEditorClass::Wall);
	TargetElement->VisualUpdate();
	
	FStandardEditorStaticWorld::UpdateBlock(Location);
	OnWorldChanged();
}
#pragma endregion

#pragma region StandardEditorEngineWorld
void FStandardEditorEngineCore::OnCollisionErrorCallback(const FStandardEditorCoreLocation& Location, EStandardEditorAxis Axis)
{
	DrawDebugBox(UPortalSolverStorage::World.Get(), Location.ToWorldLocation(Axis), FVector(35), FColor::Red, true);
}
#pragma endregion

#pragma region StandardEditorEngineUI
void FStandardEditorEngineCore::OnContextMenuElementChanged()
{
	FStandardEditorStaticWorld::UpdateBlock(SelectedLocation);
}

void FStandardEditorEngineCore::OnSpawnMenuElementSelected(EStandardEditorClass Class)
{
	FStandardEditorEngineUI::UI_SE_HUD->SetSpawnMenuOpenState(false);
	SelectedClass = Class;
	SelectionMode = EStandardEditorSelectionMode::SpawnElement;
	UPortalSolverStorage::PlayerController->SetInputMode(FInputModeGameOnly()); // Fuck the InputGameMode
}

void FStandardEditorEngineCore::OnContextMenuConnectTo()
{
	FStandardEditorEngineUI::HideContextMenu();
	SelectedGUID = Map.Blocks[SelectedLocation][SelectedAxis].GUID;
	SelectionMode = EStandardEditorSelectionMode::ConnectTo;
	
	GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Yellow, "OnContextMenuConnectTo");
}
#pragma endregion

#pragma region External
void FStandardEditorEngineCore::Build(bool bCheckErrors)
{
	if(bCheckErrors && FStandardEditorStaticWorld::CheckCollisionErrors())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("[UStandardEditorEngineCore] Collision Error!"));
		return;
	}
	
	FStandardEditorEngineGenerator::Build();
}

void FStandardEditorEngineCore::Save()
{
	FStandardEditorEngineIO::Export();
	SetMapChanged(false);
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, TEXT("[UStandardEditorEngineCore] Saving..."));
}
#pragma endregion

#pragma region Mouse
void FStandardEditorEngineCore::OnLeftMouseButton_Press()
{
	GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Yellow, "OnLeftMouseButton_Press");
	
	FHitResult Hit;
	if(StandardEditorEngineCamera->MakeCast(Hit))
	{
		bool bElementSelected;
		FStandardEditorStaticWorld::ParseHit(Hit, SelectedLocation, SelectedAxis, bElementSelected);

		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan,
			FString::Printf(TEXT("Hit Block: %s | Axis: %d | Element: %s"), 
				*SelectedLocation.ToString(),
				(int32)SelectedAxis,
				bElementSelected ? TEXT("True") : TEXT("False")
			)
		);
		
		switch(SelectionMode)
		{
		case EStandardEditorSelectionMode::ConnectTo:
			{
				SelectionMode = EStandardEditorSelectionMode::None;

				FStandardEditorCoreGUID NewSelectedGUID = Map.Blocks[SelectedLocation][SelectedAxis].GUID;
				if(SelectedGUID == NewSelectedGUID) break;

				EStandardEditorDataDirection    SelectedDataTypeDirection = FStandardEditorEngineData::GetElementData(Map.GetClassByID(   SelectedGUID)).Direction;
				EStandardEditorDataDirection NewSelectedDataTypeDirection = FStandardEditorEngineData::GetElementData(Map.GetClassByID(NewSelectedGUID)).Direction;
				if(SelectedDataTypeDirection == NewSelectedDataTypeDirection || SelectedDataTypeDirection == EStandardEditorDataDirection::None || NewSelectedDataTypeDirection == EStandardEditorDataDirection::None) break;
				
				FStandardEditorCoreGUID From = SelectedDataTypeDirection == EStandardEditorDataDirection::Output ? SelectedGUID : NewSelectedGUID;
				FStandardEditorCoreGUID To   = SelectedDataTypeDirection == EStandardEditorDataDirection::Input  ? SelectedGUID : NewSelectedGUID;
				
				FStandardEditorCoreConnection StandardEditorCoreConnection(From, To);
				if(Map.Connections.Contains(StandardEditorCoreConnection))
				{
					Map.Connections.Remove(StandardEditorCoreConnection);
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"Remove From: %llu | To: %llu", From.Data, To.Data));
				}
				else
				{
					Map.Connections.Add(StandardEditorCoreConnection);
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, FString::Printf(L"Adding From: %llu | To: %llu", From.Data, To.Data));
				}
				
				OnWorldChanged();
			}
			break;

		default:
			SelectionMode = bElementSelected ? EStandardEditorSelectionMode::Element : EStandardEditorSelectionMode::Face;
			[[fallthrough]];
			
		case EStandardEditorSelectionMode::Element:
			{
				Map.Blocks[SelectedLocation][SelectedAxis].VisualSetSelected(true);
				SelectedElement = &Map.Blocks[SelectedLocation][SelectedAxis];
			}
			break;

		case EStandardEditorSelectionMode::Face:
			{
				Map.Blocks[SelectedLocation][SelectedAxis].VisualSetSelected(true);
			}
			break;
		}
		
	}
	else
		SelectionMode = EStandardEditorSelectionMode::None;

	SetCursorVisible(SelectionMode != EStandardEditorSelectionMode::None);
	StandardEditorEngineCamera->bCameraRotating = SelectionMode == EStandardEditorSelectionMode::None;
}

void FStandardEditorEngineCore::OnLeftMouseButton_Release()
{
	if(SelectionMode == EStandardEditorSelectionMode::Element || SelectionMode == EStandardEditorSelectionMode::Face)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "false");
		Map.Blocks[SelectedLocation][SelectedAxis].VisualSetSelected(false);
		SelectionMode = EStandardEditorSelectionMode::None;
	}
	if(SelectionMode == EStandardEditorSelectionMode::SpawnElement) SelectionMode = EStandardEditorSelectionMode::None;
	
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraRotating = false;
}

void FStandardEditorEngineCore::OnRightMouseButton_Press()
{
	// SelectionMode = EStandardEditorSelectionMode::None;
	SetCursorVisible(false);
	StandardEditorEngineCamera->bCameraTranslating = true;
}

void FStandardEditorEngineCore::OnRightMouseButton_Release()
{
	if(SelectionMode == EStandardEditorSelectionMode::None && !bMouseMoved)
	{
		FHitResult Hit;
		if(StandardEditorEngineCamera->MakeCast(Hit))
		{
			bool bElementSelected;
			FStandardEditorStaticWorld::ParseHit(Hit, SelectedLocation, SelectedAxis, bElementSelected);
			FStandardEditorEngineUI::ShowContextMenu(&Map[SelectedLocation][SelectedAxis]);
			SetCursorVisible(true);
			
			SelectionMode = EStandardEditorSelectionMode::ContextMenu;
			StandardEditorEngineCamera->bCameraTranslating = false;
			return;
		}
	}
	
	// SelectionMode = EStandardEditorSelectionMode::None;
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraTranslating = false;
}
#pragma endregion

void FStandardEditorEngineCore::OnWorldChanged()
{
	FlushPersistentDebugLines(UPortalSolverStorage::World.Get()); SetMapChanged(true); UpdateConnections(); TestOnWorldChanged();
}

void FStandardEditorEngineCore::TestOnWorldChanged()
{
	for(auto [Location, _, Axis, Element] : Map)
	{
		if(!Element.bCachedVisible || Element.Class == EStandardEditorClass::Wall) continue;
		
		FStandardEditorDataSizeBox SizeBox = FStandardEditorEngineData::GetElementData(Element.Class).SizeBox;
		FStandardEditorDataSizeBox::DrawDebugSizeBox(UPortalSolverStorage::World.Get(), Location, Axis, SizeBox, FColor::Black);
	}
	
	// if(SelectionMode == EStandardEditorSelectionMode::Element || SelectionMode )
	
	/*
	if(SelectionMode == EStandardEditorSelectionMode::Element || SelectionMode == EStandardEditorSelectionMode::Face)
		DrawDebugBox(World.Get(), SelectedLocation.ToWorldLocation(SelectedAxis), FVector(45),
			FStandardEditorEngineWorld::CheckCollisionError(SelectedLocation, SelectedAxis) ? FColor::Red : FColor::Green, true);
			*/
	
	FStandardEditorStaticWorld::CheckCollisionErrors();
	
	/*
	for(auto [LocationA, _A, AxisA, ElementA] : Map)
	{
		if(!ElementA.bVisible || ElementA.Class == EStandardEditorClass::Wall) continue;
		FStandardEditorDataSizeBox SizeBoxA = FStandardEditorEngineData::GetElementData(ElementA.Class).SizeBox;
		
		for(auto [LocationB, _B, AxisB, ElementB] : Map)
		{
			if(!ElementB.bVisible || ElementB.Class == EStandardEditorClass::Wall) continue;
			if(&ElementA == &ElementB) continue;
			FStandardEditorDataSizeBox SizeBoxB = FStandardEditorEngineData::GetElementData(ElementB.Class).SizeBox;

			/*
			if(FStandardEditorDataSizeBox::CheckCollision(LocationA, AxisA, SizeBoxA, LocationB, AxisB, SizeBoxB))
			{
				DrawCollision(World.Get(), LocationA, AxisA, SizeBoxA, FColor::Red);
				continue;
			}
			// DrawDebugLine(World.Get(), LocationA.ToWorldLocation(), LocationB.ToWorldLocation(), Color, true);
			
			DrawCollision(World.Get(), LocationA, AxisA, SizeBoxA, FColor::Blue);
			#1#
			
			DrawDebugLine(World.Get(), LocationA.ToWorldLocation(), LocationB.ToWorldLocation(),
				FStandardEditorDataSizeBox::Intersects(LocationA, AxisA, SizeBoxA, LocationB, AxisB, SizeBoxB) ? FColor::Red : FColor::Blue, true);
		}
	}
	*/
	
}

void FStandardEditorEngineCore::Test()
{
	// FStandardEditorEngineWorld::CheckCollisionErrors();
	/*
	FIntVector Min = FIntVector(1, 0, 0);
	FIntVector Max = FIntVector(1, 1, 1);
	
	// DrawDebugLine(World.Get(), FVector::ZeroVector, FVector(Diretion) * 200, FColor::White, true);
	for(int i = 0; i < 6; ++i)
	{
		EStandardEditorAxis Axis = static_cast<EStandardEditorAxis>(i);
		FVector Start = FVector(StandardEditorUtilities::IndexToDirection(Axis)) * 0;
		FVector DirectionPos = FVector(Rotate(Min, Axis)) * 200;
		FVector SizePos = FVector(Rotate(Max, Axis)) * 200;
		DrawDebugLine(World.Get(), Start, Start + DirectionPos, FColor::Red, true);
		DrawDebugLine(World.Get(), Start + DirectionPos, Start + DirectionPos + SizePos, FColor::Blue, true);
	}
	*/
	
	/*
	for(auto [Location, _, Axis, Element] : Map)
	{
		if(!Element.bVisible || Element.Class == EStandardEditorClass::Wall) continue;
		
		FStandardEditorDataSizeBox SizeBox = FStandardEditorEngineData::GetElementData(Element.Class).SizeBox;
		DrawCollision(World.Get(), Location, Axis, SizeBox, Element.Class == EStandardEditorClass::DoorElement ?  FColor::Red : FColor::Blue);
		
		/*
		DrawDebugLine(World.Get(), Location.ToWorldLocation(), Location.ToWorldLocation() + FVector(Transformed.PointA) * 200, FColor::Blue, true);
		DrawDebugLine(World.Get(), Location.ToWorldLocation(), Location.ToWorldLocation() + FVector(Transformed.PointB) * 200, FColor::Blue, true);
		#1#
		
		/*
		DrawDebugBox(World,
			Location.ToWorldLocation() + SizeBox.GetCenter() * 200,
			(SizeBox.GetExtents() * 200) + 100, Element.Class == EStandardEditorClass::DoorElement ?  FColor::Red : FColor::Blue, true);
		#1#
	}
	*/
	
	/*
	FStandardEditorCoreElement& TargetElement = Map.Blocks[FStandardEditorCoreLocation::FromCoreLocation(FIntVector(0, 0, 0))][EStandardEditorAxis::NegativeX];
	const FStandardEditorData& TargetElementData = FStandardEditorEngineData::GetElementData(TargetElement.Class);
	
	for(auto [Location, _, Axis, Element] : Map)
	{
		if(!Element.bVisible || Element.Class == EStandardEditorClass::Wall) continue;
		if(&Element == &TargetElement) continue;
			
		const FStandardEditorData& ElementData = FStandardEditorEngineData::GetElementData(Element.Class);
			
		if(!FStandardEditorDataSizeBox::Intersects(
			FStandardEditorCoreLocation::FromCoreLocation(FIntVector(0, 0, 0)), EStandardEditorAxis::NegativeX, TargetElementData.SizeBox,
			Location, Axis, ElementData.SizeBox))
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Colliion error!");
			DrawDebugBox(World.Get(), Location.ToWorldLocation(), FVector(10), FColor::Red, true);
			return;
		}
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "All Good!");
	*/
	
	/*
	FVector RayOrigin, RayDirection;
	PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection);
	
	FVector ClosestPointOnRay, ClosestPointOnAxis;
	
	FVector AxisStart = FVector(0, 50, -50);
	FVector AxisEnd = FVector(200, 50, 50);
	
	FMath::SegmentDistToSegment(
		RayOrigin, RayOrigin + RayDirection * 1000,
		AxisStart, AxisEnd,
		ClosestPointOnRay,
		ClosestPointOnAxis
	);
	
	DrawDebugLine(World.Get(), AxisStart, AxisEnd, FColor::Red, true);
	DrawDebugPoint(World.Get(), ClosestPointOnRay, 16, FColor::Green, true);
	DrawDebugPoint(World.Get(), ClosestPointOnAxis, 16, FColor::Yellow, true);
	*/
	
	/*
	Map.Blocks.Remove(FIntVector(0, 0, 0));
	FStandardEditorEngineWorld::RecullingAndOtherBlocks(FIntVector(0, 0, 0));
	
	auto& Block =  Map.Blocks.Add(FIntVector(2, 0, 0));
	FStandardEditorEngineWorld::SetupBlockVisual(FIntVector(2, 0, 0), Block);
	FStandardEditorEngineWorld::RecullingAndOtherBlocks(FIntVector(2, 0, 0));
	*/
	
	// Map.Blocks.Remove(FIntVector(1, 0, 0));
	// FStandardEditorEngineWorld::RecullingOtherBlocks(FIntVector(1, 0, 0));
	
	/*
	// StandardEditorIO->Export("./Test.psm", Header, Map);
	for(const auto& [Location, StandardEditorBlock] : Map.Blocks)
		for(const FStandardEditorCoreElement& StandardEditorElement : StandardEditorBlock.Faces)
		{
			// if(StandardEditorElement.Class == EStandardEditorClass::Wall) continue;
			// if(StandardEditorElement.Class == EStandardEditorClass::Wall) continue;
			
			const FStandardEditorData StandardEditorElementData = FStandardEditorEngineData::GetElementData(StandardEditorElement.Class);
			// if(StandardEditorElementData.SizeBox.Size.IsZero() && StandardEditorElementData.SizeBox.Offset.IsZero()) continue;
			// DrawDebugBox(World.Get(), StandardEditorFaceComponent->GetLocation(), FVector(5), !StandardEditorElementData.SizeBox.Size.IsZero() ? FColor::Green : FColor::Red, true);
			
			for(uint8 Z = 0; Z < StandardEditorElementData.SizeBox.Size.Z; ++Z)
				for(uint8 Y = 0; Y < StandardEditorElementData.SizeBox.Size.Y; ++Y)
					for(uint8 X = 0; X < StandardEditorElementData.SizeBox.Size.X; ++X)
					{
						FIntVector CurrentPos(X, Y, Z);
						FVector CheckLocation = FVector(CurrentPos + StandardEditorElementData.SizeBox.Offset) + StandardEditorElement.GetLocation();
						DrawDebugBox(World.Get(), FVector(CurrentPos) * 200, FVector(5), FColor::Blue, true);
// FStandardEditorEngineGenerator::Build();

					}
		}
		*/
	
}

void FStandardEditorEngineCore::UpdateConnections()
{
	for(const auto& [Location, T__, T___, TargetElement] : Map)
		if(TargetElement.IsValidElement())
			DrawDebugString(UPortalSolverStorage::World.Get(), Location.ToWorldLocation(), FString::FromInt(TargetElement.GUID.Data), 0, FColor::Orange);
	
	for(auto It = Map.Connections.CreateIterator(); It; ++It)
	{
		FStandardEditorCoreLocation LocationFrom; EStandardEditorAxis AxisFrom;
		FStandardEditorCoreLocation LocationTo;   EStandardEditorAxis AxisTo;
		
		if(Map.FindByID(It->From, LocationFrom, AxisFrom) && Map.FindByID(It->To, LocationTo, AxisTo) &&
			Map[LocationFrom][AxisFrom].IsValidElement() && Map[LocationTo][AxisTo].IsValidElement())
		{
			FVector From = Map[LocationFrom][AxisFrom].FaceTransform.GetLocation();
			FVector To   = Map[LocationTo][AxisTo].FaceTransform.GetLocation();

			DrawDebugLine(UPortalSolverStorage::World.Get(), From, To, FColor::Red, true);
		}
		else
		{
			It.RemoveCurrent();
			continue;
		}
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "UpdateConnections");
}

void FStandardEditorEngineCore::SetCursorVisible(bool bVisible)
{
	UPortalSolverStorage::PlayerController->SetShowMouseCursor(bVisible);
    
	if(bVisible) 
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		UPortalSolverStorage::PlayerController->SetInputMode(InputMode);
	}
	else 
	{
		FInputModeGameOnly InputMode;
		UPortalSolverStorage::PlayerController->SetInputMode(InputMode);
	}
	
	FSlateApplication::Get().SetAllUserFocusToGameViewport();
}

void FStandardEditorEngineCore::SetMapChanged(bool bNewMapChanged)
{
	bMapChanged = bNewMapChanged;
	FStandardEditorEngineUI::UI_SE_HUD->TB_LevelName->SetText(FText::FromString(Header.Name + ".psm" + (bMapChanged ? "*" : "")));
}
