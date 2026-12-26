// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverUtilities.h"

#include "NiagaraComponent.h"
#include "PortalSolverEnums.h"
#include "PortalSolverTemplates.h"

#include "Elements/AntiExpropriationFieldElement.h"
#include "Elements/ButtonElement.h"
#include "Elements/CubeDropperElement.h"
#include "Elements/DoorElement.h"
#include "Elements/EntryElevatorElement.h"
#include "Elements/ExitElevatorElement.h"
#include "Elements/FaithPlateElement.h"
#include "Elements/FlashlightElement.h"
#include "Elements/IndicatorElement.h"
#include "Elements/LampElement.h"
#include "Elements/LaserCubeElement.h"
#include "Elements/LaserPanelElement.h"
#include "Elements/LaserRelayElement.h"
#include "Elements/LaserRxElement.h"
#include "Elements/LaserTxElement.h"
#include "Elements/PanelElement.h"
#include "Elements/PedestalButtonElement.h"
#include "Elements/SolverButtonElement.h"
#include "Elements/SolverGunPedestalElement.h"
#include "Elements/StairsElement.h"
#include "Elements/TriggerElement.h"
#include "Elements/WeightCubeElement.h"
#include "Elements/WindowElement.h"
#include "Settings/PortalSolverSettings.h"

FString FPortalSolverUtilities::FormatMilliseconds(int32 Ms)
{
	int32 TotalSeconds = Ms / 1000;

	return FString::Printf(TEXT("%02d:%02d:%02d.%03d"),
		 TotalSeconds / 3600,
		(TotalSeconds % 3600) / 60,
		 TotalSeconds % 60,
		Ms % 1000);
}

UClass* FPortalSolverUtilities::GetPortalSolverClass(EPortalSolverClass InPortalSolverClass)
{
	switch(InPortalSolverClass)
	{
	case EPortalSolverClass::EntryElevatorElement: return AEntryElevatorElement::StaticClass();
	case EPortalSolverClass::ExitElevatorElement:  return AExitElevatorElement::StaticClass();
		
	case EPortalSolverClass::DoorElement:                   return ADoorElement::StaticClass();
	case EPortalSolverClass::ButtonElement:                 return AButtonElement::StaticClass();
	case EPortalSolverClass::AntiExpropriationFieldElement: return AAntiExpropriationFieldElement::StaticClass();
	case EPortalSolverClass::PedestalButtonElement:         return APedestalButtonElement::StaticClass();
	case EPortalSolverClass::SolverButtonElement:           return ASolverButtonElement::StaticClass();
	case EPortalSolverClass::IndicatorElement:              return AIndicatorElement::StaticClass();
		
	case EPortalSolverClass::LaserTxElement:    return ALaserTxElement::StaticClass();
	case EPortalSolverClass::LaserRxElement:    return ALaserRxElement::StaticClass();
	case EPortalSolverClass::LaserRelayElement: return ALaserRelayElement::StaticClass();
	case EPortalSolverClass::LaserPanelElement: return ALaserPanelElement::StaticClass();
		
	case EPortalSolverClass::LaserCubeElement:  return ALaserCubeElement::StaticClass();
	case EPortalSolverClass::WeightCubeElement: return AWeightCubeElement::StaticClass();
		
	case EPortalSolverClass::FaithPlateElement:        return AFaithPlateElement::StaticClass();
	case EPortalSolverClass::PanelElement:             return APanelElement::StaticClass();
	case EPortalSolverClass::StairsElement:            return AStairsElement::StaticClass();
	case EPortalSolverClass::CubeDropperElement:       return ACubeDropperElement::StaticClass();
	case EPortalSolverClass::SolverGunPedestalElement: return ASolverGunPedestalElement::StaticClass();
	case EPortalSolverClass::FlashlightElement:        return AFlashlightElement::StaticClass();
	case EPortalSolverClass::WindowElement:            return AWindowElement::StaticClass();
		
	case EPortalSolverClass::TriggerElement: return ATriggerElement::StaticClass();
	case EPortalSolverClass::LampElement:    return ALampElement::StaticClass();
		
	case EPortalSolverClass::Count: break;
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"[FPortalSolverUtilities] No Class! 0x%08X", static_cast<uint8>(InPortalSolverClass)));
	
	return nullptr;
}

UStaticMesh* FPortalSolverUtilities::GetPortalSolverMesh(EPortalSolverMesh InPortalSolverMesh)
{
	switch(InPortalSolverMesh)
	{
	case EPortalSolverMesh::Count: break;
		
	case EPortalSolverMesh::Plane: return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane");
	case EPortalSolverMesh::Face:  return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Face.SM_Face");
	case EPortalSolverMesh::Cube:  return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Cube.SM_Cube");
		
	case EPortalSolverMesh::Cup_Inner: return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Cup_Inner.SM_Cup_Inner");
	case EPortalSolverMesh::Cup_Outer: return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Cup_Outer.SM_Cup_Outer");
	case EPortalSolverMesh::II_Inner:  return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_II_Inner.SM_II_Inner");
	case EPortalSolverMesh::II_Outer:  return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_II_Outer.SM_II_Outer");
	case EPortalSolverMesh::O_Inner:   return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_O_Inner.SM_O_Inner");
	case EPortalSolverMesh::O_Outer:   return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_O_Outer.SM_O_Outer");
	case EPortalSolverMesh::U_Inner:   return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_U_Inner.SM_U_Inner");
	case EPortalSolverMesh::U_Outer:   return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_U_Outer.SM_U_Outer");
		
	case EPortalSolverMesh::Door_Frame:          return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Door_Frame.SM_Door_Frame");
	case EPortalSolverMesh::Laser_Frame:         return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Laser_Frame.SM_Laser_Frame");
	case EPortalSolverMesh::Laser_Frame_Shifted: return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Laser_Frame_Shifted.SM_Laser_Frame_Shifted");
	case EPortalSolverMesh::Plane_Z_Shifted:     return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane_Z_Shifted.SM_Plane_Z_Shifted");
	case EPortalSolverMesh::Cube_Dropper_Frame:  return PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Cube_Dropper_Frame.SM_Cube_Dropper_Frame");
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"[FPortalSolverUtilities] No Mesh! 0x%08X", static_cast<uint8>(InPortalSolverMesh)));
	
	return nullptr;
}

