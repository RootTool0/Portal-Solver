// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Element/StandardEditorElementStructures.h"

#include "PortalSolverMacros.h"
#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Editor/Standard/StandardEditorUtilities.h"
#include "Editor/Standard/Element/StandardEditorElementActor.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineUI.h"
#include "Editor/Standard/UI/UI_SE_ContextMenu.h"
#include "Editor/Standard/UI/ContextWidgets/UI_SE_ContextWidget_Base.h"
#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_5.h"
#include "Editor/Standard/UI/Selects/UI_SE_Element_Select_8.h"
#include "GameCore/PortalSolver.h"
#include "Statics/LaserElementStatics.h"

TPair<FStandardEditorGUID, FStandardEditorElement*> FStandardEditorElement::CreateDefault(EPortalSolverClass InClass) 
{
	FStandardEditorGUID GUID = FStandardEditorEngineCore::Map.GetUniqueGUID();
	FStandardEditorElement& StandardEditorElement = FStandardEditorEngineCore::Map.ElementMap.Elements.FindOrAdd(GUID);
	
	StandardEditorElement.ResetRegistersToDefault(InClass);
	StandardEditorElement.InitializeToWorld(GUID);
	StandardEditorElement.UpdateRegisters();
	
	return {GUID, &StandardEditorElement};
}

void FStandardEditorElement::ResetRegistersToDefault(EPortalSolverClass InClass)
{
	FMemory::Memset(Registers, 0, sizeof(Registers));
	
	Class = InClass;
	
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		RegisterUtilities::SetBit         (Registers[0], 0, Class == EPortalSolverClass::ExitElevatorElement);
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		Registers[0] = 0;
		Registers[1] = PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR.ToFColor(true).DWColor();
		Registers[2] = PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR.ToFColor(true).DWColor();
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		RegisterUtilities::SetBit         (Registers[0], 0, 0);
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
	case EPortalSolverClass::PedestalButtonElement:
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
		
	case EPortalSolverClass::LaserTxElement:
		RegisterUtilities::SetLaserColor(Registers[1], 0, ELaserColor::Red);
		break;
	case EPortalSolverClass::LaserRxElement:
		Registers[0] = 0;
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		// Registers[3] = 0; //OneColor = Black & bOnlyOneColor = false
		break;
	case EPortalSolverClass::LaserRelayElement:
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
	case EPortalSolverClass::LaserPanelElement:
		Registers[0] = 5898285; // 0: 90; 0; 45
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
		
	case EPortalSolverClass::WeightCubeElement:
		RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR  );
		RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
		break;
	case EPortalSolverClass::LaserCubeElement:
		break;
	}
}

FTransform GetLocalTransform(EPortalSolverClass InClass)
{
	switch(InClass)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		return FTransform(FRotator(90, 180, 0) , FVector(0, 0, 0), FVector(1, 1, 1));
		
	case EPortalSolverClass::DoorElement:
		break;
	case EPortalSolverClass::ButtonElement:
		break;
	case EPortalSolverClass::PedestalButtonElement:
		break;
		
	case EPortalSolverClass::LaserTxElement:
	case EPortalSolverClass::LaserRxElement:
		return FTransform(FRotator(0, 0, 0) , FVector(0, 0, 0), FVector(1, 1, 1));
	case EPortalSolverClass::LaserRelayElement:
		break;
	case EPortalSolverClass::LaserPanelElement:
		return FTransform(FRotator(0, 0, 0) , FVector(0, 0, 0), FVector(1, 1, 1));
		
	case EPortalSolverClass::WeightCubeElement:
	case EPortalSolverClass::LaserCubeElement:
		return FTransform(FRotator(0, 0, 0) , FVector(0, 0, 25), FVector(1, 1, 1));
	}

	return FTransform();
}

