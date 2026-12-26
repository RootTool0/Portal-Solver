// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Elements/WireElement.h"

#include "PortalSolverTemplates.h"
#include "Components/InstancedStaticMeshComponent.h"

AWireElement::AWireElement()
{
	Wire = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Wire"));
	SetRootComponent(Wire);
	
	
	Wire->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Plane_Z_Shifted.SM_Plane_Z_Shifted"));

	Wire->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(L"/Game/Objects/Elements/Wire/M_Wire.M_Wire"));
	Wire->SetDefaultCustomPrimitiveDataVector3(0, FVector(ColorDeactivated));
}

void AWireElement::BeginPlay()
{
	Super::BeginPlay();
	SetState(0);
}

#define WIRE_ELEMENT_WIRE_SIZE(x) (x == 0 ? 12.5 * 0.02 : (abs(x) * 0.5 - 12.5) * 0.02)

#define WIRE_ELEMENT_GENERATE_WIRE(FirstVector, LastVector) \
Wire->AddInstance((FTransform(FRotator::ZeroRotator, \
FVector((FirstVector.X + LastVector.X) * 0.5,  (FirstVector.Y + LastVector.Y) * 0.5,  0), \
FVector(WIRE_ELEMENT_WIRE_SIZE(FirstVector.X - LastVector.X), WIRE_ELEMENT_WIRE_SIZE(FirstVector.Y - LastVector.Y), 1))))

#define WIRE_ELEMENT_GENERATE_DOT(Position, bClosedDot) \
Wire->AddInstance((FTransform(FRotator::ZeroRotator, Position, FVector(0.25, 0.25, bClosedDot ? 1.01 : 1))))

void SnapPointZero(FVector& Point)
{
	if (FMath::Abs(Point.X) > FMath::Abs(Point.Y)) Point.Y = 0;
	else Point.X = 0;
}

void SnapPointsPair(FVector& PointA, FVector& PointB)
{
	if (FMath::Abs(PointB.X - PointA.X) > FMath::Abs(PointB.Y - PointA.Y))
		PointA.Y = PointB.Y = (PointA.Y + PointB.Y) * 0.5f;
	else PointA.X = PointB.X = (PointA.X + PointB.X) * 0.5f;
}

#define WIRE_ELEMENT_GRID_SIZE 25
void AWireElement::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	Wire->SetDefaultCustomPrimitiveDataVector3(0, State != 0 ? FVector(ColorActivated) : FVector(ColorDeactivated));
	
	// Snapping [1/2]
	for(FVector& CornerPoint : CornerPoints)
		CornerPoint = FVector(FMath::GridSnap(CornerPoint.X, WIRE_ELEMENT_GRID_SIZE), FMath::GridSnap(CornerPoint.Y, WIRE_ELEMENT_GRID_SIZE), 0);

	// Snapping [2/2]
	if(!CornerPoints.IsEmpty()) SnapPointZero(CornerPoints[0]);
	for(int32 i = 0; i < CornerPoints.Num() - 1; ++i)
	{
		if(i + 1 == CornerPoints.Num() - 1)
		{
			if(FMath::Abs(CornerPoints[i + 1].X - CornerPoints[i].X) > FMath::Abs(CornerPoints[i + 1].Y - CornerPoints[i].Y))
				CornerPoints[i].Y = CornerPoints[i + 1].Y;
			else
				CornerPoints[i].X = CornerPoints[i + 1].X;
		}
		else SnapPointsPair(CornerPoints[i], CornerPoints[i + 1]);
	}

	// Generating Wire
	Wire->ClearInstances();
	
	// First Dot
	WIRE_ELEMENT_GENERATE_DOT(FVector::ZeroVector, FirstDot == EWireElementDotType::Closed);
	if(CornerPoints.IsEmpty()) return;
	WIRE_ELEMENT_GENERATE_WIRE(CornerPoints[0],  FVector::ZeroVector);
	
	// i Wires + i Dots [1...i-1]
	for(int32 i = 0; i < CornerPoints.Num() - 1; ++i)
	{
		WIRE_ELEMENT_GENERATE_DOT(CornerPoints[i], true);
		WIRE_ELEMENT_GENERATE_WIRE(CornerPoints[i], CornerPoints[i + 1]);
	}
	
	// Last Dot
	WIRE_ELEMENT_GENERATE_DOT(CornerPoints[CornerPoints.Num() - 1], LastDot == EWireElementDotType::Closed);
}

void AWireElement::SetState(int8 InState)
{
	State = InState;
	
	Wire->SetCustomPrimitiveDataVector3(0, State != 0 ? FVector(ColorActivated) : FVector(ColorDeactivated));
}