UMaterialInterface* FPortalSolverUtilities::GetPortalSolverMaterial(EPortalSolverMaterial InPortalSolverMaterial)
{
	switch(InPortalSolverMaterial)
	{
	case EPortalSolverMaterial::Count: break;
		
	case EPortalSolverMaterial::Wall_White_Small:           return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Small.M_Wall_Small");
	case EPortalSolverMaterial::Wall_White_Medium:          return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Medium.M_Wall_Medium");
	case EPortalSolverMaterial::Wall_White_Double:          return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Double.M_Wall_Double");
	case EPortalSolverMaterial::Wall_White_AbsoluteScience: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_AbsoluteScience.M_Wall_AbsoluteScience");
	case EPortalSolverMaterial::Wall_White_Big:             return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/White/M_Wall_Big.M_Wall_Big");
		
	case EPortalSolverMaterial::Wall_Black_Small:  return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Small.M_Wall_Small");
	case EPortalSolverMaterial::Wall_Black_Medium: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Medium.M_Wall_Medium");
	case EPortalSolverMaterial::Wall_Black_Big:    return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Wall/Black/M_Wall_Big.M_Wall_Big");
		
	case EPortalSolverMaterial::Floor_White: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Chamber/Floor/White/M_Floor.M_Floor");
	case EPortalSolverMaterial::Floor_Black: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Chamber/Floor/Black/M_Floor.M_Floor");
		
	case EPortalSolverMaterial::Window_Metal_Grid:       return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Glass/M_Metal_Grid.M_Metal_Grid");
	case EPortalSolverMaterial::Window_Glass_Metal_Grid: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Glass/M_Glass_Metal_Grid.M_Glass_Metal_Grid");
		
	case EPortalSolverMaterial::Wall_Yellow_1_0: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Backpanels/Yellow/M_Yellow_Backpanels.M_Yellow_Backpanels");
	case EPortalSolverMaterial::Wall_Yellow_1_5: return PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Backpanels/Yellow/M_Yellow_Backpanels_1_5.M_Yellow_Backpanels_1_5");
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(L"[FPortalSolverUtilities] No Material! 0x%08X", static_cast<uint8>(InPortalSolverMaterial)));
	
	return nullptr;
}

void FPortalSolverUtilities::SetActorVisibility(AActor* Actor, bool bVisibility)
{
	if(!IsValid(Actor)) return;
	
	Actor->SetActorHiddenInGame(!bVisibility);
	
#if WITH_EDITOR
	Actor->SetIsTemporarilyHiddenInEditor(!bVisibility);
#endif
}

bool FPortalSolverUtilities::GetActorVisibility(AActor* Actor)
{
	return IsValid(Actor) && !Actor->IsHidden();
}

void FPortalSolverUtilities::SetNiagaraComponentVisibility(UNiagaraComponent* NiagaraComponent, bool bVisibility)
{
	NiagaraComponent->SetVisibility(bVisibility);
    NiagaraComponent->SetPaused(!bVisibility);
	if(bVisibility) NiagaraComponent->Activate(true);
	else NiagaraComponent->Deactivate();
}

bool FPortalSolverUtilities::IsNeedCulling(ELevelName InLevelName)
{
	return
		InLevelName == ELevelName::Beta1 ||
		InLevelName == ELevelName::Beta2 ||
		InLevelName == ELevelName::Beta3 ||
		InLevelName == ELevelName::Beta4;
}

FString FPortalSolverUtilities::FormatKey(FKey Key)
{
	if(!Key.IsValid() || Key == EKeys::Invalid) return "-";
	
	const FString KeyName = Key.GetDisplayName().ToString();
	if(KeyName == "Left Mouse Button")    return "LMB";
	if(KeyName == "Right Mouse Button")   return "RMB";
	if(KeyName == "Left Shift")           return "L.Shift";
	if(KeyName == "Right Shift")          return "R.Shift";
	if(KeyName == "Left Ctrl")            return "L.Ctrl";
	if(KeyName == "Right Ctrl")           return "R.Ctrl";
	if(KeyName == "Left Alt")             return "L.Alt";
	if(KeyName == "Right Alt")            return "R.Alt";
	if(KeyName == "Delete")               return "Del";
	if(KeyName == "Insert")               return "Ins";
	if(KeyName == "Space Bar")            return "Space";
	if(KeyName == "Middle Mouse Button")  return "MMB";
	if(KeyName == "Thumb Mouse Button")   return "TMB";
	if(KeyName == "Thumb Mouse Button 2") return "TMB2";
	
	return KeyName;
}

void FPortalSolverUtilities::FormatKeysInString(FString& String)
{
	#define X(Var) String.ReplaceInline(TEXT(#Var), *FormatKey(FPortalSolverSettings::Var));
	PORTAL_SOLVER_SETTINGS_REFLECTION_KEYS
	#undef X
}
