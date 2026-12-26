// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineData.h"

#include "PortalSolverUtilities.h"
#include "Editor/Standard/StandardEditorData.h"
#include "Editor/Standard/StandardEditorEnums.h"

#include "Elements/DoorElement.h"
#include "Elements/ButtonElement.h"
#include "Elements/EntryElevatorElement.h"
#include "Elements/ExitElevatorElement.h"
#include "Elements/LaserTXElement.h"
#include "Elements/LaserRXElement.h"
#include "Elements/LaserRelayElement.h"

void FStandardEditorEngineData::Initialize()
{
	// Wall
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::Wall)] = FStandardEditorData
	(
		FSoftClassPath(),
		{}, FTransform(FRotator(), FVector()),
		"/Game/Objects/StaticMeshes/SM_Face.SM_Face", FTransform(FRotator(-90, 0, 0), FVector()),
		{}, { FIntVector(0), FIntVector(0) },
		{}, "",
		EStandardEditorDataDirection::None, 0
	);
	
	// Elevators
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::EntryElevatorElement)] = FStandardEditorData
	(
		AEntryElevatorElement::StaticClass(),
		"/Game/Objects/Weapons/SolverHand/SM_SolverHand.SM_SolverHand", FTransform(FRotator(), FVector()),
		"/Game/Objects/StaticMeshes/SM_Door_Frame.SM_Door_Frame"      , FTransform(FRotator(), FVector(-25, 0, -100)),
		{}, { FIntVector(-1, 1, 1), FIntVector(-1, -1, -1) },
		{}, "",
		EStandardEditorDataDirection::None, 0
	);
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::ExitElevatorElement)] = FStandardEditorData
	(
		AExitElevatorElement::StaticClass(),
		"/Game/Objects/StaticMeshes/SM_Cube.SM_Cube"            , FTransform(FRotator(), FVector()),
		"/Game/Objects/StaticMeshes/SM_Door_Frame.SM_Door_Frame", FTransform(FRotator(), FVector(-25, 0, -100)),
		{}, { FIntVector(-1, 1, 1), FIntVector(-1, -1, -1) },
		{}, "",
		EStandardEditorDataDirection::Input, 1
	);
	
	// Basics
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::DoorElement)] = FStandardEditorData
	(
		ADoorElement::StaticClass(),
		"/Game/Objects/Elements/Door/SM_Door.SM_Door"           , FTransform(FRotator(), FVector(-25, 0, -100)),
		"/Game/Objects/StaticMeshes/SM_Door_Frame.SM_Door_Frame", FTransform(FRotator(), FVector(-25, 0, -100)),
		{}, {},
		{}, "Door",
		EStandardEditorDataDirection::Input, 0
	);
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::ButtonElement)] = FStandardEditorData
	(
		AButtonElement::StaticClass(),
		"/Game/Objects/Elements/Button/SM_Button.SM_Button", FTransform(FRotator(-90, 0, 0), FVector()),
		"/Game/Objects/StaticMeshes/SM_Face.SM_Face"       , FTransform(FRotator(-90, 0, 0), FVector()),
		{}, {},
		{}, "Button",
		EStandardEditorDataDirection::Output, 0
	);
	
	// Lasers
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::LaserTXElement)] = FStandardEditorData
	(
		ALaserTXElement::StaticClass(),
		"/Game/Objects/Elements/LaserTX/SM_LaserTX_Center.SM_LaserTX_Center", FTransform(FRotator(), FVector(-25, 0, 0)),
		"/Game/Objects/StaticMeshes/SM_Laser_Frame.SM_Laser_Frame"          , FTransform(FRotator(-90, 0, 0), FVector()),
		{}, { FIntVector(0), FIntVector(0) },
		{}, "Laser Emmiter",
		EStandardEditorDataDirection::Input, 1
	);
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::LaserRXElement)] = FStandardEditorData
	(
		ALaserRXElement::StaticClass(),
		"/Game/Objects/Elements/LaserRX/SM_LaserRX_Center.SM_LaserRX_Center", FTransform(FRotator(), FVector(-25, 0, 0)),
		"/Game/Objects/StaticMeshes/SM_Laser_Frame.SM_Laser_Frame"          , FTransform(FRotator(-90, 0, 0), FVector()),
		{}, { FIntVector(0), FIntVector(0) },
		{}, "Laser Reciever",
		EStandardEditorDataDirection::Output, 0
	);
	
	StandardEditorElementDatas[static_cast<uint8>(EStandardEditorClass::LaserRelayElement)] = FStandardEditorData
	(
		ALaserRelayElement::StaticClass(),
		"/Game/Objects/Elements/LaserRelay/SM_LaserRelay.SM_LaserRelay", FTransform(FRotator(-90, 0, 0), FVector()),
		"/Game/Objects/StaticMeshes/SM_Laser_Frame.SM_Laser_Frame"     , FTransform(FRotator(-90, 0, 0), FVector()),
		{}, { FIntVector(0), FIntVector(0) },
		{}, "Laser Relay",
		EStandardEditorDataDirection::Output, 0
	);
	
	// Materials
	
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_White_Small)]           = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Small.M_Wall_Small");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_White_Medium)]          = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Medium.M_Wall_Medium");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_White_Double)]          = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Double.M_Wall_Double");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_White_Big)]             = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Big.M_Wall_Big");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_White_AbsoluteScience)] = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_AbsoluteScience.M_Wall_AbsoluteScience");

	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_Black_Small)]  = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Small.M_Wall_Small");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_Black_Medium)] = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Medium.M_Wall_Medium");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Wall_Black_Big)]    = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Big.M_Wall_Big");
	
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Floor_White)] = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Chamber/Floor/White/M_Floor.M_Floor");
	StandardEditorMaterialDatas[static_cast<uint8>(EStandardEditorMaterial::Floor_Black)] = PortalSolverUtilities::LoadAsset<UMaterialInterface>(L"/Game/Materials/Chamber/Floor/Black/M_Floor.M_Floor");
}

const FStandardEditorData& FStandardEditorEngineData::GetElementData(EStandardEditorClass Class)
{
	return StandardEditorElementDatas[static_cast<uint8>(Class)];
}

UMaterialInterface* FStandardEditorEngineData::GetMaterial(EStandardEditorMaterial Material)
{
	return GetSoftMaterial(Material).LoadSynchronous();
}

const TSoftObjectPtr<UMaterialInterface>& FStandardEditorEngineData::GetSoftMaterial(EStandardEditorMaterial Material)
{
	return StandardEditorMaterialDatas[static_cast<uint8>(Material)];
}
