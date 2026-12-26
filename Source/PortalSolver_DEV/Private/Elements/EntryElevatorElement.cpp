// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/EntryElevatorElement.h"

#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Elements/DoorElement.h"
#include "Base/BaseCharacter.h"
#include "Components/RectLightComponent.h"
#include "GameCore/PortalSolver.h"
#include "GameCore/PortalSolverWorldSettings.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Statics/CullingStatics.h"

AEntryElevatorElement::AEntryElevatorElement()
{
	ElevatorRoot->SetRelativeLocation(FVector(-1050, 0, 150));
	Hall->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorHallEntry.SM_ElevatorHallEntry"));
	ElevatorTrigger->SetCapsuleSize(85, 300);
	
	DoorElement->SetRelativeRotation(FRotator(0, 180, 0));
	
	Stairs    ->SetRelativeTransform(FTransform(FRotator(0, 180, 0), FVector(-150, 0, -100), FVector(.843f, 1.f, 1.23f)));
	UCX_Stairs->SetRelativeTransform(FTransform(FRotator(0, 180, 0), FVector(-150, 0, -100), FVector(.843f, 1.f, 1.23f)));
	
	WallLampLeft ->SetRelativeLocation(FVector(-550, -300, 500));
	WallLampRight->SetRelativeLocation(FVector(-550,  300, 500));
	
	WallLampLightLeft ->SetRelativeTransform(FTransform(FRotator(-90, 0, 0), FVector(-606, -300, 500)));
	WallLampLightRight->SetRelativeTransform(FTransform(FRotator(-90, 0, 0), FVector(-606,  300, 500)));
	
	RegisterUtilities::SetBit(Registers[0], 0, false);
}

void AEntryElevatorElement::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	{
		ElevatorTrigger->OnComponentEndOverlap  .AddDynamic(this, &AEntryElevatorElement::OnElevatorTriggerEndOverlap);
		HallTrigger    ->OnComponentBeginOverlap.AddDynamic(this, &AEntryElevatorElement::OnHallTriggerBeginOverlap);
	});
	
	RegisterUtilities::SetBit(Registers[0], 0, false);
	RegisterUtilities::SetBit(Registers[0], 1, true);
	UpdateRegister(0b11111111);
}

void AEntryElevatorElement::OnElevatorTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(Stage == EStage::Bottom) return;
	
	if(ASingleplayerCharacter* SingleplayerCharacter = Cast<ASingleplayerCharacter>(OtherActor))
		SingleplayerCharacter->bJumpEnabled = true;
	
	SkeletalMesh->PlayAnimation(ExitAnimation, false);
	Stage = EStage::Bottom;
}

void AEntryElevatorElement::OnHallTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(!OtherActor->IsA<ABaseCharacter>() /* || Stage != EStage::Middle*/) return;
	
	GetDoorElement()->SetState(1);
	OnElementChanged.Broadcast(State = 1);
	FCullingStatics::Room1(GetWorld(), 1);
	
	if(APortalSolverWorldSettings* PortalSolverWorldSettings = APortalSolverWorldSettings::Get(this))
		PortalSolverWorldSettings->PlayLevelMusic();
}

void AEntryElevatorElement::Run()
{
	SkeletalMesh->PlayAnimation(EntryAnimation, false);
	Stage = EStage::Middle;
	
	if(ASingleplayerCharacter* SingleplayerCharacter = Cast<ASingleplayerCharacter>(GPortalSolver->BaseCharacter.Get()))
		SingleplayerCharacter->bJumpEnabled = false;
}

FTransform AEntryElevatorElement::GetStartTransform()
{
	// TODO PS
	/*
	FRotator CurrentRotation = CurrentTransform.Rotator();
	
	CurrentRotation.Yaw += 180.f;
	
	CurrentTransform.SetRotation(CurrentRotation.Quaternion());
	UCX_Cabin->SetWorldTransform(CurrentTransform);
	return CurrentTransform;
	*/
	
	FTransform Transform = UCX_Cabin->GetComponentTransform();
	Transform.SetRotation(FQuat(Transform.GetRotation().Rotator() + FRotator(0.f, 180.f, 0.f)));
	return Transform;
}
