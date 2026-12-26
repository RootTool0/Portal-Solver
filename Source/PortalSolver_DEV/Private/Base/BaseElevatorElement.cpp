// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/BaseElevatorElement.h"

#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/RectLightComponent.h"
#include "Elements/DoorElement.h"

ABaseElevatorElement::ABaseElevatorElement()
{
	PrimaryActorTick.bCanEverTick = true;
	
	EmptyRoot = CreateDefaultSubobject<USceneComponent>("EmptyRoot");
	SetRootComponent(EmptyRoot);
	
	ElevatorRoot = CreateDefaultSubobject<USceneComponent>("ElevatorRoot");
	ElevatorRoot->SetupAttachment(EmptyRoot);
	
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>("SkeletalMesh");
	SkeletalMesh->SetupAttachment(ElevatorRoot);
	// SkeletalMesh->SetRelativeRotation(FRotator(0, -90, 0));
	SkeletalMesh->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Rooms/Elevator/SkM_Elevator.SkM_Elevator"));
	SkeletalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SkeletalMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	SkeletalMesh->SetVisibility(false);
	
	Room = CreateDefaultSubobject<UStaticMeshComponent>("Room");
	Room->SetupAttachment(ElevatorRoot);
	Room->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorRoom.SM_ElevatorRoom"));
	Room->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Room->SetRelativeRotation(FRotator(0, -90, 0));
	
	Cabin = CreateDefaultSubobject<UStaticMeshComponent>("Cabin");
	Cabin->SetupAttachment(SkeletalMesh, "S_Elevator1");
	Cabin->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorCabin.SM_ElevatorCabin"));
	Cabin->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	DoorLeft = CreateDefaultSubobject<UStaticMeshComponent>("DoorLeft");
	DoorLeft->SetupAttachment(SkeletalMesh, "S_Left-Door");
	DoorLeft->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorDoorLeft.SM_ElevatorDoorLeft"));
	DoorLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	DoorRight = CreateDefaultSubobject<UStaticMeshComponent>("DoorRight");
	DoorRight->SetupAttachment(SkeletalMesh, "S_Right-Door");
	DoorRight->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorDoorRight.SM_ElevatorDoorRight"));
	DoorRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	TubeDoor = CreateDefaultSubobject<UStaticMeshComponent>("TubeDoor");
	TubeDoor->SetupAttachment(SkeletalMesh, "S_Door");
	TubeDoor->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorTubeDoor.SM_ElevatorTubeDoor"));
	TubeDoor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	Stairs = CreateDefaultSubobject<UStaticMeshComponent>("Stairs");
	Stairs->SetupAttachment(EmptyRoot);
	Stairs->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorStairs.SM_ElevatorStairs"));
	
	Hall = CreateDefaultSubobject<UStaticMeshComponent>("Hall");
	Hall->SetupAttachment(EmptyRoot);
	
	WallLampLeft = CreateDefaultSubobject<UStaticMeshComponent>("WallLampLeft");
	WallLampLeft->SetupAttachment(EmptyRoot);
	WallLampLeft->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_WallLamp.SM_WallLamp"));
	
	WallLampRight = CreateDefaultSubobject<UStaticMeshComponent>("WallLampRight");
	WallLampRight->SetupAttachment(EmptyRoot);
	WallLampRight->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_WallLamp.SM_WallLamp"));
	
	
	UCX_Room = CreateDefaultSubobject<UStaticMeshComponent>("UCX_Room");
	UCX_Room->SetupAttachment(Room);
	UCX_Room->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorRoom.SM_UCX_ElevatorRoom"));
	UCX_Room->SetVisibility(false);
	
	UCX_Cabin = CreateDefaultSubobject<UStaticMeshComponent>("UCX_Cabin");
	UCX_Cabin->SetupAttachment(Cabin);
	UCX_Cabin->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorCabin.SM_UCX_ElevatorCabin"));
	UCX_Cabin->SetVisibility(false);
	UCX_Cabin->SetRelativeRotation(FRotator(0, 90, 0));
	
	// TODO: Я так устал, Боже. Исправьте уже эти анимации, сделайте просто Plug-and-Play, без этих костылей. Пожалуйста...
	UCX_DoorLeft = CreateDefaultSubobject<UStaticMeshComponent>("UCX_DoorLeft");
	UCX_DoorLeft->SetupAttachment(SkeletalMesh, "S_Left-Door");
	UCX_DoorLeft->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorDoorLeft.SM_UCX_ElevatorDoorLeft"));
	UCX_DoorLeft->SetVisibility(false);
	UCX_DoorLeft->SetRelativeRotation(FRotator(0, 90, 0));
	UCX_DoorLeft->SetRelativeScale3D(FVector(-1, 1, 1));
	
	UCX_DoorRight = CreateDefaultSubobject<UStaticMeshComponent>("UCX_DoorRight");
	UCX_DoorRight->SetupAttachment(SkeletalMesh, "S_Right-Door");
	UCX_DoorRight->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorDoorRight.SM_UCX_ElevatorDoorRight"));
	UCX_DoorRight->SetVisibility(false);
	UCX_DoorRight->SetRelativeRotation(FRotator(0, 90, 0));
	UCX_DoorRight->SetRelativeScale3D(FVector(-1, 1, 1));
	
	UCX_TubeDoor = CreateDefaultSubobject<UStaticMeshComponent>("UCX_TubeDoor");
	UCX_TubeDoor->SetupAttachment(TubeDoor);
	UCX_TubeDoor->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorTubeDoor.SM_UCX_ElevatorTubeDoor"));
	UCX_TubeDoor->SetVisibility(false);
	UCX_TubeDoor->SetRelativeRotation(FRotator(0, 90, 0));
	
	UCX_Stairs = CreateDefaultSubobject<UStaticMeshComponent>("UCX_Stairs");
	UCX_Stairs->SetupAttachment(EmptyRoot);
	UCX_Stairs->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/UCXs/SM_UCX_ElevatorStairs.SM_UCX_ElevatorStairs"));
	UCX_Stairs->SetVisibility(false);

	
	WallLampLightLeft = CreateDefaultSubobject<URectLightComponent>("WallLampLightLeft");
	WallLampLightLeft->SetupAttachment(EmptyRoot);
	
	WallLampLightRight = CreateDefaultSubobject<URectLightComponent>("WallLampLightRight");
	WallLampLightRight->SetupAttachment(EmptyRoot);
	
	for(URectLightComponent* WallLampLight : { WallLampLightLeft, WallLampLightRight })
	{
		WallLampLight->Intensity = 1.2f;
		WallLampLight->LightColor = FColor(255, 228, 176);
		WallLampLight->AttenuationRadius = 180.f;
		WallLampLight->SourceWidth = 128.f;
		WallLampLight->SourceHeight = 32.f;
		WallLampLight->BarnDoorAngle = 45.f;
		WallLampLight->CastShadows = false;
		WallLampLight->DiffuseScale = 0.25f;
	}
	
	
	DoorElement = CreateDefaultSubobject<UChildActorComponent>("DoorElement");
	DoorElement->SetupAttachment(EmptyRoot);
	DoorElement->SetChildActorClass(ADoorElement::StaticClass());
	DoorElement->SetRelativeLocation(FVector(-25, 0, -100)); // TODO: Temporary hotfix. Fix the geometry location of the door
	
	ElevatorTrigger = CreateDefaultSubobject<UCapsuleComponent>("ElevatorTrigger");
	ElevatorTrigger->SetupAttachment(ElevatorRoot);
	
	HallTrigger = CreateDefaultSubobject<UBoxComponent>("HallTrigger");
	HallTrigger->SetupAttachment(ElevatorRoot);
	HallTrigger->SetRelativeLocation(FVector(400, 0, 50));
	HallTrigger->SetBoxExtent(FVector(10, 50, 100));
	
	EntryAnimation = PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Rooms/Elevator/A_ElevatorEntry.A_ElevatorEntry");
	ExitAnimation = PortalSolverTemplates::LoadAsset<UAnimationAsset>(L"/Game/Rooms/Elevator/A_ElevatorExit.A_ElevatorExit");
	
	RegisterUtilities::SetFLinearColor(Registers[1], 0, PORTAL_SOLVER_DEFAULT_ACTIVATED_COLOR);
	RegisterUtilities::SetFLinearColor(Registers[2], 0, PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR);
}

void ABaseElevatorElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if(AActor* DoorElementPtr = DoorElement->GetChildActor())
		DoorElementPtr->Tags = Tags;
}

void ABaseElevatorElement::BeginPlay()
{
	Super::BeginPlay();
	
	if(ADoorElement* DoorElementPtr = GetDoorElement())
		DoorElementPtr->OnElementChanged.AddUObject(this, &ABaseElevatorElement::OnDoorElementChanged);
}

void ABaseElevatorElement::UpdateRegister(uint8 InIndexAsBit)
{
	if(ADoorElement* DoorElementPtr = GetDoorElement())
	{
		FMemory::Memcpy(DoorElementPtr->Registers, Registers, sizeof(Registers));
		DoorElementPtr->UpdateRegister(InIndexAsBit);
	}
}

void ABaseElevatorElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(ADoorElement* DoorElementPtr = GetDoorElement())
	{
		FMemory::Memcpy(DoorElementPtr->Registers, Registers, sizeof(Registers));
		DoorElementPtr->SynchronizePropertiesAndRegisters(bToRegisters);
	}
}

void ABaseElevatorElement::SetState(int8 InState)
{
	if(ADoorElement* DoorElementPtr = GetDoorElement())
		DoorElementPtr->SetState(InState);
}

int8 ABaseElevatorElement::GetState()
{
	if(ADoorElement* DoorElementPtr = GetDoorElement())
		return DoorElementPtr->GetState();
	
	return 0;
}

ADoorElement* ABaseElevatorElement::GetDoorElement() const
{
	return Cast<ADoorElement>(DoorElement->GetChildActor());
}

void ABaseElevatorElement::OnDoorElementChanged(int8 InState)
{
	OnElementChanged.Broadcast(InState);
}
