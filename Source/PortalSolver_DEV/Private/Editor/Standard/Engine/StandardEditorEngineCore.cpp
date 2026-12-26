// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

#include "Editor/Standard/Engine/StandardEditorEngineCamera.h"
#include "Editor/Standard/Engine/StandardEditorEngineIO.h"
#include "Editor/Standard/Static/StandardEditorStaticWorld.h"
#include "Editor/Standard/Engine/StandardEditorEngineGenerator.h"
#include "Editor/Standard/StandardEditorUtilities.h"
#include "EngineUtils.h"
#include "PortalSolverTemplates.h"
#include "Components/CanvasPanel.h"
#include "Components/LineBatchComponent.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "Components/WidgetInteractionComponent.h"
#include "Editor/Standard/StandardEditorStructures.h"
#include "Editor/Standard/Element/StandardEditorElementActor.h"
#include "Editor/Standard/Element/StandardEditorElementStructures.h"
#include "Editor/Standard/Engine/StandardEditorEngineUI.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/UI_SE_HUD.h"
#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_Base.h"
#include "GameCore/PortalSolver.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "Widgets/SViewport.h"

#define SE_LOG(Log) GEngine->AddOnScreenDebugMessage(-1, 6, FColor::Magenta, "[" __FUNCTION__ "] " Log)

void CheckCollision(TArray<FStandardEditorElement*>& OutStandardEditorElements, FBox InBox, const FStandardEditorElement* ExcludeStandardEditorElement = nullptr)
{
	FlushPersistentDebugLines(GPortalSolver->GetWorld());
	OutStandardEditorElements.Empty();
	
	for(auto& [GUID, TargetStandardEditorElement] : FStandardEditorEngineCore::Map.ElementMap.Elements)
	{
		if(ExcludeStandardEditorElement && ExcludeStandardEditorElement == &TargetStandardEditorElement) continue;
		
		uint8 i = 0;
		while(true)
		{
			FBox TargetCollisionBox = TargetStandardEditorElement.GetCollisionBox(i);
			if(!TargetCollisionBox.IsValid) break;
			
			TargetCollisionBox.Min += FVector(0.01f);
			TargetCollisionBox.Max -= FVector(0.01f);
			
			if(InBox.Intersect(TargetCollisionBox))
			{
				DrawDebugBox(GPortalSolver->GetWorld(), InBox.GetCenter(), InBox.GetExtent(), FColor::Red, true);
				DrawDebugBox(GPortalSolver->GetWorld(), TargetCollisionBox.GetCenter(), TargetCollisionBox.GetExtent(), FColor::Orange, true);
				OutStandardEditorElements.Add(&TargetStandardEditorElement);
				// return &TargetStandardEditorElement;
			}
			
			DrawDebugBox(GPortalSolver->GetWorld(), TargetCollisionBox.GetCenter(), TargetCollisionBox.GetExtent(), FColor::Blue, true);
			++i;
		}
	}

	if(OutStandardEditorElements.IsEmpty())
		DrawDebugBox(GPortalSolver->GetWorld(), InBox.GetCenter(), InBox.GetExtent(), FColor::Blue, true);
	
	// return nullptr;
}

bool CheckCollision(FBox InBox, const FStandardEditorElement* ExcludeStandardEditorElement = nullptr)
{
	TArray<FStandardEditorElement*> StandardEditorElements;
	CheckCollision(StandardEditorElements, InBox, ExcludeStandardEditorElement);
	return !StandardEditorElements.IsEmpty();
}

bool CheckCollisionTheoretical(FStandardEditorElement* InStandardEditorElement, EPortalSolverClass InClass, FStandardEditorLocation InLocation, EStandardEditorAxis InAxis, uint8 InMagicNumber)
{
	FlushPersistentDebugLines(GPortalSolver->GetWorld());
	
	uint8 i = 0;
	while(true)
	{
		FBox InCollisionBox = FStandardEditorElement::GetCollisionBoxAt(i, InClass, InLocation, InAxis, InMagicNumber);
		if(!InCollisionBox.IsValid) break;
		
		InCollisionBox.Min += FVector(0.01f);
		InCollisionBox.Max -= FVector(0.01f);
		
		for(auto& [GUID, TargetStandardEditorElement] : FStandardEditorEngineCore::Map.ElementMap.Elements)
		{
			if(&TargetStandardEditorElement == InStandardEditorElement) continue;
			
			uint8 g = 0;
			while(true)
			{
				FBox TargetCollisionBox = TargetStandardEditorElement.GetCollisionBox(g);
				if(!TargetCollisionBox.IsValid) break;
				
				TargetCollisionBox.Min += FVector(0.01f);
				TargetCollisionBox.Max -= FVector(0.01f);
				
				if(InCollisionBox.Intersect(TargetCollisionBox))
				{
					DrawDebugBox(GPortalSolver->GetWorld(), InCollisionBox.GetCenter(), InCollisionBox.GetExtent(), FColor::Red, true);
					DrawDebugBox(GPortalSolver->GetWorld(), TargetCollisionBox.GetCenter(), TargetCollisionBox.GetExtent(), FColor::Orange, true);
					return false;
				}
				
				DrawDebugBox(GPortalSolver->GetWorld(), TargetCollisionBox.GetCenter(), TargetCollisionBox.GetExtent(), FColor::Blue, true);
				++g;
			}
		}
		
		DrawDebugBox(GPortalSolver->GetWorld(), InCollisionBox.GetCenter(), InCollisionBox.GetExtent(), FColor::Blue, true);
		++i;
	}
	
	return true;
}

