// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/AntiExpropriationFieldElement.h"

#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Sound/SoundCue.h"
#include "Interfaces/CubeElementInterface.h"
#include "Statics/SolverGunStatics.h"

AAntiExpropriationFieldElement::AAntiExpropriationFieldElement()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Emmiter = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Emmiter"));
	SetRootComponent(Emmiter);
	
	Field = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Field"));
	Field->SetupAttachment(Emmiter);

	PS_AU_Fizzler = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Fizzler"));
	
	Emmiter->SetCollisionResponseToChannel(ECC_EngineTraceChannel4, ECR_Ignore);
	
	Field->SetRelativeRotation(FRotator(0.f, 0.f, -90.f));
	
	PS_AU_Fizzler->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);

	Field  ->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	Emmiter->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/AntiExpropriationField/SM_AntiExpropriationField.SM_AntiExpropriationField"));
	
	Field->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/AntiExpropriationField/M_Field.M_Field"));
	
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/AntiExpropriationField/SA_AntiExpropriationField.SA_AntiExpropriationField");
	SoundCue = PortalSolverTemplates::LoadAsset<USoundCue>(L"/Game/SFX/AntiExpropriationField/SC_AntiExpropriationField.SC_AntiExpropriationField");
	SoundEnd = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/AntiExpropriationField/SW_AntiExpropriationField_End.SW_AntiExpropriationField_End");
}

/*
FLinearColor GetColor(EAntiExpropriationFieldElementType Type)
{
	switch(Type)
	
	case EAntiExpropriationFieldElementType::DestroyPlayer:          return FLinearColor(1.f, .06275f, .11765f);     (R=1.000000,G=0.062750,B=0.117650,A=1.000000)
	case EAntiExpropriationFieldElementType::DestroyObject:          return FLinearColor(.34902f, 1.f, 1.f);         (R=0.349020,G=1.000000,B=1.000000,A=1.000000)
	case EAntiExpropriationFieldElementType::DestroyPlayerAndObject: return FLinearColor(.94118f, .35686f, .36863f); (R=0.941180,G=0.356860,B=0.368630,A=1.000000)
	
	case EAntiExpropriationFieldElementType::SolverGunSwitcher: return FLinearColor(1.f, 0.f, 1.f);
	case EAntiExpropriationFieldElementType::SolverGunEnabler:  return FLinearColor(1.f, 0.f, 1.f);
	case EAntiExpropriationFieldElementType::SolverGunDisabler: return FLinearColor(1.f, 0.f, 1.f);
	}
	return FLinearColor(1.f, 0.f, 1.f);
}
*/

void AAntiExpropriationFieldElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000010) != 0)
	{
		const FVector ColorAsVector = FVector(RegisterUtilities::GetFLinearColor(Registers[1], 0));
		Field  ->SetCustomPrimitiveDataVector3(0, ColorAsVector);
		Emmiter->SetCustomPrimitiveDataVector3(0, ColorAsVector);
	}
	
	if((InIndexAsBit & 0b00000100) != 0)
	{
		uint16 CornerX = RegisterUtilities::GetInt<uint16>(Registers[2], 16);
		uint16 CornerY = RegisterUtilities::GetInt<uint16>(Registers[2],  0);
		
		Field->SetRelativeTransform(FTransform(FRotator(0.f, 0.f, -90.f), FVector(CornerX, 0, CornerY) / 2, FVector(CornerX, CornerY - 20.f, 1) * 0.01));
		
		Emmiter->ClearInstances();
		for(int32 i = 0; i < FMath::Floor(CornerY / 200); ++i)
		{
			const int32 H = 200 * i + 100;
			Emmiter->AddInstance(FTransform(FVector(0, 0, H)));
			Emmiter->AddInstance(FTransform(FRotator(0.f, 180.f, 0.f), FVector(CornerX, 0, H)));
		}
	}
}

void AAntiExpropriationFieldElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(bToRegisters)
	{
		Corner.X = FMath::Max(0, Corner.X);
		Corner.Z = FMath::Max(0, Corner.Z);
	}
	
	RegisterUtilities::BitsAs<EAntiExpropriationFieldElementSolverGunAction, 4>(bToRegisters, Registers[0],  2, SolverGunAction);
	RegisterUtilities::Bit                                                     (bToRegisters, Registers[0],  1, bKillPlayer);
	RegisterUtilities::Bit                                                     (bToRegisters, Registers[0],  0, bDestroyObjects);
	RegisterUtilities::FLinearColor                                            (bToRegisters, Registers[1],  0, Color);
	RegisterUtilities::Int<uint16>                                             (bToRegisters, Registers[2], 16, Corner.X);
	RegisterUtilities::Int<uint16>                                             (bToRegisters, Registers[2],  0, Corner.Z);
}

void AAntiExpropriationFieldElement::BeginPlay()
{
	Super::BeginPlay();
	
	Field->SetCollisionProfileName(TEXT("CP_AntiExpropriationField"));
	
	Field->OnComponentBeginOverlap.AddDynamic(this, &AAntiExpropriationFieldElement::BeginOverlap);
	Field->OnComponentEndOverlap  .AddDynamic(this, &AAntiExpropriationFieldElement::EndOverlap);
	
	UpdateState();
}

void AAntiExpropriationFieldElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	PS_AU_Fizzler->SetLocationOnSquareAtFPS(GetActorLocation(), GetActorTransform().TransformPosition(
		FVector(RegisterUtilities::GetInt<uint16>(Registers[1], 16), 0, RegisterUtilities::GetInt<uint16>(Registers[1], 0))
	));
}

void AAntiExpropriationFieldElement::BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult)
{
	if(!OtherActor || OtherActor == this) return;
	if(State == 0)
	{
		CachedActors.AddUnique(OtherActor);
		return;
	}
	
	Field->SetCustomPrimitiveDataFloat(5, 1.f);
	HandleDestroyActor(OtherActor);
}

void AAntiExpropriationFieldElement::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(!OtherActor || OtherActor == this) return;
	if(State == 0)
	{
		CachedActors.Remove(OtherActor);
		return;
	}
	
	Field->SetCustomPrimitiveDataFloat(5, 0.f);
}

void AAntiExpropriationFieldElement::UpdateState()
{
	if(State != 0)
	{
		CachedActors.RemoveAll([this](AActor* Actor){ HandleDestroyActor(Actor); return true; });
		PS_AU_Fizzler->PlaySoundCue(SoundCue, GetActorLocation(), true, SoundAttenuation);
	}
	else PS_AU_Fizzler->PlaySound(SoundEnd, GetActorLocation(), false, SoundAttenuation);
	
	// PS_AU_Fizzler->SetLocationOnSquareAtFPS(GetActorLocation(), GetActorLocation() + GetActorTransform().TransformPosition(Corner));
	Field->SetHiddenInGame(State == 0, true);
	SetActorTickEnabled(State != 0);
}

void AAntiExpropriationFieldElement::HandleDestroyActor(AActor* Actor)
{
	if(!Actor) return;
	
	if(RegisterUtilities::GetBit(Registers[0],  0))
		if(ICubeElementInterface* GrabbableInterface = Cast<ICubeElementInterface>(Actor))
			GrabbableInterface->Destroy();
	
	if(ASingleplayerCharacter* SingleplayerCharacter = Cast<ASingleplayerCharacter>(Actor))
	{
		switch(RegisterUtilities::GetBitsAs<EAntiExpropriationFieldElementSolverGunAction, 4>(Registers[0], 2))
		{
		default:
		case EAntiExpropriationFieldElementSolverGunAction::None: break;
		case EAntiExpropriationFieldElementSolverGunAction::Switch:  FSolverGunStatics::SwitchEnabled();   break;
		case EAntiExpropriationFieldElementSolverGunAction::Enable:  FSolverGunStatics::SetEnabled(true);  break;
		case EAntiExpropriationFieldElementSolverGunAction::Disable: FSolverGunStatics::SetEnabled(false); break;
		case EAntiExpropriationFieldElementSolverGunAction::Release: FSolverGunStatics::ReleaseIfFrozen(); break;
		}
		
		if(RegisterUtilities::GetBit(Registers[0], 1))
			SingleplayerCharacter->KillPlayer();
	}
}
