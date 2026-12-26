// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/ScreenBoardElement.h"

#include "PortalSolverTemplates.h"
#include "Engine/Font.h"
#include "Components/TextRenderComponent.h"
#include "Statics/LocalizationStatics.h"

AScreenBoardElement::AScreenBoardElement()
{
 	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	Plane->SetupAttachment(Root);
	
	TRC_Title = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TRC_Title"));
	TRC_Title->SetupAttachment(Plane);
	
	TRC_Up = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TRC_Up"));
	TRC_Up->SetupAttachment(Plane);
	
	TRC_Down = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TRC_Down"));
	TRC_Down->SetupAttachment(Plane);
	
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_O_Inner.SM_O_Inner"));
	Root->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Materials/M_Gray.M_Gray"));
	
	Plane->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane.SM_Plane"));
	Plane->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/ScreenBoard/M_ScreenBoard.M_ScreenBoard"));
	
	Root->SetWorldScale3D(FVector(1.5f, 3.f, .1f));
	Plane->SetRelativeLocation(FVector(0.f, 0.f, -50.f));

	TRC_Title->SetRelativeRotation(FRotator(-90, 0, 90));
	TRC_Up   ->SetRelativeRotation(FRotator(-90, 0, 90));
	TRC_Down ->SetRelativeRotation(FRotator(-90, 0, 90));
	
	TRC_Title->SetRelativeLocation(FVector(-30.f, -41.166667f, 1.f));
	TRC_Up   ->SetRelativeLocation(FVector(-35.f, 6.f, 1.f));
	TRC_Down ->SetRelativeLocation(FVector(-33.f, 12.f, 1.f));

	if(UFont* Font = PortalSolverTemplates::LoadAsset<UFont>(L"/Game/Fonts/F_ArialNarrow.F_ArialNarrow"))
	{
		TRC_Title->SetFont(Font);
		TRC_Up   ->SetFont(Font);
		TRC_Down ->SetFont(Font);
	}

	TRC_Title->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextBottom);
	TRC_Up   ->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextTop);
	TRC_Down ->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextTop);
	
	TRC_Title->SetTextRenderColor(FColor::Black);
	TRC_Up   ->SetTextRenderColor(FColor::Black);
	TRC_Down ->SetTextRenderColor(FColor::Black);
	
	TRC_Title->SetWorldSize(13.f);
	TRC_Up   ->SetWorldSize(24.f);
	TRC_Down ->SetWorldSize(13.5f);
	
	TRC_Title->SetWorldScale3D(FVector(1.f, 0.333f, -10.f));
	TRC_Up   ->SetWorldScale3D(FVector(1.f, 0.333f, -10.f));
	TRC_Down ->SetWorldScale3D(FVector(1.f, 0.333f, -10.f));
}

void AScreenBoardElement::BeginPlay()
{
	Super::BeginPlay();

	TextTitle.IsEmpty() ? TRC_Title->SetVisibility(false) : TRC_Title->SetText(FLocalizationStatics::GetLocalizedText(TextTitle));
	TextUp.IsEmpty()    ? TRC_Up   ->SetVisibility(false) : TRC_Up   ->SetText(FLocalizationStatics::GetLocalizedText(TextUp));
	TextDown.IsEmpty()  ? TRC_Down ->SetVisibility(false) : TRC_Down ->SetText(FLocalizationStatics::GetLocalizedText(TextDown));

	
	Plane->SetCustomPrimitiveDataVector2(0, FVector2D(ScreenNumber / 10, ScreenNumber % 10));
}

void AScreenBoardElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if(TRC_Title) TRC_Title->SetText(FText::FromString(TextTitle));
	if(TRC_Up)    TRC_Up->SetText(FText::FromString(TextUp));
	if(TRC_Down)  TRC_Down->SetText(FText::FromString(TextDown));
	
	if(Plane) Plane->SetCustomPrimitiveDataVector2(0, FVector2D(ScreenNumber / 10, ScreenNumber % 10));
}