void FStandardEditorElement::InitializeToWorld(FStandardEditorGUID InGUID)
{
	AStandardEditorElementActor* StandardEditorElementActor = GPortalSolver->GetWorld()->SpawnActor<AStandardEditorElementActor>();
	StandardEditorElementActor->GUID = InGUID;
	CachedActor = StandardEditorElementActor;
	
	UStaticMeshComponent* StaticMeshComponent = StandardEditorElementActor->StaticMeshComponent;
	StaticMeshComponent->SetCollisionProfileName("OverlapAll");
	
	/*
	UStaticMeshComponent* StaticMeshComponent = NewObject<UStaticMeshComponent>(CachedActor.Get());
	StaticMeshComponent->SetCollisionProfileName("OverlapAll");
	StaticMeshComponent->SetupAttachment(CachedActor->Root);
	StaticMeshComponent->RegisterComponent();
	*/
	
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		CachedActor->StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(Class == EPortalSolverClass::EntryElevatorElement ? L"/Game/Objects/Elements/Door/SM_Door_Back.SM_Door_Back" : L"/Game/Objects/Elements/Door/SM_Door_Front.SM_Door_Front"));
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Door/SM_Door.SM_Door"));
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Button/SM_Button.SM_Button"));
		break;
	case EPortalSolverClass::PedestalButtonElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/PedestalButton/SM_PedestalButton.SM_PedestalButton"));
		break;
		
	case EPortalSolverClass::LaserTxElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserTx/SM_LaserTx_Center.SM_LaserTx_Center"));
		break;
	case EPortalSolverClass::LaserRxElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserRx/SM_LaserRx_Center.SM_LaserRx_Center"));
		break;
	case EPortalSolverClass::LaserRelayElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserRelay/SM_LaserRelay.SM_LaserRelay"));
		break;
	case EPortalSolverClass::LaserPanelElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Panel/SM_Panel.SM_Panel"));
		StaticMeshComponent->SetMaterial(2, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/Panel/Materials/AIP_SurfaceReflectable.AIP_SurfaceReflectable"));
		break;
		
	case EPortalSolverClass::WeightCubeElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/WeightCube/SM_WeightCube.SM_WeightCube"));
		break;
	case EPortalSolverClass::LaserCubeElement:
		StaticMeshComponent->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/LaserCube/SM_LaserCube.SM_LaserCube"));
		break;
	}
}

/*
const FTransform CalcDoorElementMagicNumber(uint8 InMagicNumber)
{
	return FTransform
	(
		FRotator(0, ElementRotationsTable[InMagicNumber & 0x03], 0),
		FVector(UUI_SE_Element_Select_8::DirectionsTable[InMagicNumber & 0x03].Y, -UUI_SE_Element_Select_8::DirectionsTable[InMagicNumber & 0x03].X, 0.f) * ((InMagicNumber & 0x04) ? 75 : 25)
	);
}
*/

const FTransform CalcPedestalButtonElementMagicNumber(uint8 InMagicNumber)
{
	return FTransform
	(
		FRotator(0, FStandardEditorElement::ElementRotationsTable[InMagicNumber & 0x03], 0),
		FVector(UUI_SE_Element_Select_8::DirectionsTable[InMagicNumber & 0x03].Y, -UUI_SE_Element_Select_8::DirectionsTable[InMagicNumber & 0x03].X, 0.f) * ((InMagicNumber & 0x04) ? 75 : 25)
	);
}

const FTransform CalcLaserPanelElementMagicNumber(uint8 InMagicNumber)
{
	return FTransform
	(
		FRotator(0, FStandardEditorElement::ElementRotationsTable[InMagicNumber & 0x03], 0),
		FVector::ZeroVector
	);
}

const FTransform CalcLaserTxRxRelayElementMagicNumber(uint8 InMagicNumber, bool bIsRelay)
{
	return FTransform
	(
		FRotator(bIsRelay ? 0.f : 90.f, 0.f, 0.f),
		FVector(UUI_SE_Element_Select_5::DirectionsTable[InMagicNumber].Y, -UUI_SE_Element_Select_5::DirectionsTable[InMagicNumber].X, 0.f) * (InMagicNumber == 0 ? 0.f : 50.f)
	);
}

