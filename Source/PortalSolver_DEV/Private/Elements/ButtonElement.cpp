// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/ButtonElement.h"

#include "PortalSolverTemplates.h"
#include "Elements/WeightCubeElement.h"
#include "PS_AudioComponent.h"
#include "Components/BoxComponent.h"

#define BUTTON_ELEMENT_Z_LOCATION 31.f
#define BUTTON_ELEMENT_Z_EXTENT 3.5f

#define BUTTON_ELEMENT_Z_MAX 0.f
#define BUTTON_ELEMENT_Z_MID -1.f * BUTTON_ELEMENT_Z_EXTENT
#define BUTTON_ELEMENT_Z_MIN -2.f * BUTTON_ELEMENT_Z_EXTENT

AButtonElement::AButtonElement()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Button = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button"));
	SetRootComponent(Button);
	
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(RootComponent);
	
	PS_AU_Button = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_Button"));
	
	Button->SetRenderCustomDepth(true);
	Button->SetCustomDepthStencilValue(0b00000011);
	Button->SetDefaultCustomPrimitiveDataVector3(0, FVector(PORTAL_SOLVER_DEFAULT_DEACTIVATED_COLOR));
	
	Trigger->SetBoxExtent(FVector(45, 45, BUTTON_ELEMENT_Z_EXTENT));
	Trigger->SetRelativeLocation(FVector(0, 0, BUTTON_ELEMENT_Z_LOCATION));
	Trigger->SetRelativeRotation(FRotator(0, -45, 0));
	// Z Min = 31 - 3.5
	// Z Mid = 31
	// Z Max = 31 + 3.5
	
	PS_AU_Button->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	
	Button->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Button/SM_Button.SM_Button"));
	
	SoundPress = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Button/SW_Button_Press.SW_Button_Press");
	SoundRelease = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/Button/SW_Button_Release.SW_Button_Release");
	SoundAttenuation = PortalSolverTemplates::LoadAsset<USoundAttenuation>(L"/Game/SFX/Button/SA_Button.SA_Button");

	FloorMaterial = PortalSolverTemplates::LoadAsset<UMaterialInterface>(L"/Game/Materials/Chamber/Floor/White/M_Floor.M_Floor");
}

void AButtonElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000011) != 0) UpdateStateColor();
}

void AButtonElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	RegisterUtilities::FLinearColor(bToRegisters, Registers[1], 0, ColorActivated  );
	RegisterUtilities::FLinearColor(bToRegisters, Registers[2], 0, ColorDeactivated);
}

void AButtonElement::UpdateStateColor()
{
	Button->SetCustomPrimitiveDataVector3(0, FVector(RegisterUtilities::GetFLinearColor(Registers[State != 0 ? 1 : 2], 0)));
}

void AButtonElement::BeginPlay()
{
	Super::BeginPlay();
	
	Button->SetCustomPrimitiveDataFloat(4, 0.f);
	
	Trigger->OnComponentBeginOverlap.AddDynamic( this, &AButtonElement::BeginOverlap);
	Trigger->OnComponentEndOverlap  .AddDynamic( this, &AButtonElement::EndOverlap);
	
	SetActorTickEnabled(false);
}

void AButtonElement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	float Z = CalcZ();
	Button->SetCustomPrimitiveDataFloat(4, Z);
	
	int8 NewState = Z < BUTTON_ELEMENT_Z_MID ? 1 : 0;
	if(NewState != State)
	{
		State = NewState;
		
		UpdateStateColor();
		PS_AU_Button->PlaySound(State != 0 ? SoundPress : SoundRelease, GetActorLocation(), false, SoundAttenuation);
		Trigger->SetCollisionResponseToChannel(ECC_GameTraceChannel3, State != 0 ? ECR_Ignore : ECR_Block);
		OnElementChanged.Broadcast(State);
	}
	
	if(OtherActors.IsEmpty())
		SetActorTickEnabled(false);
}

void AButtonElement::BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult)
{
	if(AWeightCubeElement* WeightCubeElement = Cast<AWeightCubeElement>(OtherActor))
		WeightCubeElement->SetState(true);
	
	OtherActors.Add(OtherActor);
	SetActorTickEnabled(true);
}

void AButtonElement::EndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(AWeightCubeElement* WeightCubeElement = Cast<AWeightCubeElement>(OtherActor))
		WeightCubeElement->SetState(false);
	
	OtherActors.Remove(OtherActor);
	
	// if(!OtherActors.IsEmpty()) return;
	
	/*
	SetActorTickEnabled(false);
	State = 0;
	UpdateState();
	Button->SetCustomPrimitiveDataFloat(4, 0.f);
	*/
	
}

// Возвращает расстояние ОТНОСИТЕЛЬНО верхнего края триггера, то есть
// BUTTON_ELEMENT_Z_MAX - Верхняя часть, отжата (0)
// BUTTON_ELEMENT_Z_MIN - Минимум, нажата полностью
float AButtonElement::CalcZ()
{
	float Result = BUTTON_ELEMENT_Z_MAX;
	
	const FVector UpVector = GetActorUpVector();
	const FVector Location = GetActorLocation() + (UpVector * (BUTTON_ELEMENT_Z_LOCATION + BUTTON_ELEMENT_Z_EXTENT));
	
	for(const TWeakObjectPtr<AActor>& OtherActorPtr : OtherActors)
	{
		AActor* OtherActor = OtherActorPtr.Get();
		if(!OtherActor) continue;
		
		USceneComponent* OtherSceneComponent = OtherActor->GetRootComponent();
		if(!OtherSceneComponent) continue;
		
		FVector Vertices[8];
	    const FTransform& OtherActorTransform = OtherActor->GetActorTransform();
		OtherSceneComponent->GetLocalBounds().GetBox().GetVertices(Vertices);
		
		for(FVector& Vertice : Vertices)
		{
			Result = FMath::Min(Result, FVector::PointPlaneDist(OtherActorTransform.TransformPosition(Vertice), Location, UpVector));
			if(Result < BUTTON_ELEMENT_Z_MIN) return BUTTON_ELEMENT_Z_MIN;
		}
	}
	
	return Result;
}