void FStandardEditorEngineCore::TravelToMainMenu()
{
	if(!bOnlyPlayGameMode)
	{
		if(FPortalSolverSettings::StandardEditor_Autosave)
			FStandardEditorEngineCore::ResolveSave(true);
		else
			if(FStandardEditorEngineCore::bMapChanged)
			{
				FUserInterfaceStatics::PushMenu(EUserMenu::SE_ESC_UnsaveWarning, false);
				return;
			}
	}
	
	FileName.Empty();
	Header.Empty();
	Map.Empty();
	
	UPortalSolver::LevelType = ELevelType::MainMenu;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::MainMenu);
}

void FStandardEditorEngineCore::TravelToStandardEditor()
{
	UPortalSolver::LevelType = ELevelType::StandardEditor;
	FLevelLoaderStatics::LoadLevelShort(ELevelName::StandardEditor);
}

void FStandardEditorEngineCore::TravelBack()
{
	bOnlyPlayGameMode ? TravelToMainMenu() : TravelToStandardEditor();
}

void FStandardEditorEngineCore::Initialize()
{
	FileName = "";
	Header = FStandardEditorHeader();
	Map = FStandardEditorMap();
	bMapChanged = false;
}

void FStandardEditorEngineCore::Deinitialize()
{
	if(FileName.IsEmpty() || !bMapChanged) return;
	FileName += "_AUTOSAVE";
	Header.Name += "";
	FStandardEditorEngineIO::Export();
}

void FStandardEditorEngineCore::InitializeToWorld()
{
	FStandardEditorEngineUI::Initialize();
	
	SelectionMode = EStandardEditorSelectionMode::None;
	Selected = FStandardEditorSelected();
	Actor = GPortalSolver->GetWorld()->SpawnActor<AActor>();
	
	FStandardEditorStaticWorld::Initialize();
	
	for(auto& [GUID, StandardEditorElement] : Map.ElementMap.Elements)
	{
		StandardEditorElement.InitializeToWorld(GUID);
		StandardEditorElement.UpdateRegisters();
		StandardEditorElement.UpdateLocation();
	}
	
	UpdateConnections();
	SetMapChanged(false);
	
	if(TActorIterator<AStandardEditorEngineCamera> It(GPortalSolver->GetWorld()); It) StandardEditorEngineCamera = *It;
	else { SE_LOG("Failed to get StandardEditorEngineCamera!"); return; }
	StandardEditorEngineCamera->WidgetInteraction->ReleasePointerKey(EKeys::LeftMouseButton);
	
	SE_LOG("PINBALL_GAME_STATICS_AND_ELEMENTS!");
}

#pragma region StandardEditorEngineCamera
FVector2D FStandardEditorEngineCore::GetMousePosition()
{
	return GEngine->GameViewport->GetGameViewportWidget()->GetCachedGeometry().AbsoluteToLocal(FSlateApplication::Get().GetCursorPos());
}

