// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/HintElement.h"

#include "PortalSolverUtilities.h"
#include "Elements/WeightCubeElement.h"
#include "Settings/PortalSolverSettings.h"
#include "Components/BillboardComponent.h"
#include "Components/BoxComponent.h"
#include "Elements/LaserCubeElement.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Statics/SolverGunStatics.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI/UI_InGame.h"

AHintElement::AHintElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	
#if WITH_EDITORONLY_DATA
	SpriteComponent = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
	SpriteComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Game/Objects/Elements/Hint/T_Hint_Icon"));
	if (IconTexture.Succeeded())
	{
		SpriteComponent->SetSprite(IconTexture.Object);
		SpriteComponent->bIsScreenSizeScaled = true;
	}
#endif
}

void AHintElement::BeginPlay()
{
	Super::BeginPlay();
	
	FLocalizationStatics::ReplaceLocalizedString(HintTitle, HintTitle);
	FLocalizationStatics::ReplaceLocalizedString(HintText,  HintText);
	FPortalSolverUtilities::FormatKeysInString(HintText);
	
	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	{
		Trigger->OnComponentBeginOverlap.AddDynamic(this, &AHintElement::BeginOverlap);
		Trigger->OnComponentEndOverlap  .AddDynamic(this, &AHintElement::EndOverlap);
	});
}

void AHintElement::HandleActor(bool bOverlapIn, AActor* OtherActor)
{
	if(bBlocked) return;
	
	if (OtherActor->IsA<ASingleplayerCharacter>())
	{
		Changed = 0;
		bPlayerInTrigger = bOverlapIn;
	}
	else if(OtherActor->IsA<AWeightCubeElement>())
	{
		Changed = 1;
		bWeightCubeInTrigger = bOverlapIn;
	}
	else if(OtherActor->IsA<ALaserCubeElement>())
	{
		Changed = 2;
		bLaserCubeInTrigger = bOverlapIn;
	}
	else return;
	
	OnElementChanged.Broadcast(bOverlapIn ? 1 : 0);
	bTriggerOverlapIn = bOverlapIn;
	UpdateTrigger();
}

void AHintElement::UpdateTrigger()
{
	if(bBlocked) return;
	
	const bool bValidTargetObject = 
		(TargetObject == EHintElementTargetObject::WeightCube && bWeightCubeInTrigger) ||
		(TargetObject == EHintElementTargetObject::LaserCube && bLaserCubeInTrigger) ||
		(TargetObject == EHintElementTargetObject::Anything && (bWeightCubeInTrigger || bLaserCubeInTrigger));
	
	const bool bValidTargetPlayer = 
		bPlayerInTrigger && (!bSolverHandRequired || FSolverGunStatics::GetEnabled());
	
	switch(Target)
	{
	case EHintElementTarget::Objects:
		if(bValidTargetObject)
		{
			CallHint();
			if(Changed == 1 || Changed == 2) CallPresenceIn();
		}
		break;

	case EHintElementTarget::Player:
		if(bValidTargetPlayer)
		{
			CallHint();
			if(Changed == 0) CallPresenceIn();
		}
		break;

	case EHintElementTarget::Both:
		if(bValidTargetObject && bValidTargetPlayer)
		{
			CallHint();
			CallPresenceIn();
		}
		break;

	case EHintElementTarget::Anything:
		CallPresenceIn();
		if(bValidTargetObject || bValidTargetPlayer) CallHint();
		break;
	}
	
	CallPresenceOut();
}

void AHintElement::CallPresenceIn()
{
	if(bBlocked || !bOnlyPresence || !bTriggerOverlapIn || !FUserInterfaceStatics::UI_InGame) return;
	
	FUserInterfaceStatics::UI_InGame->SetHintData(HintTitle, HintText, HintTexture, bHintCustomColor ? HintColor : FLinearColor::White);
	FUserInterfaceStatics::UI_InGame->ShowHint();
}

void AHintElement::CallPresenceOut()
{
	if(bBlocked || !bOnlyPresence || bTriggerOverlapIn || !FUserInterfaceStatics::UI_InGame) return;
	
	FUserInterfaceStatics::UI_InGame->HideHint();
	bBlocked = bDoOnce;
}

void AHintElement::CallHint()
{
	if(bBlocked || bOnlyPresence || !FUserInterfaceStatics::UI_InGame) return;
	
	FUserInterfaceStatics::UI_InGame->SetHintData(HintTitle, HintText, HintTexture, bHintCustomColor ? HintColor : FLinearColor::White);
	FUserInterfaceStatics::UI_InGame->CallHint(HintTimer);
	bBlocked = bDoOnce;
}
