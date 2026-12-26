// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "ElevatorRoom.h"

#include "PortalSolverUtilities.h"
#include "Subsystems/LevelLoaderSubsystem.h"
#include "PS_AudioComponent.h"
#include "Elements/TriggerElement.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Components/BoxComponent.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

#define ELEVATOR_ROOM_CABIN_LOCATION ElevatorCabinMesh->GetBoneLocation(L"Elevator1", EBoneSpaces::WorldSpace)

AElevatorRoom::AElevatorRoom()
{
 	PrimaryActorTick.bCanEverTick = true;
	
	ElevatorRoomMesh = CreateDefaultSubobject<UStaticMeshComponent>("ElevatorRoomMesh");
	SetRootComponent(ElevatorRoomMesh);
	
	ElevatorCabinMesh = CreateDefaultSubobject<USkeletalMeshComponent>("ElevatorCabinMesh");
	ElevatorCabinMesh->SetupAttachment(ElevatorRoomMesh);

	ElevatorCabinUCX = CreateDefaultSubobject<UStaticMeshComponent>("ElevatorCabinUCX");;
	ElevatorCabinUCX->SetupAttachment(ElevatorCabinMesh, L"Elevator1");
	
	ElevatorBoxTrigger = CreateDefaultSubobject<UBoxComponent>("ElevatorBoxTrigger");
	ElevatorBoxTrigger->SetupAttachment(ElevatorRoomMesh);
	
	PS_AU_Elevator = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Elevator"));
	
	/*if(HasAnyFlags(RF_ClassDefaultObject)) return;
	
	PS_AU_Elevator->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	StartAnimation   = PortalSolverUtilities::LoadAsset<UAnimationAsset>(L"/Game/Rooms/ElevatorRoom/ChamberLockRig_Anim_Armature_ElevatorArrive.ChamberLockRig_Anim_Armature_ElevatorArrive");
	EndAnimation     = PortalSolverUtilities::LoadAsset<UAnimationAsset>(L"/Game/Rooms/ElevatorRoom/ChamberLockRig_Anim_Armature_ElevatorGotToGo.ChamberLockRig_Anim_Armature_ElevatorGotToGo");
	SoundIntro       = PortalSolverUtilities::LoadAsset<USoundWave>(L"/Game/SFX/Elevator/SW_Elevator_Intro.SW_Elevator_Intro");
	SoundOutro       = PortalSolverUtilities::LoadAsset<USoundWave>(L"/Game/SFX/Elevator/SW_Elevator_Outro.SW_Elevator_Outro");
	SoundAttenuation = PortalSolverUtilities::LoadAsset<USoundAttenuation>(L"/Game/SFX/Elevator/SA_Elevator.SA_Elevator");*/
}

void AElevatorRoom::BeginPlay()
{
	Super::BeginPlay();

	if(bElevatorIsStartOfLevel)
	{
		ElevatorBoxTrigger->SetRelativeScale3D(FVector(5, 5, 55));
		if(bElevatorIsStartOfLevel) ElevatorBoxTrigger->OnComponentEndOverlap.AddDynamic(this, &AElevatorRoom::ElevatorEndOverlap);
	}
	else
	{
		ElevatorBoxTrigger->SetRelativeScale3D(FVector(0.3, 0.3, 55));
		ElevatorBoxTrigger->OnComponentBeginOverlap.AddDynamic(this, &AElevatorRoom::ElevatorBeginOverlap);
		if(TriggerToCall) TriggerToCall->OnElementChangedDeprecated.AddDynamic(this, &AElevatorRoom::CallElevator);
	}
	
	ElevatorCabinMesh->SetAnimation(StartAnimation);
	SetActorTickEnabled(false);

	
/*#if WITH_EDITOR
	if(ElevatorIsStartOfLevel)
		if(UWorld* World = GetWorld())
			if(APS_WorldSettings* PS_WorldSettings = Cast<APS_WorldSettings>(World->GetWorldSettings()))
				if(!PS_WorldSettings->LevelLoaderEnabled) RunElevator();
#endif*/
}

#define ELEVATOR_ROOM_LOCATION_CABIN ElevatorCabinMesh->GetBoneLocation(L"Elevator1")
#define ELEVATOR_ROOM_LOCATION_TUBE ElevatorCabinMesh->GetBoneLocation(L"Root_001")
void AElevatorRoom::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(bBlocked)
	{
		ElevatorBoxTrigger->OnComponentBeginOverlap.Clear();
		ElevatorBoxTrigger->OnComponentEndOverlap.Clear();
		AttachFPSToElevator(false);
		SetActorTickEnabled(false);
		return;
	}
	
	if(!ElevatorCabinMesh->IsPlaying())
	{
		AttachFPSToElevator(false);
		SetActorTickEnabled(false);
		return;
	}
	
	PS_AU_Elevator->SetLocation(ELEVATOR_ROOM_CABIN_LOCATION);
	
	if(ElevatorCabinMesh->GetSingleNodeInstance()->GetAnimationAsset() == EndAnimation)
	{
		float AnimPosition = ElevatorCabinMesh->GetPosition();
		
		if(AnimPosition >= 5.f)
		{
			if(bElevatorIsStartOfLevel) bBlocked = true;
			else ULevelLoaderSubsystem::Get(this)->EndLevel();
		}
	}
}

void AElevatorRoom::RunElevator()
{
	ElevatorCabinMesh->PlayAnimation(StartAnimation, false);
	PS_AU_Elevator->PlaySound(SoundIntro, ELEVATOR_ROOM_CABIN_LOCATION, false, SoundAttenuation, false, EVirtualizationMode::PlayWhenSilent);
	SetActorTickEnabled(true);
	
	if(bElevatorIsStartOfLevel) AttachFPSToElevator(true);
}

void AElevatorRoom::ElevatorBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(!OtherActor->IsA(ASingleplayerCharacter::StaticClass())) return;
	OnTriggered(OtherActor);
	AttachFPSToElevator(true);
}

void AElevatorRoom::ElevatorEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(!OtherActor->IsA(ASingleplayerCharacter::StaticClass())) return;
	OnTriggered(OtherActor);
}

void AElevatorRoom::OnTriggered(AActor* OtherActor)
{
	if(bInsideTriggered) return;
	
	ElevatorCabinMesh->PlayAnimation(EndAnimation, false);
	PS_AU_Elevator->PlaySound(SoundOutro, ELEVATOR_ROOM_CABIN_LOCATION, false, SoundAttenuation, false, EVirtualizationMode::PlayWhenSilent);
	SetActorTickEnabled(true);
	bInsideTriggered = true;
}

void AElevatorRoom::CallElevator(bool State)
{
	if(!State) return;
	
	if(bTriggered) return;
	RunElevator();
	bTriggered = true;
}

void AElevatorRoom::AttachFPSToElevator(bool Attach)
{
	if (ASingleplayerCharacter* SingleplayerCharacter = ASingleplayerCharacter::Get(this))
		SingleplayerCharacter->GetCharacterMovement()->GravityScale = Attach ? 10.f : 1.f;
	//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, Attach ? "SuperGravity" : "NormalGravity");
}