void FStandardEditorEngineCore::OnMouseMove()
{
	/*
	if(FVector2D::DistSquared(FSlateApplication::Get().GetCursorPos(), FSlateApplication::Get().GetLastCursorPos()) > 8.f)
		bMouseMoved = true;
	*/
	
	/*
	// TODO SE: Рассмотреть вариант использования сферы для ограничения радиуса камеры
	FVector Origin;
	FVector BoxExtent;
	Actor->GetActorBounds(false, Origin, BoxExtent);
	DrawDebugSphere(UPortalSolverStorage::World.Get(), Origin, BoxExtent.Size(), 32, FColor::Red, false);
	*/
	
	/*
	if(SelectionMode == EStandardEditorSelectionMode::Element || SelectionMode == EStandardEditorSelectionMode::Face)
		StandardEditorWorld->SelectBlock(Selected.BlockLocation, Selected.FaceIndex, false);
	*/
	
	/*
	if(SelectionMode == EStandardEditorSelectionMode::SpawnElement)
	{
		auto [GUID, StandardEditorElement] = FStandardEditorElement::Create();
		StandardEditorElement->SetLocation(Selected.Location, Selected.Axis);
			
		SelectionMode = EStandardEditorSelectionMode::None;
		SetCursorVisible(true);
		StandardEditorEngineCamera->bCameraRotating = false;
		return;
	}
	*/
	
	if(SelectionMode == EStandardEditorSelectionMode::SpawnElement)
	{
		FHitResult Hit;
		if(!StandardEditorEngineCamera->Cast(Hit, false)) return;
		FStandardEditorStaticWorld::ParseHit(Hit, Selected.Location, Selected.Axis);
		
		if(!CheckCollisionTheoretical(nullptr, Selected.Class, Selected.Location, Selected.Axis, 0)) return;
		if(!FStandardEditorElement::IsValidAxis(Selected.Class, Selected.Axis)) return;
		
		auto [GUID, StandardEditorElement] = FStandardEditorElement::CreateDefault(Selected.Class);
		Selected.ElementActor = StandardEditorElement->CachedActor.Get();
		Selected.Element = StandardEditorElement;
		Selected.Element->Location = Selected.Location;
		Selected.Element->Axis = Selected.Axis;
		Selected.Element->UpdateLocation();
		OnWorldChanged();
		
		SelectionMode = EStandardEditorSelectionMode::MoveElement;
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::ChangingSizeIncerementOrDecrement)
	{
		FHitResult Hit;
		if(!StandardEditorEngineCamera->Cast(Hit, false, Selected.ElementActor)) return;
		
		FStandardEditorLocation NewSelectedLocation; EStandardEditorAxis NewSelectedAxis;
		FStandardEditorStaticWorld::ParseHit(Hit, NewSelectedLocation, NewSelectedAxis);
		
		Selected.Size = NewSelectedLocation - Selected.Location;
		// Selected.bSizeIsVolume = NewSelectedAxis != Selected.Axis || StandardEditorUtilities::AxisToDirectComponent(Selected.Axis, Selected.Size) != 0;
		
		UpdateWidgetComponentTransform();
		
		return;
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::DoIncerementOrDecrement)
	{
		FVector RayOrigin, RayDirection;
		if(!UPortalSolver::PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection)) return;
		
		constexpr float Delta = 105;
		const FVector AxisIncrement = IncrementOrDecrementStartLocation + FVector(StandardEditorUtilities::AxisToDirection(Selected.Axis) * (- Delta));
		const FVector AxisDecrement = IncrementOrDecrementStartLocation + FVector(StandardEditorUtilities::AxisToDirection(Selected.Axis) * (+ Delta));
		
		FVector ClosestPointOnRay, ClosestPointOnAxis;
		FMath::SegmentDistToSegment(
			RayOrigin, RayOrigin + (RayDirection * STANDARD_EDITOR_CAMERA_HIT_DISTANCE),
			AxisIncrement, AxisDecrement,
			ClosestPointOnRay,
			ClosestPointOnAxis
		);
		
		DrawDebugLine (GPortalSolver->GetWorld(), AxisIncrement, AxisDecrement, FColor::Yellow);
		DrawDebugPoint(GPortalSolver->GetWorld(), ClosestPointOnAxis, 16, FColor::Yellow);
		DrawDebugPoint(GPortalSolver->GetWorld(), AxisIncrement, 16, FColor::Red);
		DrawDebugPoint(GPortalSolver->GetWorld(), AxisDecrement, 16, FColor::Blue);
		
		if(ClosestPointOnAxis.Equals(AxisIncrement, 0.1f)) { Increment(); SE_LOG("Increment"); return; }
		if(ClosestPointOnAxis.Equals(AxisDecrement, 0.1f)) { Decrement(); SE_LOG("Decrement"); return; }
		return;
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::MoveElement)
	{
		FHitResult Hit;
		if(!StandardEditorEngineCamera->Cast(Hit, false, Selected.ElementActor)) return;
		
		FStandardEditorLocation NewSelectedLocation; EStandardEditorAxis NewSelectedAxis;
		FStandardEditorStaticWorld::ParseHit(Hit, NewSelectedLocation, NewSelectedAxis);
		
		if(Selected.Location == NewSelectedLocation && Selected.Axis == NewSelectedAxis) return;
		Selected.Location = NewSelectedLocation;
		Selected.Axis = NewSelectedAxis;
		
		if(!CheckCollisionTheoretical(Selected.Element, Selected.Element->Class, Selected.Location, Selected.Axis, Selected.Element->MagicNumber)) return;
		if(!Selected.Element->IsValidAxis(NewSelectedAxis)) return;
		
		if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Selected.Element->Location])
			(*StandardEditorStaticBlock)[Selected.Element->Axis].ResetMeshAndTransform(Selected.Element->Location, Selected.Element->Axis);
		
		Selected.Element->Location = Selected.Location;
		Selected.Element->Axis = Selected.Axis;
		Selected.Element->UpdateLocation();
		OnWorldChanged();
		
		DrawDebugBox(GPortalSolver->GetWorld(), FVector(Selected.Location), FVector(100), FColor::Yellow);
		
		return;
	}
}

