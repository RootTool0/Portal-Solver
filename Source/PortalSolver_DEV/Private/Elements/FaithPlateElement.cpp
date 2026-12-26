// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/FaithPlateElement.h"

#include "PortalSolverMacros.h"
#include "PortalSolverTemplates.h"
#include "PS_AudioComponent.h"
#include "RegisterUtilities.h"
#include "Components/BoxComponent.h"
#include "Gameframework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Statics/SolverGunStatics.h"

static bool CalculateParabolicLaunch(float InDistanceX, float InTargetZ, float InGravity, FVector2D& OutVelocity, float& OutTimeTotal, float& OutVertexX, int16& OutVertexZ)
{
	OutVertexZ = static_cast<int16>(FMath::Max3(static_cast<float>(OutVertexZ), 0.f, InTargetZ));
    
	float TimeToPeak = FMath::Sqrt(2.f * OutVertexZ / InGravity);
	float TimeToTarget = FMath::Sqrt(2.f * (OutVertexZ - InTargetZ) / InGravity);
	OutTimeTotal = TimeToPeak + TimeToTarget;
	
	if(FMath::IsNearlyZero(OutTimeTotal)) return false;
	
	OutVelocity = FVector2D(InDistanceX / OutTimeTotal, InGravity * TimeToPeak);
	OutVertexX = OutVelocity.X * TimeToPeak;
	
	return true;
}

AFaithPlateElement::AFaithPlateElement()
{
	PrimaryActorTick.bCanEverTick = false;

	FaithPlate = CreateDefaultSubobject<USkeletalMeshComponent>("FaithPlate");
	SetRootComponent(FaithPlate);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>("Trigger");
	Trigger->SetupAttachment(FaithPlate);

	Collision = CreateDefaultSubobject<UBoxComponent>("Collision");
	Collision->SetupAttachment(FaithPlate);
	
	PS_AU_FaithPlate = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_FaithPlate"));
	
	FaithPlate->SetAnimationMode(EAnimationMode::Type::AnimationSingleNode);
	FaithPlate->AnimationData.bSavedPlaying = false;
	FaithPlate->AnimationData.bSavedLooping = false;
	FaithPlate->SetRenderCustomDepth(true);
	FaithPlate->SetCustomDepthStencilValue(0b00000011);
	FaithPlate->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
	FaithPlate->SetDefaultCustomPrimitiveDataFloat(3, 0);
	
	Trigger->SetRelativeLocation(FVector(0, 0, 20));
	Trigger->SetBoxExtent(FVector(32, 64, 16));
	
	Collision->SetRelativeLocation(FVector(0, 0, -36));
	Collision->SetBoxExtent(FVector(50, 100, 36));
	Collision->SetCollisionProfileName(L"BlockAll");
	
	PS_AU_FaithPlate->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	FaithPlate->SetSkeletalMesh(PortalSolverTemplates::LoadAsset<USkeletalMesh>(L"/Game/Objects/Elements/FaithPlate/SkM_FaithPlate.SkM_FaithPlate"));
	
	SoundLaunch = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/FaithPlate/SW_FaithPlate_Launch.SW_FaithPlate_Launch");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/FaithPlate/SA_FaithPlate.SA_FaithPlate");
}

#if WITH_EDITOR
void AFaithPlateElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	UWorld* World = GetWorld();
	if(!World) return;
	FlushPersistentDebugLines(World);
	
	FVector LocalTarget = InverseTransformPosition(bGlobalCoordinates, TargetPoint);
	int16 LocalVertexZ = bGlobalCoordinates ? (VertexZ - static_cast<int16>(GetActorLocation().Z)) : VertexZ;
	float Gravity = FMath::Abs(World->GetGravityZ());
	
	FVector2D Velocity2D;
	float TimeTotal;
	float VertexX;
	CalculateParabolicLaunch(FVector2D(LocalTarget.X, LocalTarget.Y).Length(), LocalTarget.Z, Gravity, Velocity2D, TimeTotal, VertexX, LocalVertexZ);
	
	FVector2D DirectionXY = FVector2D(LocalTarget.X, LocalTarget.Y).GetSafeNormal();
	
	for(int32 i = 0; i < 3; ++i)
		DrawDebugCircle(World, TransformPosition(!bGlobalCoordinates, TargetPoint), i * 5 + 15, 6, FColor::White, true, -1.f, 0, 2.f, FVector::ForwardVector, FVector::RightVector, false);
	
	FVector PrevPoint = GetActorLocation();
	for(int32 i = 1; i <= FAITH_PLATE_ELEMENT_DEBUG_NUM_SEGMENTS; ++i)
	{
		float TimeAlpha = (static_cast<float>(i) / FAITH_PLATE_ELEMENT_DEBUG_NUM_SEGMENTS) * TimeTotal;
		float CurrentZ = (Velocity2D.Y * TimeAlpha) - (0.5f * Gravity * FMath::Square(TimeAlpha));
		FVector CurrentPoint = GetActorTransform().TransformPosition(FVector(DirectionXY * Velocity2D.X * TimeAlpha, CurrentZ));
		
		if(i % 2 == 0) PrevPoint = CurrentPoint;
		else DrawDebugLine(World, PrevPoint, CurrentPoint, FColor::Red, true, -1.f, 0, 2.f);
	}
}
#endif

void AFaithPlateElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00011001) != 0) RecalculateVelocity();
	if((InIndexAsBit & 0b00000010) != 0) FaithPlate->SetCustomPrimitiveDataVector3(0, FVector(RegisterUtilities::GetFColor(Registers[1], 0)));
	if((InIndexAsBit & 0b00000100) != 0) FaithPlate->SetCustomPrimitiveDataVector3(4, FVector(RegisterUtilities::GetFColor(Registers[2], 0)));
}

void AFaithPlateElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	if(bToRegisters)
	{
		TargetPoint.X = FMath::Clamp(FMath::RoundToInt(TargetPoint.X), -32768, 32767);
		TargetPoint.Y = FMath::Clamp(FMath::RoundToInt(TargetPoint.Y), -32768, 32767);
		TargetPoint.Z = FMath::Clamp(FMath::RoundToInt(TargetPoint.Z), -32768, 32767);
		VertexZ = FMath::Clamp(VertexZ, -32768, 32767);
	}
	
	RegisterUtilities::Bit         (bToRegisters, Registers[0],  1, bReleaseObjectOnLaunch);
	RegisterUtilities::Bit         (bToRegisters, Registers[0],  0, bGlobalCoordinates);
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1],  0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2],  0, ColorDeactivated);
	RegisterUtilities::Int<int16>  (bToRegisters, Registers[3], 16, TargetPoint.X);
	RegisterUtilities::Int<int16>  (bToRegisters, Registers[3],  0, TargetPoint.Y);
	RegisterUtilities::Int<int16>  (bToRegisters, Registers[4], 16, TargetPoint.Z);
	RegisterUtilities::Int<int16>  (bToRegisters, Registers[4],  0, VertexZ);
}

void AFaithPlateElement::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetCollisionProfileName(TEXT("CP_FaithPlateTrigger"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AFaithPlateElement::BeginOverlap);
	Trigger->OnComponentEndOverlap  .AddDynamic(this, &AFaithPlateElement::EndOverlap);
	
	RecalculateVelocity();
	SetState(State);
}

void AFaithPlateElement::SetState(int8 InState)
{
	State = InState;
	
	FaithPlate->SetCustomPrimitiveDataFloat(3, State != 0 ? 1 : 2);
	
	if(State != 0)
	{
		if(!CachedActors.IsEmpty()) PlayAnimation();
		CachedActors.RemoveAll([this](AActor* Actor){ ThrowActor(Actor); return true; });
	}
}

void AFaithPlateElement::RecalculateVelocity()
{
	bGlobalCoordinates = RegisterUtilities::GetBit(Registers[0], 0);
	TargetPoint = FVector
	(
		RegisterUtilities::GetInt<int16>(Registers[3], 16),
		RegisterUtilities::GetInt<int16>(Registers[3],  0),
		RegisterUtilities::GetInt<int16>(Registers[4], 16)
	);
	VertexZ = RegisterUtilities::GetInt<int16>(Registers[4], 0);
	
	FVector LocalTarget = InverseTransformPosition(bGlobalCoordinates, TargetPoint);
	int16 LocalVertexZ = bGlobalCoordinates ? (VertexZ - static_cast<int16>(GetActorLocation().Z)) : VertexZ;
	
	FVector2D Velocity2D;
	float TimeTotal;
	float VertexX;
	if(!CalculateParabolicLaunch(FVector2D(LocalTarget.X, LocalTarget.Y).Length(), LocalTarget.Z, FMath::Abs(GetWorld()->GetGravityZ()), Velocity2D, TimeTotal, VertexX, LocalVertexZ))
	{
		Velocity3D = FVector::ZeroVector;
		return;
	}
	
	FVector2D VelocityXY = FVector2D(LocalTarget.X, LocalTarget.Y).GetSafeNormal() * Velocity2D.X;
	FVector LocalVelocity3D = FVector(VelocityXY.X, VelocityXY.Y, Velocity2D.Y);
	
	Velocity3D = GetActorTransform().TransformVector(LocalVelocity3D);
}

void AFaithPlateElement::BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(!OtherActor || !OtherComp) return;
	if(State == 0)
	{
		CachedActors.AddUnique(OtherActor);
		return;
	}
	
	ThrowActor(OtherActor);
	PlayAnimation();
}

void AFaithPlateElement::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(!OtherActor || OtherActor == this) return;
	if(State == 0) CachedActors.Remove(OtherActor);
}

void AFaithPlateElement::ThrowActor(AActor* Actor)
{
	if(ACharacter* OtherCharacter = Cast<ACharacter>(Actor))
	{
		OtherCharacter->GetCharacterMovement()->StopMovementImmediately();
		OtherCharacter->LaunchCharacter(Velocity3D, true, true);
	}
	else if(UPrimitiveComponent* Primitive = Cast<UPrimitiveComponent>(Actor->GetRootComponent()))
		if(Primitive->IsAnySimulatingPhysics())
			Primitive->SetPhysicsLinearVelocity(Velocity3D, false);
	
	if(RegisterUtilities::GetBit(Registers[0],  1))
		FSolverGunStatics::Release(false, false, Actor);
}

void AFaithPlateElement::PlayAnimation()
{
	FaithPlate->PlayAnimation(AnimSequence, false);
	PS_AU_FaithPlate->PlaySound(SoundLaunch, GetActorLocation(), false, SoundAttenuation);
}