void FStandardEditorElement::UpdateLocation()
{
	const FTransform DefaultTransform = StandardEditorUtilities::AxisToTransform(Axis, Location, 100);
	CachedTransform = GetLocalTransform(Class) * DefaultTransform;
	
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		break;
	
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Location])
		{
			(*StandardEditorStaticBlock)[Axis].SetMesh(EPortalSolverMesh::Door_Frame);
			(*StandardEditorStaticBlock)[Axis].SetTransform(FTransform(FRotator(90, 180, 0), FVector(-100, 0, -25)) * DefaultTransform);
		}
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		CachedTransform = CalcDoorElementMagicNumber(MagicNumber) * CachedTransform;
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		break;
	case EPortalSolverClass::PedestalButtonElement:
		CachedTransform = CalcPedestalButtonElementMagicNumber(MagicNumber) * CachedTransform;
		break;
		
	case EPortalSolverClass::LaserTxElement:
	case EPortalSolverClass::LaserRxElement:
	case EPortalSolverClass::LaserRelayElement:
		if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Location])
		{
			(*StandardEditorStaticBlock)[Axis].SetMesh(MagicNumber == 0 ? EPortalSolverMesh::Laser_Frame : EPortalSolverMesh::Laser_Frame_Shifted);
			(*StandardEditorStaticBlock)[Axis].SetRotatedTransform(Location, Axis, MagicNumber == 0 ? 0.f : ElementRotationsTable[MagicNumber - 1]);
		}
		CachedTransform = CalcLaserTxRxRelayElementMagicNumber(MagicNumber, Class == EPortalSolverClass::LaserRelayElement) * CachedTransform;
		break;
	case EPortalSolverClass::LaserPanelElement:
		if(FStandardEditorStaticBlock* StandardEditorStaticBlock = FStandardEditorEngineCore::Map.StaticMap[Location])
		{
			(*StandardEditorStaticBlock)[Axis].SetMesh(EPortalSolverMesh::Laser_Frame);
		}
		CachedTransform = CalcLaserPanelElementMagicNumber(MagicNumber) * FTransform(FRotator(0, -90, 0)) * CachedTransform;
		break;
		
	case EPortalSolverClass::WeightCubeElement:
	case EPortalSolverClass::LaserCubeElement:
		break;
	}
	
	if(AStandardEditorElementActor* Actor = CachedActor.Get())
		Actor->SetActorTransform(CachedTransform);
}

void FStandardEditorElement::UpdateRegisters()
{
	UStaticMeshComponent* StaticMeshComponent = CachedActor->StaticMeshComponent;
	
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		break;
	case EPortalSolverClass::PedestalButtonElement:
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		break;
		
	case EPortalSolverClass::LaserTxElement:
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLaserElementStatics::ToLinearColor(RegisterUtilities::GetLaserColor(Registers[1], 0))));
		break;
	case EPortalSolverClass::LaserRxElement:
		{
			const FLinearColor Color = FLaserElementStatics::ToLinearColor(RegisterUtilities::GetLaserColor(Registers[State != 0 ? 1 : 2], 0));
			StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(Color));
			StaticMeshComponent->SetCustomPrimitiveDataVector3(3, FVector(Color));
		}
		break;
	case EPortalSolverClass::LaserRelayElement:
		break;
	case EPortalSolverClass::LaserPanelElement:
		{
			StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(RegisterUtilities::GetFLinearColor(Registers[State != 0 ? 1 : 2], 0)));
			StaticMeshComponent->SetCustomPrimitiveDataVector3(4, FVector::ZeroVector);
		}
		break;
		
	case EPortalSolverClass::WeightCubeElement:
		StaticMeshComponent->SetCustomPrimitiveDataVector3(0, FVector(FLinearColor(RegisterUtilities::GetFColor(Registers[State != 0 ? 1 : 2], 0))));
		break;
	case EPortalSolverClass::LaserCubeElement:
		break;
	}
}