void FStandardEditorEngineCore::Increment()
{
	// Collision
	TArray<FStandardEditorElement*> CollidedStandardEditorElements;
	CheckCollision(CollidedStandardEditorElements, FBoxCenterAndExtent(FVector(Selected.Location + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f).GetBox());
	for(const FStandardEditorElement* CollidedStandardEditorElement : CollidedStandardEditorElements)
	{
		if(!CollidedStandardEditorElement) continue;
		
		// if(Selected.bSizeIsVolume || !Selected.Size.IsZero()) return;
		if(CollidedStandardEditorElement->Location != Selected.Location || CollidedStandardEditorElement->Axis != Selected.Axis) return;
		if((*Map.StaticMap[Selected.Location])[StandardEditorUtilities::AxisToInvertedAxis(Selected.Axis)].bCachedVisibility) return;
		
		if(CheckCollision(FBoxCenterAndExtent(FVector(Selected.Location - StandardEditorUtilities::AxisToDirection(Selected.Axis) * 200 + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f).GetBox(), CollidedStandardEditorElement)) return;
	}
	
	const int64 StepX = (Selected.Size.X >= 0) ? 200 : -200;
	const int64 StepY = (Selected.Size.Y >= 0) ? 200 : -200;
	const int64 StepZ = (Selected.Size.Z >= 0) ? 200 : -200;
	
	for(int64 DeltaX = 0; StepX > 0 ? DeltaX <= Selected.Size.X : DeltaX >= Selected.Size.X; DeltaX += StepX)
		for(int64 DeltaY = 0; StepY > 0 ? DeltaY <= Selected.Size.Y : DeltaY >= Selected.Size.Y; DeltaY += StepY)
			for(int64 DeltaZ = 0; StepZ > 0 ? DeltaZ <= Selected.Size.Z : DeltaZ >= Selected.Size.Z; DeltaZ += StepZ)
			{
				const FStandardEditorLocation Location = Selected.Location + FStandardEditorLocation(DeltaX, DeltaY, DeltaZ);
				if(FStandardEditorStaticBlock* StandardEditorStaticBlock = Map.StaticMap.StaticBlocks.Find(Location))
				{
					StandardEditorStaticBlock->Destroy();
					Map.StaticMap.StaticBlocks.Remove(Location);
				}
				
				FStandardEditorStaticWorld::CullBlock(Location, false, true);
			}
	
	// if(!Selected.bSizeIsVolume)
	// {
	const FStandardEditorLocation Offset = StandardEditorUtilities::AxisToDirection(Selected.Axis) * 200;
	Selected.Location -= Offset;
	IncrementOrDecrementStartLocation -= FVector(Offset);
	
	for(FStandardEditorElement* CollidedStandardEditorElement : CollidedStandardEditorElements)
		if(CollidedStandardEditorElement)
			CollidedStandardEditorElement->Location -= Offset;
	
	for(auto& Element : FStandardEditorEngineCore::Map.ElementMap.Elements)
		Element.Value.UpdateLocation();
	// }
	
	UpdateWidgetComponentTransform();
	OnWorldChanged();
}

void FStandardEditorEngineCore::Decrement()
{
	// Collision
	// if(!Selected.bSizeIsVolume)
	// {
	for(uint8 i = 0; i < 4; ++i)
	{
		const EStandardEditorAxis Axis = StandardEditorUtilities::AxisToAdjacentAxis(Selected.Axis, i);
		const FStandardEditorLocation Location = Selected.Location + (StandardEditorUtilities::AxisToDirection(Selected.Axis) + StandardEditorUtilities::AxisToDirection(Axis)) * 200;
		TArray<FStandardEditorElement*> CollidedAdjacentStandardEditorElements;
		CheckCollision(CollidedAdjacentStandardEditorElements, FBoxCenterAndExtent(FVector(Location + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f).GetBox());
		const EStandardEditorAxis InvertedAxis = StandardEditorUtilities::AxisToInvertedAxis(Axis);
		for(const auto& CollidedAdjacentStandardEditorElement : CollidedAdjacentStandardEditorElements)
			if(CollidedAdjacentStandardEditorElement && CollidedAdjacentStandardEditorElement->Location == Location && CollidedAdjacentStandardEditorElement->Axis == InvertedAxis) return;
	}
	// }
	
	TArray<FStandardEditorElement*> CollidedStandardEditorElements;
	CheckCollision(CollidedStandardEditorElements, FBoxCenterAndExtent(FVector(Selected.Location + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f).GetBox());
	bool bNeedReturn = false;
	CollidedStandardEditorElements.RemoveAllSwap([&bNeedReturn](const FStandardEditorElement* CollidedStandardEditorElement)
	{
		if(!CollidedStandardEditorElement) return false;
		
		if(CollidedStandardEditorElement->Location != Selected.Location || CollidedStandardEditorElement->Axis != Selected.Axis)
			return true;
		
		if(Map.StaticMap[Selected.Location + StandardEditorUtilities::AxisToDirection(Selected.Axis) * 400])
			bNeedReturn = true;
		
		return false;
	});
	if(bNeedReturn) return;
	
	/*
	for(const FStandardEditorElement* CollidedStandardEditorElement : CollidedStandardEditorElements)
	{
		
		// if(Selected.bSizeIsVolume || !Selected.Size.IsZero()) return;
		else
			CollidedStandardEditorElements.Remove(CollidedStandardEditorElement);
	}
	*/
	
	for(const FStandardEditorElement* CollidedStandardEditorElement : CollidedStandardEditorElements)
		if(CheckCollision(FBoxCenterAndExtent(FVector(Selected.Location + StandardEditorUtilities::AxisToDirection(Selected.Axis) * 200 + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f).GetBox(), CollidedStandardEditorElement)) return;
	
	const int64 StepX = (Selected.Size.X >= 0) ? 200 : -200;
	const int64 StepY = (Selected.Size.Y >= 0) ? 200 : -200;
	const int64 StepZ = (Selected.Size.Z >= 0) ? 200 : -200;
	const FStandardEditorLocation Offset = StandardEditorUtilities::AxisToDirection(Selected.Axis) * 200;
	
	for(int64 DeltaX = 0; StepX > 0 ? DeltaX <= Selected.Size.X : DeltaX >= Selected.Size.X; DeltaX += StepX)
		for(int64 DeltaY = 0; StepY > 0 ? DeltaY <= Selected.Size.Y : DeltaY >= Selected.Size.Y; DeltaY += StepY)
			for(int64 DeltaZ = 0; StepZ > 0 ? DeltaZ <= Selected.Size.Z : DeltaZ >= Selected.Size.Z; DeltaZ += StepZ)
			{
				const FStandardEditorLocation Location = Selected.Location + Offset + FStandardEditorLocation(DeltaX, DeltaY, DeltaZ);
				if(!Map.StaticMap.StaticBlocks.Contains(Location))
				{
					FStandardEditorStaticBlock& StandardEditorStaticBlock = Map.StaticMap.StaticBlocks.Emplace(Location, FStandardEditorStaticBlock());
					StandardEditorStaticBlock.SpawnOutline(Location);
				}
				
				FStandardEditorStaticWorld::CullBlock(Location, true, true);
			}
	
	// if(!Selected.bSizeIsVolume)
	// {
	Selected.Location += Offset;
	IncrementOrDecrementStartLocation += FVector(Offset);
	
	for(FStandardEditorElement* CollidedStandardEditorElement : CollidedStandardEditorElements)
		if(CollidedStandardEditorElement)
			CollidedStandardEditorElement->Location += Offset;
	
	for(auto& Element : FStandardEditorEngineCore::Map.ElementMap.Elements)
		Element.Value.UpdateLocation();
	// }
	
	UpdateWidgetComponentTransform();
	OnWorldChanged();
}

void FStandardEditorEngineCore::Delete()
{
	if(SelectionMode != EStandardEditorSelectionMode::SelectChangeElement) return;
	if(!Selected.Element->IsRemovable()) return;
	
	if(UWidgetComponent* WidgetComponentPtr = WidgetComponent.Get())
	{
		WidgetComponentPtr->DestroyComponent();
		WidgetComponent = nullptr;
	}
	
	Map.ElementMap.Elements.Remove(Selected.ElementActor->GUID);
	Selected.ElementActor->Destroy();
	if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Selected.Element->Location])
		(*StandardEditorStaticBlock)[Selected.Element->Axis].ResetMeshAndTransform(Selected.Element->Location, Selected.Element->Axis);
	
	SelectionMode = EStandardEditorSelectionMode::None;
	OnWorldChanged();
}
#pragma endregion

#pragma region StandardEditorEngineWorld
void FStandardEditorEngineCore::OnCollisionErrorCallback(const FStandardEditorLocation& Location, EStandardEditorAxis Axis)
{
	// DrawDebugBox(UPortalSolverStorage::World.Get(), Location.ToWorldLocation(Axis), FVector(35), FColor::Red, true);
}
#pragma endregion

#pragma region StandardEditorEngineUI
void FStandardEditorEngineCore::OnStaticContextMenuValueChanged(EPortalSolverMaterial InMaterial)
{
	const int64 StepX = (Selected.Size.X >= 0) ? 200 : -200;
	const int64 StepY = (Selected.Size.Y >= 0) ? 200 : -200;
	const int64 StepZ = (Selected.Size.Z >= 0) ? 200 : -200;
	
	for(int64 DeltaX = 0; StepX > 0 ? DeltaX <= Selected.Size.X : DeltaX >= Selected.Size.X; DeltaX += StepX)
		for(int64 DeltaY = 0; StepY > 0 ? DeltaY <= Selected.Size.Y : DeltaY >= Selected.Size.Y; DeltaY += StepY)
			for(int64 DeltaZ = 0; StepZ > 0 ? DeltaZ <= Selected.Size.Z : DeltaZ >= Selected.Size.Z; DeltaZ += StepZ)
			{
				const FStandardEditorLocation Location = Selected.Location + FStandardEditorLocation(DeltaX, DeltaY, DeltaZ);
				if(FStandardEditorStaticBlock* StandardEditorStaticBlock = Map.StaticMap.StaticBlocks.Find(Location))
				{
					
					/*
					if(Selected.bSizeIsVolume)
					{
						for(uint8 i = 0; i < 6; ++i)
						{
							(*StandardEditorStaticBlock)[static_cast<EStandardEditorAxis>(i)].Material = InMaterial;
							(*StandardEditorStaticBlock)[static_cast<EStandardEditorAxis>(i)].UpdateMaterial();
						}
					}
					else
					{
					*/
					(*StandardEditorStaticBlock)[Selected.Axis].Material = InMaterial;
					(*StandardEditorStaticBlock)[Selected.Axis].UpdateMaterial();
					// }
				}
			}
}

void FStandardEditorEngineCore::OnElementContextMenuValueChanged()
{
	if(SelectionMode == EStandardEditorSelectionMode::ContextMenuElement)
		Selected.Element->UpdateRegisters();
}

void FStandardEditorEngineCore::OnContextMenuConnect()
{
	FStandardEditorEngineUI::UI_SE_ContextMenu->RemoveFromParent();
	FStandardEditorEngineUI::UI_SE_ContextMenu = nullptr;
	
	SelectionMode = EStandardEditorSelectionMode::ConnectElement;
	SE_LOG("OnContextMenuConnectTo");
}

void FStandardEditorEngineCore::OnSpawnMenuElementSelected(EPortalSolverClass InClass)
{
	FStandardEditorEngineUI::UI_SE_HUD->TryCloseSpawnMenu();
	Selected.Class = InClass;
	SelectionMode = EStandardEditorSelectionMode::SpawnElement;
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraRotating = false;
	
	if(UWidgetComponent* WidgetComponentPtr = WidgetComponent.Get())
		WidgetComponentPtr->DestroyComponent();
}

void FStandardEditorEngineCore::OnElementSelectMagicNumberChanged(uint8 InMagicNumber)
{
	if(!Selected.Element || !CheckCollisionTheoretical(Selected.Element, Selected.Element->Class, Selected.Element->Location, Selected.Element->Axis, InMagicNumber)) return;
	
	Selected.Element->MagicNumber = InMagicNumber;
	Selected.Element->UpdateLocation();
	OnWorldChanged();
}
#pragma endregion

#pragma region External
void FStandardEditorEngineCore::Build()
{
	if(UPortalSolver::LevelName != ELevelName::NagatoWorld)
		bOnlyPlayGameMode = UPortalSolver::LevelName == ELevelName::MainMenu;
		
	if(UPortalSolver::LevelName == ELevelName::MainMenu)
	{
		FStandardEditorStaticWorld::Initialize();
		for(auto& [GUID, StandardEditorElement] : Map.ElementMap.Elements)
		{
			StandardEditorElement.InitializeToWorld(GUID);
			StandardEditorElement.UpdateLocation();
		}
	}
	
	FStandardEditorEngineGenerator::Build();
}

void FStandardEditorEngineCore::ResolveSave(bool bSave)
{
	if(bSave) FStandardEditorEngineIO::Export();
	SetMapChanged(false);
	bSave ? SE_LOG("Saving...") : SE_LOG("Save cancelled!");
}
#pragma endregion

#pragma region Mouse
void FStandardEditorEngineCore::OnMouseButton(EMouseButton MouseButton, bool bPressed)
{
	if(bPressed)
		CachedPressedMousePosition = GetMousePosition();
	
	if(UUI_SE_ContextMenu* UUI_SE_ContextMenuPtr = FStandardEditorEngineUI::UI_SE_ContextMenu.Get())
	{
		if(UUI_SE_ContextMenuPtr && IsValid(UUI_SE_ContextMenuPtr) && UUI_SE_ContextMenuPtr->IsInViewport())
		{
			if(UUI_SE_ContextMenuPtr->GetCachedGeometry().IsUnderLocation(FSlateApplication::Get().GetCursorPos())) return;
			UUI_SE_ContextMenuPtr->RemoveFromParent();
			FStandardEditorEngineUI::UI_SE_ContextMenu = nullptr;
			
			if(SelectionMode == EStandardEditorSelectionMode::ContextMenuElement) SelectionMode = EStandardEditorSelectionMode::None;
			if(SelectionMode == EStandardEditorSelectionMode::ContextMenuStatic ) SelectionMode = EStandardEditorSelectionMode::SelectIncerementOrDecrement;
		}
	}
	
	if(bPressed && FStandardEditorEngineUI::UI_SE_HUD->CP_SpawnMenu->GetCachedGeometry().IsUnderLocation(FSlateApplication::Get().GetCursorPos()))
		return;
	
	EStandardEditorSelectionMode SelectionModeBefore = SelectionMode;
	if(SelectionMode == EStandardEditorSelectionMode::DoIncerementOrDecrement) SelectionMode = EStandardEditorSelectionMode::SelectIncerementOrDecrement;
	if(SelectionMode == EStandardEditorSelectionMode::SelectChangeElement) SelectionMode = EStandardEditorSelectionMode::None;
	if(SelectionMode == EStandardEditorSelectionMode::MoveElement) SelectionMode = EStandardEditorSelectionMode::None;
	if(SelectionMode == EStandardEditorSelectionMode::ChangeElement)
	{
		SelectionMode = EStandardEditorSelectionMode::SelectChangeElement;
		StandardEditorEngineCamera->WidgetInteraction->ReleasePointerKey(EKeys::LeftMouseButton);
	}
	
	bPressed ? StandardEditorEngineCamera->WidgetInteraction->PressPointerKey(EKeys::LeftMouseButton) : StandardEditorEngineCamera->WidgetInteraction->ReleasePointerKey(EKeys::LeftMouseButton);
	
	if(bPressed)
	{
		const bool bIsOverFocusableWidget = StandardEditorEngineCamera->WidgetInteraction->IsOverFocusableWidget();
		
		if(!bIsOverFocusableWidget || !StandardEditorEngineCamera->IsCastWidget())
		{
			if(UWidgetComponent* WidgetComponentPtr = WidgetComponent.Get())
			{
				FlushPersistentDebugLines(GPortalSolver->GetWorld());
				WidgetComponentPtr->DestroyComponent();
				WidgetComponent = nullptr;
			}
			
			if(SelectionMode == EStandardEditorSelectionMode::SelectIncerementOrDecrement) SelectionMode = EStandardEditorSelectionMode::None;
			if(SelectionMode == EStandardEditorSelectionMode::SelectChangeElement) SelectionMode = EStandardEditorSelectionMode::None;
		}
		
		if(bIsOverFocusableWidget)
		{
			if(SelectionMode == EStandardEditorSelectionMode::SelectIncerementOrDecrement)
			{
				FHitResult Hit;
				IncrementOrDecrementStartLocation = StandardEditorEngineCamera->Cast(Hit, false, Selected.ElementActor) ? Hit.ImpactPoint : FVector(Selected.Location);
				SelectionMode = EStandardEditorSelectionMode::DoIncerementOrDecrement;
			}
		
			if(SelectionMode == EStandardEditorSelectionMode::SelectChangeElement) SelectionMode = EStandardEditorSelectionMode::ChangeElement;
			
			SetCursorVisible(true);
			StandardEditorEngineCamera->bCameraRotating = false;
			return;
		}
	}
	
	EStandardEditorSelectionMode SelectionModeMiddle = SelectionMode;
	
	switch(MouseButton)
	{
	case EMouseButton::Left:
		bPressed ? OnLeftMouseButtonPress() : OnLeftMouseButtonRelease();
		break;
	case EMouseButton::Right:
		bPressed ? OnRightMouseButtonPress() : OnRightMouseButtonRelease();
		break;
	case EMouseButton::Middle:
		bPressed ? OnMiddleMouseButtonPress() : OnMiddleMouseButtonRelease();
		break;
	}
	
	SE_LOG(+ FString::Printf(TEXT("SelectionMode: Before: %d | Middle: %d | After: %d"), (int32)SelectionModeBefore, (int32)SelectionModeMiddle, (int32)SelectionMode));
}

void FStandardEditorEngineCore::OnLeftMouseButtonPress()
{
	FHitResult Hit;
	if(!StandardEditorEngineCamera->Cast(Hit, true))
	{
		SelectionMode = EStandardEditorSelectionMode::None;
		SetCursorVisible(false);
		StandardEditorEngineCamera->bCameraRotating = true;
		return;
	}
	
	if(AStandardEditorElementActor* TargetStandardEditorElementActor = Cast<AStandardEditorElementActor>(Hit.GetActor()))
	{
		if(FStandardEditorElement* TargetStandardEditorElement = FStandardEditorEngineCore::Map.ElementMap[TargetStandardEditorElementActor->GUID])
		{
			if(SelectionMode == EStandardEditorSelectionMode::ConnectElement)
			{
				if(TargetStandardEditorElementActor != Selected.ElementActor)
				{
					// Input = 1 (01), Output = 2 (10) => Их побитовая ИЛИ должна давать 3 (11)
					if((static_cast<uint8>(Selected.Element->GetConnectionDirection()) | static_cast<uint8>((*TargetStandardEditorElement).GetConnectionDirection())) == 3)
					{
						TPair<FStandardEditorGUID, FStandardEditorGUID> Connection = Selected.Element->GetConnectionDirection() == EStandardEditorConnectionDirection::Output
							? TPair<FStandardEditorGUID, FStandardEditorGUID>{Selected.ElementActor->GUID, TargetStandardEditorElementActor->GUID}
						: TPair<FStandardEditorGUID, FStandardEditorGUID>{TargetStandardEditorElementActor->GUID, Selected.ElementActor->GUID};
					
						if(Map.Connections.Contains(Connection)) Map.Connections.Remove(Connection);
						else Map.Connections.Add(Connection);
						OnWorldChanged();
					
						SelectionMode = EStandardEditorSelectionMode::None;
						return;
					}
				}
				
				SelectionMode = EStandardEditorSelectionMode::None;
			}
			
			Selected.ElementActor = TargetStandardEditorElementActor;
			Selected.Element = TargetStandardEditorElement;
			
			SE_LOG(+ FString::Printf(TEXT("Hit: Element | Location: %s | Axis: %d"), *Selected.Element->Location.ToString(), (int32)Selected.Element->Axis));
			
			SelectionMode = EStandardEditorSelectionMode::MoveElement;
			SetCursorVisible(true);
			StandardEditorEngineCamera->bCameraRotating = false;
		}
		return;
	}
	
	FStandardEditorStaticWorld::ParseHit(Hit, Selected.Location, Selected.Axis);
	SE_LOG(+ FString::Printf(TEXT("Hit: Static | Location: %s | Axis: %d"), *Selected.Location.ToString(), (int32)Selected.Axis));
	// DrawDebugBox(UPortalSolverStorage::World.Get(), FVector(Selected.Location + StandardEditorUtilities::AxisToDirection(Selected.Axis) * 100), FVector(10), FColor::Red, false, 2.f);
	
	if(SelectionMode == EStandardEditorSelectionMode::None)
	{
		WidgetComponent = NewObject<UWidgetComponent>(Actor.Get());
		WidgetComponent->RegisterComponent();
		Selected.Size = FStandardEditorLocation(0);
		// Selected.bSizeIsVolume = false;
		UpdateWidgetComponentTransform();
		WidgetComponent->SetDrawSize(FVector2D(200));
		WidgetComponent->SetWidgetClass(PortalSolverTemplates::LoadClass<UUserWidget>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Static_Select.BP_UI_SE_Static_Select_C"));
		
		SelectionMode = EStandardEditorSelectionMode::ChangingSizeIncerementOrDecrement;
	}
	
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraRotating = false;
}

void FStandardEditorEngineCore::OnLeftMouseButtonRelease()
{
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraRotating = false;
	
	if(!IsMouseMoved() && Selected.Element && Selected.ElementActor)
	{
		FHitResult Hit;
		if(StandardEditorEngineCamera->Cast(Hit, true) && Hit.GetActor() == Selected.ElementActor)
		{
			Selected.Class = Selected.Element->Class;
			Selected.Location = Selected.Element->Location;
			Selected.Axis = Selected.Element->Axis;
			Selected.GUID = Selected.ElementActor->GUID;
			
			TSubclassOf<UUI_SE_Element_Select_Base> SelectWidget;
			if(Selected.Element->GetSelectWidget(SelectWidget))
			{
				WidgetComponent = NewObject<UWidgetComponent>(Actor.Get());
				WidgetComponent->RegisterComponent();
				FTransform WidgetComponentTransform = StandardEditorUtilities::AxisToTransform(Selected.Axis, Selected.Location, 60);
				WidgetComponentTransform.SetRotation(WidgetComponentTransform.GetRotation() * FRotator(90, 0, 0).Quaternion());
				WidgetComponent->SetWorldTransform(WidgetComponentTransform);
				WidgetComponent->SetDrawSize(FVector2D(200));
				WidgetComponent->SetWidgetClass(SelectWidget);
				WidgetComponent->InitWidget();
				Cast<UUI_SE_Element_Select_Base>(WidgetComponent->GetUserWidgetObject())->InitializeResultData(Selected.Element->MagicNumber);
				
				StandardEditorEngineCamera->WidgetInteraction->ReleasePointerKey(EKeys::LeftMouseButton);
			}
			
			SelectionMode = EStandardEditorSelectionMode::SelectChangeElement;
		}
	}
	
	if(SelectionMode == EStandardEditorSelectionMode::ChangingSizeIncerementOrDecrement) SelectionMode = EStandardEditorSelectionMode::SelectIncerementOrDecrement;
}

void FStandardEditorEngineCore::OnRightMouseButtonPress()
{
	SetCursorVisible(false);
	StandardEditorEngineCamera->bCameraTranslating = true;
}

void FStandardEditorEngineCore::OnRightMouseButtonRelease()
{
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraTranslating = false;
	
	if(!IsMouseMoved())
	{
		FHitResult Hit;
		if(StandardEditorEngineCamera->Cast(Hit, true))
		{
			FStandardEditorEngineUI::InitializeContextMenu();
			
			if(Selected.ElementActor = Cast<AStandardEditorElementActor>(Hit.GetActor()); Selected.ElementActor)
			{
				if(FStandardEditorElement* StandardEditorElement = FStandardEditorEngineCore::Map.ElementMap[Selected.ElementActor->GUID])
				{
					SE_LOG("Context Menu: Element");
					
					Selected.Element = StandardEditorElement;
					Selected.Element->InitializeContextMenu();
					
					SelectionMode = EStandardEditorSelectionMode::ContextMenuElement;
				}
			}
			else
			{
				SE_LOG("Context Menu: Static");
				
				if(SelectionMode != EStandardEditorSelectionMode::SelectIncerementOrDecrement)
				{
					FStandardEditorStaticWorld::ParseHit(Hit, Selected.Location, Selected.Axis);
				
					WidgetComponent = NewObject<UWidgetComponent>(Actor.Get());
					WidgetComponent->RegisterComponent();
					Selected.Size = FStandardEditorLocation(0);
					// Selected.bSizeIsVolume = false;
					UpdateWidgetComponentTransform();
					WidgetComponent->SetDrawSize(FVector2D(200));
					WidgetComponent->SetWidgetClass(PortalSolverTemplates::LoadClass<UUserWidget>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Static_Select.BP_UI_SE_Static_Select_C"));
				}
				
				if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Selected.Location])
					FStandardEditorEngineUI::UI_SE_ContextMenu->InitializeFromStaticFace((*StandardEditorStaticBlock)[Selected.Axis]);
				
				SelectionMode = EStandardEditorSelectionMode::ContextMenuStatic;
			}
		}
	}
}

void FStandardEditorEngineCore::OnMiddleMouseButtonPress()
{
	SetCursorVisible(false);
	StandardEditorEngineCamera->bCameraRotating = !bShift;
	StandardEditorEngineCamera->bCameraTranslating = bShift;
}

void FStandardEditorEngineCore::OnMiddleMouseButtonRelease()
{
	SetCursorVisible(true);
	StandardEditorEngineCamera->bCameraRotating = false;
	StandardEditorEngineCamera->bCameraTranslating = false;
}
#pragma endregion

#pragma region Update
void FStandardEditorEngineCore::UpdateConnections()
{
	ULineBatchComponent* LineBatcher = GPortalSolver->GetWorld()->PersistentLineBatcher;
	if(LineBatcher) LineBatcher->Flush();
	
	for(auto It = Map.Connections.CreateIterator(); It; ++It)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::FromInt(It->Key) + " " + FString::FromInt(It->Value));
		
		FStandardEditorElement* StandardEditorElementPtrA = Map.ElementMap.Elements.Find(It->Key);
		FStandardEditorElement* StandardEditorElementPtrB = Map.ElementMap.Elements.Find(It->Value);
		
		if(!StandardEditorElementPtrA || !StandardEditorElementPtrB)
		{
			It.RemoveCurrent();
			continue;
		}
		
		LineBatcher->DrawLine(StandardEditorElementPtrA->CachedActor->GetActorLocation(), StandardEditorElementPtrB->CachedActor->GetActorLocation(), FColor::Red, SDPG_World, 0.f, 0.f);
		
		// TODO SE:
		// DrawDebugLine(GPortalSolver->GetWorld(), StandardEditorElementPtrA->CachedActor->GetActorLocation(), StandardEditorElementPtrB->CachedActor->GetActorLocation(), FColor::Red, true);
		
		/*
		if(ULineBatchComponent* LineBatcher = GPortalSolver->GetWorld()->LineBatcher)
		{
			LineBatcher->BatchedLines.Add(FBatchedLine(
				StandardEditorElementPtrA->CachedActor->GetActorLocation(),
				StandardEditorElementPtrB->CachedActor->GetActorLocation(),
				FColor::Red, -1.0f, 0.0f, 0
			));
		}
		*/
	}
	
	SE_LOG("UpdateConnections");
}
#pragma endregion

#pragma region Other
void FStandardEditorEngineCore::SetCursorVisible(bool bVisible)
{
	UPortalSolver::PlayerController->SetShowMouseCursor(bVisible);
    
	if(bVisible) 
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		UPortalSolver::PlayerController->SetInputMode(InputMode);
	}
	else 
	{
		FInputModeGameOnly InputMode;
		UPortalSolver::PlayerController->SetInputMode(InputMode);
	}
	
	FSlateApplication::Get().SetAllUserFocusToGameViewport();
}

