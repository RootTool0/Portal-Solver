// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Elements/WindowElement.h"

#include "PortalSolverTemplates.h"
#include "PortalSolverUtilities.h"
#include "RegisterUtilities.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Editor/Pse/Shared/enums.h"

/*
 *
 * 											                 (Corner.X; Corner.Z)
 * 	  Corner_UL (8)  ----- Side_U (0, 1) ----- Corner_UR (9)
 * 	      |                                        |
 *        |                                        |
 * 	      |                                        |
 * 	  Side_L (4, 5)                            Side_R (6, 7)
 * 		  |                                        |
 * 		  |                                        |
 * 		  |                                        |
 * 	  Corner_DL (10) ----- Side_D (2. 3) ----- Corner_DR (11)
 * (0; 0)
 * 
 */

AWindowElement::AWindowElement()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Root"));
	SetRootComponent(Root);
	Root->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_Cube.SM_Cube"));
	Root->SetMaterial(0, PortalSolverTemplates::LoadAsset<UMaterial>(TEXT("/Game/Materials/Chamber/Metal/Frame/M_Frame.M_Frame")));
	
	Center = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Center"));
	Center->SetupAttachment(Root);
	Center->SetStaticMesh(PortalSolverTemplates::LoadAsset<UStaticMesh>(L"/Game/Objects/Meshes/SM_II_Outer.SM_II_Outer"));
	
	CenterMaterial = PortalSolverTemplates::LoadAsset<UMaterialInterface>(TEXT("/Game/Materials/Glass/M_Glass_Metal_Grid.M_Glass_Metal_Grid"));
}

void AWindowElement::UpdateRegister(uint8 InIndexAsBit)
{
	if((InIndexAsBit & 0b00000001) != 0)
	{
		Center->SetCollisionResponseToChannel(ECC_GameTraceChannel3, RegisterUtilities::GetBit(Registers[0], 0) ? ECR_Ignore : ECR_Block);
		
		Root  ->SetCollisionResponseToChannel(ECC_GameTraceChannel4, RegisterUtilities::GetBit(Registers[0], 1) ? ECR_Ignore : ECR_Block);
		Center->SetCollisionResponseToChannel(ECC_GameTraceChannel4, RegisterUtilities::GetBit(Registers[0], 1) ? ECR_Ignore : ECR_Block);
	}
	
	if((InIndexAsBit & 0b00000011) != 0)
	{
		uint16 CornerX = RegisterUtilities::GetInt<uint16>(Registers[1], 16);
		uint16 CornerY = RegisterUtilities::GetInt<uint16>(Registers[1],  0);
		
		Root->ClearInstances();
		Root->PreAllocateInstancesMemory(12);
		
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX / 2.f, +2.5f, CornerY - 2.5f), RegisterUtilities::GetBit(Registers[0], 3) ? FVector(CornerX, 5.f, 5.f) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX / 2.f, -2.5f, CornerY - 7.5f), RegisterUtilities::GetBit(Registers[0], 3) ? FVector(CornerX, 5.f, 5.f) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX / 2.f, +2.5f,           2.5f), RegisterUtilities::GetBit(Registers[0], 4) ? FVector(CornerX, 5.f, 5.f) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX / 2.f, -2.5f,           7.5f), RegisterUtilities::GetBit(Registers[0], 4) ? FVector(CornerX, 5.f, 5.f) / 100.f : FVector::ZeroVector));
		
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(/*     */ 2.5f, +2.5f, CornerY / 2.f), RegisterUtilities::GetBit(Registers[0], 5) ? FVector(5.f, 5.f, CornerY) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(/*     */ 7.5f, -2.5f, CornerY / 2.f), RegisterUtilities::GetBit(Registers[0], 5) ? FVector(5.f, 5.f, CornerY) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX - 2.5f, +2.5f, CornerY / 2.f), RegisterUtilities::GetBit(Registers[0], 6) ? FVector(5.f, 5.f, CornerY) / 100.f : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX - 7.5f, -2.5f, CornerY / 2.f), RegisterUtilities::GetBit(Registers[0], 6) ? FVector(5.f, 5.f, CornerY) / 100.f : FVector::ZeroVector));
		
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(/*     */ 5.f, 0, CornerY - 5.f), RegisterUtilities::GetBit(Registers[0],  7) ? FVector(.1f) : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX - 5.f, 0, CornerY - 5.f), RegisterUtilities::GetBit(Registers[0],  8) ? FVector(.1f) : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(/*     */ 5.f, 0,           5.f), RegisterUtilities::GetBit(Registers[0],  9) ? FVector(.1f) : FVector::ZeroVector));
		Root->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CornerX - 5.f, 0,           5.f), RegisterUtilities::GetBit(Registers[0], 10) ? FVector(.1f) : FVector::ZeroVector));
		
		Center->SetMaterial(0, bUseCenterMaterial ? CenterMaterial : FPortalSolverUtilities::GetPortalSolverMaterial(static_cast<EPortalSolverMaterial>(RegisterUtilities::GetInt<uint16>(Registers[0], 16))));
		Center->SetRelativeTransform(FTransform(
			FRotator(0, 90, 0),
			RegisterUtilities::GetBit(Registers[0],  2) ? FVector(CornerX, 5.0f, CornerY) / 2 : FVector::ZeroVector,
			RegisterUtilities::GetBit(Registers[0],  2) ? FVector(4.9f, CornerX/* - 10*/, CornerY/* - 10*/) / 100.f : FVector::ZeroVector
		));
	}
}

void AWindowElement::SynchronizePropertiesAndRegisters(const bool& bToRegisters)
{
	Corner.X = FMath::Max(0, Corner.X);
	Corner.Z = FMath::Max(0, Corner.Z);
	
	RegisterUtilities::SetInt<uint16>(Registers[0], 16, PSE_MATERIAL_WINDOW_GLASS_METAL_GRID);
	
	RegisterUtilities::Bit        (bToRegisters, Registers[0], 10, bCornerDR);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  9, bCornerDL);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  8, bCornerUR);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  7, bCornerUL);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  6, bSideR);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  5, bSideL);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  4, bSideD);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  3, bSideU);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  2, bCenterVisible);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  1, bPassSolverGun);
	RegisterUtilities::Bit        (bToRegisters, Registers[0],  0, bPassLasers);
	RegisterUtilities::Int<uint16>(bToRegisters, Registers[1], 16, Corner.X);
	RegisterUtilities::Int<uint16>(bToRegisters, Registers[1],  0, Corner.Z);
	
	Corner.X = FMath::Max(0, Corner.X);
	Corner.Z = FMath::Max(0, Corner.Z);
}
