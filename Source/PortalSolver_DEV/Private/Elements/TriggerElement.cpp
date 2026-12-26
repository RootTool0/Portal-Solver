// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/TriggerElement.h"

#include "RegisterUtilities.h"
#include "Components/BillboardComponent.h"
#include "Components/BoxComponent.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Interfaces/CubeElementInterface.h"

ATriggerElement::ATriggerElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);

#if WITH_EDITORONLY_DATA
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
	SpriteComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Game/Objects/Elements/Trigger/T_Trigger_Icon"));
	if (IconTexture.Succeeded())
	{
		SpriteComponent->SetSprite(IconTexture.Object);
		SpriteComponent->bIsScreenSizeScaled = true;
		SpriteComponent->SetOverlayColor(FColor::Red);
	}
#endif
	
	Trigger->SetCollisionProfileName(L"CP_Trigger");
	Trigger->SetBoxExtent(FVector(50));
}

void ATriggerElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::BitsAs<ETriggerElementTarget   , 4>(bToRegisters, Registers[0], 8, (Target   ));
	RegisterUtilities::BitsAs<ETriggerElementCondition, 4>(bToRegisters, Registers[0], 4, (Condition));
	RegisterUtilities::BitsAs<ETriggerElementAction   , 4>(bToRegisters, Registers[0], 0, (Action   ));
}

void ATriggerElement::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	{
		Trigger->OnComponentBeginOverlap.AddDynamic( this, &ATriggerElement::BeginOverlap);
		Trigger->OnComponentEndOverlap  .AddDynamic( this, &ATriggerElement::EndOverlap);
	});
}

void ATriggerElement::HandleOverlap(bool bOverlapIn, AActor* OtherActor)
{
	const ETriggerElementTarget    TargetAsEnum    = RegisterUtilities::GetBitsAs<ETriggerElementTarget   , 4>(Registers[0], 8);
	const ETriggerElementCondition ConditionAsEnum = RegisterUtilities::GetBitsAs<ETriggerElementCondition, 4>(Registers[0], 4);
	const ETriggerElementAction    ActionAsEnum    = RegisterUtilities::GetBitsAs<ETriggerElementAction   , 4>(Registers[0], 0);
	
	State = bOverlapIn ? 1 : 0;
	if(!EnumHasAnyFlags(ConditionAsEnum, bOverlapIn ? ETriggerElementCondition::OnOverlapIn : ETriggerElementCondition::OnOverlapOut)) return;
	
	/**/ if(OtherActor->IsA<ASingleplayerCharacter>())       { if(!EnumHasAnyFlags(TargetAsEnum, ETriggerElementTarget::Player)) return; }
	else if(OtherActor->Implements<UCubeElementInterface>()) { if(!EnumHasAnyFlags(TargetAsEnum, ETriggerElementTarget::Cubes )) return; }
	else return;
	
	if(EnumHasAnyFlags(ActionAsEnum, ETriggerElementAction::Call))
		OnElementChanged.Broadcast(State);
	
	if(EnumHasAnyFlags(ActionAsEnum, ETriggerElementAction::Destroy))
	{
		if(ICubeElementInterface* GrabbableInterface = Cast<ICubeElementInterface>(OtherActor)) GrabbableInterface->Destroy();
		if(ASingleplayerCharacter* SingleplayerCharacter = Cast<ASingleplayerCharacter>(OtherActor)) SingleplayerCharacter->KillPlayer();
	}
}
