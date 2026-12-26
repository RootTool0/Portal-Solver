// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/ExitElevatorElement.h"

#include "PortalSolverTemplates.h"
#include "RegisterUtilities.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Elements/DoorElement.h"
#include "Base/BaseCharacter.h"
#include "Components/RectLightComponent.h"
#include "Elements/AntiExpropriationFieldElement.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Statics/LevelLoaderStatics.h"

AExitElevatorElement::AExitElevatorElement()
{
	ElevatorRoot->SetRelativeLocation(FVector(-1050, 0, -250));
	Hall->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Rooms/Elevator/Meshes/SM_ElevatorHallExit.SM_ElevatorHallExit"));
	ElevatorTrigger->SetCapsuleSize(15, 300);
	
	EndTrigger = CreateDefaultSubobject<UCapsuleComponent>("EndTrigger");
	EndTrigger->SetupAttachment(ElevatorRoot);
	EndTrigger->SetRelativeLocation(FVector(0, 0, -1050));
	EndTrigger->SetCapsuleSize(85, 85);
	
	AntiExpropriationFieldElement = CreateDefaultSubobject<UChildActorComponent>("AntiExpropriationFieldElement");
	AntiExpropriationFieldElement->SetupAttachment(EmptyRoot);
	AntiExpropriationFieldElement->SetChildActorClass(AAntiExpropriationFieldElement::StaticClass());
	AntiExpropriationFieldElement->SetRelativeTransform(FTransform(FRotator(0, 90, 0), FVector(-75, -100, -100), FVector::OneVector));
	
	Stairs    ->SetRelativeTransform(FTransform(FRotator(0, 0, 0), FVector(-655, 0, -306), FVector(.843f, 1.f, 1.3f)));
	UCX_Stairs->SetRelativeTransform(FTransform(FRotator(0, 0, 0), FVector(-655, 0, -306), FVector(.843f, 1.f, 1.3f)));
	
	WallLampLeft ->SetRelativeLocation(FVector(-550, -300, 300));
	WallLampRight->SetRelativeLocation(FVector(-550,  300, 300));
	
	WallLampLightLeft ->SetRelativeTransform(FTransform(FRotator(-90, 0, 0), FVector(-606, -300, 300)));
	WallLampLightRight->SetRelativeTransform(FTransform(FRotator(-90, 0, 0), FVector(-606,  300, 300)));
}

void AExitElevatorElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if(AAntiExpropriationFieldElement* AntiExpropriationFieldElementPtr = GetAntiExpropriationFieldElement())
	{
		AntiExpropriationFieldElementPtr->Corner = FVector(200, 0, 200);
		AntiExpropriationFieldElementPtr->SynchronizePropertiesAndRegisters(true);
		AntiExpropriationFieldElementPtr->UpdateRegister(0b11111111);
		AntiExpropriationFieldElementPtr->SetState(1);
		AntiExpropriationFieldElementPtr->Tags = Tags;
	}
}

void AExitElevatorElement::BeginPlay()
{
	Super::BeginPlay();
	
	ElevatorTrigger->OnComponentBeginOverlap.AddDynamic(this, &AExitElevatorElement::OnElevatorTriggerBeginOverlap);
	HallTrigger->OnComponentBeginOverlap.AddDynamic(this, &AExitElevatorElement::OnHallTriggerBeginOverlap);
	EndTrigger->OnComponentBeginOverlap.AddDynamic(this, &AExitElevatorElement::OnEndTriggerBeginOverlap);
	
	SkeletalMesh->PlayAnimation(ExitAnimation, false);
	
	RegisterUtilities::SetBit(Registers[0], 0, true);
	RegisterUtilities::SetBit(Registers[0], 1, true);
	UpdateRegister(0b11111111);
}

void AExitElevatorElement::OnElevatorTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Stage != EStage::Middle) return;
	SkeletalMesh->PlayAnimation(ExitAnimation, false);
	Stage = EStage::Bottom;
	
	if(ASingleplayerCharacter* SingleplayerCharacter = Cast<ASingleplayerCharacter>(OtherActor))
		SingleplayerCharacter->bJumpEnabled = false;
}

void AExitElevatorElement::OnHallTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Stage != EStage::Top) return;
	SkeletalMesh->SetVisibility(true);
	SkeletalMesh->PlayAnimation(EntryAnimation, false);
	Stage = EStage::Middle;
}

void AExitElevatorElement::OnEndTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(!OtherActor->IsA<ABaseCharacter>()) return;
	FLevelLoaderStatics::EndLevel();
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "[AExitElevatorElement] CALL TO EXIT LEVEL!");
}

AAntiExpropriationFieldElement* AExitElevatorElement::GetAntiExpropriationFieldElement() const
{
	return Cast<AAntiExpropriationFieldElement>(AntiExpropriationFieldElement->GetChildActor());
}