bool FStandardEditorElement::GetSelectWidget(TSubclassOf<UUI_SE_Element_Select_Base>& OutSelectWidget)
{
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		return false;
		
	case EPortalSolverClass::DoorElement:
		/*
		OutSelectWidget = PortalSolverTemplates::LoadClass<UUI_SE_Element_Select_Base>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Element_Select_8.BP_UI_SE_Element_Select_8_C");
		return true;
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		return false;
	case EPortalSolverClass::PedestalButtonElement:
		OutSelectWidget = PortalSolverTemplates::LoadClass<UUI_SE_Element_Select_Base>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Element_Select_8.BP_UI_SE_Element_Select_8_C");
		return true;
		
	case EPortalSolverClass::LaserTxElement:
	case EPortalSolverClass::LaserRxElement:
	case EPortalSolverClass::LaserRelayElement:
		OutSelectWidget = PortalSolverTemplates::LoadClass<UUI_SE_Element_Select_Base>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Element_Select_5.BP_UI_SE_Element_Select_5_C");
		return true;
	case EPortalSolverClass::LaserPanelElement:
		OutSelectWidget = PortalSolverTemplates::LoadClass<UUI_SE_Element_Select_Base>(L"/Game/UI/Editor/Standard/Select/BP_UI_SE_Element_Select_Rotate.BP_UI_SE_Element_Select_Rotate_C");
		return true;
		
	case EPortalSolverClass::WeightCubeElement:
	case EPortalSolverClass::LaserCubeElement:
		return false;
	}
	
	return false;
}

void FStandardEditorElement::InitializeContextMenu()
{
	UUI_SE_ContextMenu* ContextMenu = FStandardEditorEngineUI::UI_SE_ContextMenu.Get();
	
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Bool)->InitializeBinding(0, &State);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
	case EPortalSolverClass::PedestalButtonElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Timer)->InitializeBinding(0, &Registers[0]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
		
	case EPortalSolverClass::LaserTxElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Bool)->InitializeBinding(0, &State);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_LaserColor)->InitializeBinding(0, &Registers[1]);
		break;
	case EPortalSolverClass::LaserRxElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Bool )->InitializeBinding(0, &Registers[0]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
	case EPortalSolverClass::LaserRelayElement:
		break;
	case EPortalSolverClass::LaserPanelElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Angle)->InitializeBinding(0, &Registers[0]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
		
	case EPortalSolverClass::WeightCubeElement:
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Bool)->InitializeBinding(0, &State);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[1]);
		ContextMenu->CreateContextWidget(EUserWidget::SE_ContextWidget_Color)->InitializeBinding(0, &Registers[2]);
		break;
	case EPortalSolverClass::LaserCubeElement:
		break;
	}
}

bool FStandardEditorElement::IsValidAxis(EPortalSolverClass InClass, EStandardEditorAxis InAxis)
{
	switch(InClass)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		return InAxis != EStandardEditorAxis::PositiveZ && InAxis != EStandardEditorAxis::NegativeZ;
		
	case EPortalSolverClass::DoorElement:
	case EPortalSolverClass::ButtonElement:
	case EPortalSolverClass::PedestalButtonElement:
	case EPortalSolverClass::LaserTxElement:
	case EPortalSolverClass::LaserRxElement:
	case EPortalSolverClass::LaserRelayElement:
	case EPortalSolverClass::LaserPanelElement:
	case EPortalSolverClass::WeightCubeElement:
	case EPortalSolverClass::LaserCubeElement:
		return true;
	}
	
	return true;
}

FBox FStandardEditorElement::GetCollisionBoxAt(uint8 InIndex, EPortalSolverClass InClass, FStandardEditorLocation InLocation, EStandardEditorAxis InAxis, uint8 InMagicNumber)
{
	#define BOX(Extent) FBox(-Extent, Extent)
	
	switch(InClass)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement:
	case EPortalSolverClass::ExitElevatorElement:
		if(InIndex == 0) return BOX(FVector( 100.f, 100.f, 12.5f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 100));
		if(InIndex == 1) return BOX(FVector( 400.f, 150.f, 275.f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 375));
		if(InIndex == 2) return BOX(FVector(2200.f, 500.f, 500.f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 1150));
		break;
		
	case EPortalSolverClass::DoorElement:
		/*
		if(InIndex == 0) return BOX(FVector(25.f, 100.f, 100.f)).TransformBy(CalcDoorElementMagicNumber(InMagicNumber) * StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 0));
		*/
		break;
	case EPortalSolverClass::ButtonElement:
		if(InIndex == 0) return BOX(FVector(100.f, 100.f, 12.5f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 87.5f));
		break;
	case EPortalSolverClass::PedestalButtonElement:
		if(InIndex == 0) return BOX(FVector(12.5f, 12.5f, 50.f)).TransformBy(CalcPedestalButtonElementMagicNumber(InMagicNumber) * StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 50.f));
		break;
		
	case EPortalSolverClass::LaserTxElement:
	case EPortalSolverClass::LaserRxElement:
		if(InIndex == 0) return BOX(FVector(75.f, 50.f, 50.f)) .TransformBy(CalcLaserTxRxRelayElementMagicNumber(InMagicNumber, false) * StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 125));
		break;
	case EPortalSolverClass::LaserRelayElement:
		if(InIndex == 0) return BOX(FVector(50.f, 50.f, 75.f)) .TransformBy(CalcLaserTxRxRelayElementMagicNumber(InMagicNumber, true ) * StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 125));
		break;
	case EPortalSolverClass::LaserPanelElement:
		if(InIndex == 0) return BOX(FVector(50.f, 50.f, 100.f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 100));
		break;
		
	case EPortalSolverClass::WeightCubeElement:
	case EPortalSolverClass::LaserCubeElement:
		if(InIndex == 0) return BOX(FVector(25.f)).TransformBy(StandardEditorUtilities::AxisToTransform(InAxis, InLocation, 75));
		break;
	}
	
	return FBox();
}

