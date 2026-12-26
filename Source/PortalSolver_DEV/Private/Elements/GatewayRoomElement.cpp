// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/GatewayRoomElement.h"

#include "PortalSolverTemplates.h"
#include "Components/BoxComponent.h"
#include "Elements/AntiExpropriationFieldElement.h"
#include "Elements/DoorElement.h"
#include "Statics/CullingStatics.h"

AGatewayRoomElement::AGatewayRoomElement()
{
    PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>("Root");
	SetRootComponent(Root);
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Gateway/SM_Gateway.SM_Gateway"));
	
    DoorElementIn = CreateDefaultSubobject<UChildActorComponent>("DoorElementIn");
    DoorElementIn->SetupAttachment(Root);
    DoorElementIn->SetChildActorClass(ADoorElement::StaticClass());
    DoorElementIn->SetRelativeTransform(FTransform(FRotator(0, 180, 0), FVector(-75, 0, 0)));
	
	DoorElementOut = CreateDefaultSubobject<UChildActorComponent>("DoorElementOut");
	DoorElementOut->SetupAttachment(Root);
	DoorElementOut->SetChildActorClass(ADoorElement::StaticClass());
	DoorElementOut->SetRelativeTransform(FTransform(FRotator(0, 180, 0), FVector(75, 0, 0)));
	
	AntiExpropriationFieldElement = CreateDefaultSubobject<UChildActorComponent>("AntiExpropriationFieldElement");
	AntiExpropriationFieldElement->SetupAttachment(Root);
	AntiExpropriationFieldElement->SetChildActorClass(AAntiExpropriationFieldElement::StaticClass());
	AntiExpropriationFieldElement->SetRelativeTransform(FTransform(FRotator(0, -90, 0), FVector(-25, 100, 0)));
}

void AGatewayRoomElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if(AAntiExpropriationFieldElement* AntiExpropriationFieldElementPtr = Cast<AAntiExpropriationFieldElement>(AntiExpropriationFieldElement->GetChildActor()))
	{
		AntiExpropriationFieldElementPtr->Corner = FVector(200, 0, 200);
		AntiExpropriationFieldElementPtr->SynchronizePropertiesAndRegisters(true);
		AntiExpropriationFieldElementPtr->UpdateRegister(0b11111111);
		AntiExpropriationFieldElementPtr->SetState(1);
		AntiExpropriationFieldElementPtr->Tags = Tags;
	}
	
	if(ADoorElement* DoorElementInPtr = Cast<ADoorElement>(DoorElementIn->GetChildActor()))
	{
		DoorElementInPtr->bAutoClose = true;
		DoorElementInPtr->bCallbackPingExitDoor = true;
		DoorElementInPtr->SynchronizePropertiesAndRegisters(true);
		DoorElementInPtr->UpdateRegister(0b11111111);
		DoorElementInPtr->Tags = Tags;
	}
	
	if(ADoorElement* DoorElementOutPtr = Cast<ADoorElement>(DoorElementOut->GetChildActor()))
	{
		DoorElementOutPtr->bAutoClose = true;
		DoorElementOutPtr->SynchronizePropertiesAndRegisters(true);
		DoorElementOutPtr->UpdateRegister(0b11111111);
		DoorElementOutPtr->Tags = Tags;
	}
}

void AGatewayRoomElement::BeginPlay()
{
	Super::BeginPlay();
	
	if(ADoorElement* DoorElementInPtr = Cast<ADoorElement>(DoorElementIn->GetChildActor()))
		DoorElementInPtr->OnElementChanged.AddUObject(this, &AGatewayRoomElement::OnDoorElementInStateChanged);
	
	if(ADoorElement* DoorElementOutPtr = Cast<ADoorElement>(DoorElementOut->GetChildActor()))
		DoorElementOutPtr->OnElementChanged.AddUObject(this, &AGatewayRoomElement::OnDoorElementOutStateChanged);
	
	SetState(State);
}

void AGatewayRoomElement::SetState(int8 InState)
{
	if(ADoorElement* DoorElementInPtr = Cast<ADoorElement>(DoorElementIn->GetChildActor()))
		DoorElementInPtr->SetState(InState);

	if(InState != 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Culling Next Room!");
		FCullingStatics::Room2(GetWorld(), Index, Index + 1);
	}
}

void AGatewayRoomElement::OnDoorElementInStateChanged(int8 InState)
{
	if(ADoorElement* DoorElementOutPtr = Cast<ADoorElement>(DoorElementOut->GetChildActor()))
		DoorElementOutPtr->SetState(1);
}

void AGatewayRoomElement::OnDoorElementOutStateChanged(int8 InState)
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "Timer + Unculling Prev Room!");
	FCullingStatics::Room1(GetWorld(), Index + 1);
	
	OnElementChanged.Broadcast(1);
}