void FStandardEditorEngineCore::SetMapChanged(bool bNewMapChanged)
{
	bMapChanged = bNewMapChanged;
	if(UUI_SE_HUD* UI_SE_HUD = FStandardEditorEngineUI::UI_SE_HUD.Get())
		UI_SE_HUD->TB_LevelName->SetText(FText::FromString(Header.Name + ".psm" + (bMapChanged ? "*" : "")));
}

void FStandardEditorEngineCore::UpdateWidgetComponentTransform() // Only for Static!
{
	UWidgetComponent* WidgetComponentPtr = WidgetComponent.Get();
	if(!WidgetComponentPtr) return;
	
	FlushPersistentDebugLines(GPortalSolver->GetWorld());
	
	/*
	if(Selected.bSizeIsVolume)
	{
		DrawDebugBox(GPortalSolver->GetWorld(), FVector(Selected.Location + Selected.Size / 2), FVector(Selected.Size / 2).GetAbs() + 100.f, FColor::Red, true);
	}
	else
	{
	*/
	FTransform WidgetComponentTransform = StandardEditorUtilities::AxisToTransform(Selected.Axis, Selected.Location + Selected.Size / 2, 99);
	WidgetComponentTransform.SetRotation(WidgetComponentTransform.GetRotation() * FRotator(90, 0, 0).Quaternion());
	WidgetComponentPtr->SetWorldTransform(WidgetComponentTransform);
	
	const FStandardEditorSize Size = StandardEditorUtilities::AxisToAdjacentComponents(Selected.Axis, Selected.Size);
	WidgetComponentPtr->SetDrawSize(FVector2D(Size.X, Size.Y).GetAbs() + 200.f);
	// }
	
	WidgetComponentPtr->SetHiddenInGame(/*Selected.bSizeIsVolume*/ false);
}

bool FStandardEditorEngineCore::IsMouseMoved()
{
	return FVector2D::DistSquared(CachedPressedMousePosition, GetMousePosition()) > 200.f;
}
#pragma endregion