bool FStandardEditorElement::IsRemovable() const
{
	return Class != EPortalSolverClass::EntryElevatorElement && Class != EPortalSolverClass::ExitElevatorElement;
}

EStandardEditorConnectionDirection FStandardEditorElement::GetConnectionDirection() const
{
	switch(Class)
	{
	case EPortalSolverClass::Count:
	case EPortalSolverClass::AntiExpropriationFieldElement:
	case EPortalSolverClass::SolverButtonElement:
	case EPortalSolverClass::IndicatorElement:
	case EPortalSolverClass::FaithPlateElement:
	case EPortalSolverClass::PanelElement:
	case EPortalSolverClass::StairsElement:
	case EPortalSolverClass::CubeDropperElement:
	case EPortalSolverClass::SolverGunPedestalElement:
	case EPortalSolverClass::FlashlightElement:
	case EPortalSolverClass::WindowElement:
	case EPortalSolverClass::TriggerElement:
	case EPortalSolverClass::LampElement:
		 break;
		
	case EPortalSolverClass::EntryElevatorElement: return EStandardEditorConnectionDirection::Output;
	case EPortalSolverClass::ExitElevatorElement:  return EStandardEditorConnectionDirection::Input;
		
	case EPortalSolverClass::DoorElement:   return EStandardEditorConnectionDirection::Input;
	case EPortalSolverClass::ButtonElement: return EStandardEditorConnectionDirection::Output;
	case EPortalSolverClass::PedestalButtonElement: return EStandardEditorConnectionDirection::Output;
		
	case EPortalSolverClass::LaserTxElement:    return EStandardEditorConnectionDirection::Input;
	case EPortalSolverClass::LaserRxElement:    return EStandardEditorConnectionDirection::Output;
	case EPortalSolverClass::LaserRelayElement: return EStandardEditorConnectionDirection::Output;
	case EPortalSolverClass::LaserPanelElement: return EStandardEditorConnectionDirection::Output;
		
	case EPortalSolverClass::WeightCubeElement: return EStandardEditorConnectionDirection::None;
	case EPortalSolverClass::LaserCubeElement:  return EStandardEditorConnectionDirection::None;
	}
	
	return EStandardEditorConnectionDirection::None;
}

void FStandardEditorElement::SetErrorMaterial(bool bError)
{
	UStaticMeshComponent* StaticMeshComponent = CachedActor->FindComponentByClass<UStaticMeshComponent>();
	if(!StaticMeshComponent) return;
	
	UStaticMesh* StaticMesh = StaticMeshComponent->GetStaticMesh();
	
	UMaterialInterface* ErrorMaterial = nullptr;
	if(bError) ErrorMaterial = PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/VFX/AbsoluteSolver/M_Doll_Effect_Test.M_Doll_Effect_Test");
	
	const TArray<FStaticMaterial>& StaticMeshMaterials = StaticMesh->GetStaticMaterials();
	for(int32 i = 0; i < StaticMeshMaterials.Num(); ++i)
		StaticMeshComponent->SetMaterial(i, bError ? ErrorMaterial : StaticMeshMaterials[i].MaterialInterface.Get());
}
