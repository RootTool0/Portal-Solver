// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Pse/PseStatics.h"

#include "Windows/AllowWindowsPlatformTypes.h"
#include <windows.h>
// ReSharper disable once CppUnusedIncludeDirective
#include "Windows/HideWindowsPlatformTypes.h"

#include "Editor/Pse/PseBuffer.h"
#include "Engine/StaticMeshActor.h"
#include "Nagato/NagatoStatics.h"
#include "PortalSolverUtilities.h"
#include "Base/BaseElement.h"
#include "GameCore/PortalSolver.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Statics/FlashlightStatics.h"
#include "Statics/SolverGunStatics.h"
#include "Editor/Pse/PseUtilities.h"
#include "Statics/LevelLoaderStatics.h"
#include "PortalSolverTemplates.h"
#include "Interfaces/CubeElementInterface.h"

// Fuck the UE
/*
#ifdef __JETBRAINS_IDE__
	static constexpr uint32 PseBufferDefaultDataSize = 368134;
	static constexpr uint8 PseBufferDefaultData[] = {};
#else
	#include "Editor/Pse/PseBufferDefaultData.h"
#endif
*/

void FPseStatics::Initialize()
{
	GPseSharedMemoryHandle = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(FPseBuffers), TEXT("Local\\PortalSolverEditorSDK"));
	if(!GPseSharedMemoryHandle)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("[FPseStatics] Failed to Create!"));
		return;
	}

	void* pBuf = MapViewOfFile(GPseSharedMemoryHandle, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(FPseBuffers));
	if(!pBuf)
	{
		CloseHandle(GPseSharedMemoryHandle);
		GPseSharedMemoryHandle = nullptr;
		return;
	}
	
	GPseBuffers = new(pBuf) FPseBuffers();
	GPseCommandBuffer = &GPseBuffers->PseCommandBuffer;
	GPseEventBuffer = &GPseBuffers->PseEventBuffer;
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, TEXT("[FPseStatics]: Ready!"));
}

void FPseStatics::Deinitialize()
{
	if(GPseBuffers) UnmapViewOfFile(GPseBuffers);
	if(GPseSharedMemoryHandle) CloseHandle(GPseSharedMemoryHandle);

	GPseBuffers = nullptr;
	GPseCommandBuffer = nullptr;
	GPseEventBuffer = nullptr;
	GPseSharedMemoryHandle = nullptr;
}

void FPseStatics::InitializeToWorld()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "[FPseStatics] InitializeToWorld...");
	
	FNagatoStatics::ReadyCallback = nullptr;
	FNagatoStatics::AnyElementChangedCallback = &FPseStatics::OnNagatoAnyElementChanged;
	FNagatoStatics::InitializeToWorld();
	
	if(bNeedPushResultForInitializeCommand)
	{
		GPseCommandBuffer->Write(InitializeCommandSlotIndex, FPseData::Create(PSE_RESULT_SUCCESS));
		bNeedPushResultForInitializeCommand = false;
	}
}

void FPseStatics::DeinitializeFromWorld()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, "FPseStatics::DeinitializeFromWorld");
	FNagatoStatics::DeinitializeFromWorld();
}

void FPseStatics::OnNagatoAnyElementChanged(ABaseElement* BaseElement, int8 Value)
{
	GPseEventBuffer->Write
	(
		FPseData::Create(PSE_EVENT_ELEMENT_CHANGED)
			.Set<0, PseGUID>(BaseElement->NagatoGUID)
			.Set<8, uint64>(BaseElement->PseCallback)
			.Set<16, int8>(Value)
	);
}

void FPseStatics::Tick(float DeltaTime)
{
	if(!GPseCommandBuffer) return;
	
	for(uint8 _ = 0; _ < PSE_MAX_COMMANDS_PER_TICK; ++_)
	{
		FPseData PseData;
		uint32 SlotIndex;
		if(!GPseCommandBuffer->TryGet(PseData, SlotIndex)) return;
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Magenta, FString::Printf(L"[FPseStatics] Got: 0x%08X", PseData.Command));
		
		if(PseData.Command != PSE_COMMAND_GAME_INITIALIZE && UPortalSolver::LevelName != ELevelName::PseWorld)
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_ERROR_GAME_NOT_INITIALIZED));
			continue;
		}
		
		if(PseData.Command == PSE_COMMAND_REPLACE)
		{
			USoundWave* SoundWave = PortalSolverTemplates::LoadAsset<USoundWave>(L"/Game/SFX/BreakingGlass/STREAMING-window-smashed-small-smartsound-fx-1-00-02.STREAMING-window-smashed-small-smartsound-fx-1-00-02");
			
			USoundAttenuation* SoundAttenuation = NewObject<USoundAttenuation>(GetTransientPackage(), NAME_None, RF_Transient);
			SoundAttenuation->Attenuation.DistanceAlgorithm = EAttenuationDistanceModel::Linear;
			SoundAttenuation->Attenuation.AttenuationShapeExtents = FVector(300.f); 
			SoundAttenuation->Attenuation.FalloffDistance = 300.f;
			SoundAttenuation->Attenuation.bSpatialize = true;
			
			UGameplayStatics::PlaySoundAtLocation(GPortalSolver->GetWorld(), SoundWave, FVector::ZeroVector, FRotator::ZeroRotator, .1f, 1.f, 0.f, SoundAttenuation);
			
			PseData.Result = PSE_RESULT_ERROR_COMMAND_NOT_IMPLEMENTED;
			const uint8 Data[60] =
			{
				0x9E,
				0x93,
				0x81,
				0x9D,
				0x85,
				0x80,
				0xBD,
				0x95,
				0xA5,
				0x82,
				0x80,
				0x9D,
				0x81,
				0x8E,
				0x95,
				0x9D,
				0x8A,
				0x80,
				0xBD,
				0x95,
				0xA5,
				0x97,
				0x80,
				0x8D,
				0xA5,
				0x8E,
				0x8A,
				0x89,
				0x80,
				0xA5,
				0x9D,
				0x9E,
				0x81,
				0x9D,
				0x9B,
				0x87,
				0x91,
				0x99,
				0x80,
				0x8D,
				0xBD,
				0x80,
				0x8D,
				0x8A,
				0x9D,
				0x99,
				0xBE,
				
				0x89,
				0x81,
				0x95,
				0xB5,
				0x8E,
				0x85,
				0xA1,
				0x87,
				0x8C,
				0xB7,
				0xA5,
				0x85,
				0x83
			};
			
			FMemory::Memcpy(PseData.Data, Data, 60);
			
			GPseCommandBuffer->Write(SlotIndex, PseData);
			continue;
		}
		
		switch(PseData.Command & 0xFFF00000)
		{
		default: break;
		case PSE_COMMAND_GAME:         if(HandleGameCommand       (PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_PLAYER:       if(HandlePlayerCommand     (PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_SOLVER_GUN:   if(HandleSolverGunCommand  (PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_FLASHLIGHT:   if(HandleFlashlightCommand (PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_STATIC_MESH:  if(HandleStaticMeshCommand (PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_DYNAMIC_MESH: if(HandleDynamicMeshCommand(PseData, SlotIndex)) continue; break;
		case PSE_COMMAND_ELEMENT:      if(HandleElementCommand    (PseData, SlotIndex)) continue; break;
		}
		
		GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_ERROR_COMMAND_NOT_FOUND));
	}
	
	GPseEventBuffer->Write(FPseData::Create(PSE_EVENT_GAME_TICK_OVERFLOW));
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("[FPseStatics] TICK OVERFLOW!"));
}

bool FPseStatics::HandleGameCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_GAME_SET_CHEATS_ENABLED:
		{
			Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->bCheatsEnabled = PseData.Get<0, int8>() != 0;
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_GAME_GET_CHEATS_ENABLED:
		{
			RETURN_SUCCESS_DATA(int8, Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->bCheatsEnabled ? 1 : 0)
			break;
		}
		
	case PSE_COMMAND_GAME_SET_CHEATS_NOCLIP:
		{
			Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->bCheatsNoclip = PseData.Get<0, int8>() != 0;
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_GAME_GET_CHEATS_NOCLIP:
		{
			RETURN_SUCCESS_DATA(int8,Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->bCheatsNoclip ? 1 : 0)
			break;
		}
		
	case PSE_COMMAND_GAME_SET_GRAVITY:
		{
			GPortalSolver->GetWorld()->GetWorldSettings()->GlobalGravityZ = PseData.Get<0, float>();
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_GAME_GET_GRAVITY:
		{
			RETURN_SUCCESS_DATA(float, GPortalSolver->GetWorld()->GetWorldSettings()->GlobalGravityZ);
			break;
		}
		
	case PSE_COMMAND_GAME_CHECK_GUID_IS_VALID:
		{
			RETURN_SUCCESS_DATA(int8, FNagatoStatics::DynamicObjects.Contains(PseData.Get<0, PseGUID>()) ? 1 : 0)
			break;
		}
		
	case PSE_COMMAND_GAME_INITIALIZE:
		{
			UPortalSolver::LevelType = ELevelType::Pse | ELevelType::Game;
			FLevelLoaderStatics::LoadLevelShort(ELevelName::PseWorld);
			
			bNeedPushResultForInitializeCommand = true;
			InitializeCommandSlotIndex = SlotIndex;
			break;
		}
		
	case PSE_COMMAND_GAME_DEINITIALIZE:
		{
			// TODO PSE: Do better than me
			DeinitializeFromWorld();
			UPortalSolver::LevelType = ELevelType::MainMenu;
			FLevelLoaderStatics::LoadLevelShort(ELevelName::MainMenu);
			
			RETURN_SUCCESS()
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandlePlayerCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_PLAYER_SET_LOCATION:
		{
			UPortalSolver::BaseCharacter->SetActorLocation(PseVector3ToFVector(PseData.Get<0, PseVector3>()));
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_PLAYER_GET_LOCATION:
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, PseVector3>(FVectorToPseVector3(UPortalSolver::BaseCharacter->GetActorLocation())));
			break;
		}
		
	case PSE_COMMAND_PLAYER_SET_ROTATION:
		{
			UPortalSolver::PlayerController->SetControlRotation(PseQuatToFQuat(PseData.Get<0, PseQuat>()).Rotator());
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_PLAYER_GET_ROTATION:
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, PseQuat>(FQuatToPseQuat(UPortalSolver::PlayerController->GetControlRotation().Quaternion())));
			break;
		}
		
	case PSE_COMMAND_PLAYER_SPAWN:
		{
			Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->SpawnPlayer();
			break;
		}
	case PSE_COMMAND_PLAYER_KILL:
		{
			Cast<ASingleplayerCharacter>(UPortalSolver::BaseCharacter.Get())->KillPlayer();
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandleSolverGunCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_SOLVER_GUN_SET_ENABLED:
		{
			FSolverGunStatics::SetEnabled(PseData.Get<0, int8>() != 0);
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_SOLVER_GUN_GET_ENABLED:
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, int8>(FSolverGunStatics::GetEnabled() ? 1 : 0));
			break;
		}
		
	case PSE_COMMAND_SOLVER_GUN_ACTION_USE:
		{
			FSolverGunStatics::Use();
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_SOLVER_GUN_ACTION_RELEASE:
		{
			FSolverGunStatics::Release(false);
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_SOLVER_GUN_ACTION_THROW:
		{
			FSolverGunStatics::Release(true);
			RETURN_SUCCESS()
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandleFlashlightCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_FLASHLIGHT_SET_ENABLED:
		{
			FFlashlightStatics::SetEnabled(PseData.Get<0, int8>() != 0);
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_FLASHLIGHT_GET_ENABLED:
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, int8>(FFlashlightStatics::GetEnabled() ? 1 : 0));
			break;
		}
		
	case PSE_COMMAND_FLASHLIGHT_SET_STATE:
		{
			FFlashlightStatics::SetState(PseData.Get<0, int8>() != 0);
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_FLASHLIGHT_GET_STATE:
		{
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS).Set<0, int8>(FFlashlightStatics::GetState() ? 1 : 0));
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandleStaticMeshCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_STATIC_MESH_CREATE:
		{
			GET_MESH(40)
			GET_MATERIAL(42)
			
			FNagatoStatics::CreateStaticMesh(PseTransformToFTransform(PseData.Get<0, PseTransform>()), PortalSolverMesh, PortalSolverMaterial);
			
			RETURN_SUCCESS()
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandleDynamicMeshCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_DYNAMIC_MESH_CREATE:
		{
			GET_MESH(40)
			GET_MATERIAL(42)
			
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			
			FNagatoGUID GUID = FNagatoStatics::GetUniqueGUID();
			AStaticMeshActor* StaticMeshActor = GPortalSolver->GetWorld()->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), PseTransformToFTransform(PseData.Get<0, PseTransform>()), SpawnParams);
			FNagatoStatics::DynamicObjects.Emplace(GUID, StaticMeshActor);
			
			StaticMeshActor->GetStaticMeshComponent()->SetMobility(EComponentMobility::Stationary);
			StaticMeshActor->GetStaticMeshComponent()->SetStaticMesh(FPortalSolverUtilities::GetPortalSolverMesh(PortalSolverMesh));
			StaticMeshActor->GetStaticMeshComponent()->SetMaterial(0, FPortalSolverUtilities::GetPortalSolverMaterial(PortalSolverMaterial));
			FPortalSolverUtilities::SetActorVisibility(StaticMeshActor, PseData.Get<44, int8>() != 0);
			
			RETURN_SUCCESS_DATA(PseGUID, GUID)
			break;
		}
		
	case PSE_COMMAND_DYNAMIC_MESH_SET_MATERIAL:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			GET_MATERIAL(8)
			
			DynamicMesh->GetStaticMeshComponent()->SetMaterial(0, FPortalSolverUtilities::GetPortalSolverMaterial(PortalSolverMaterial));
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_DYNAMIC_MESH_SET_MESH:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			GET_MESH(8)
			
			DynamicMesh->GetStaticMeshComponent()->SetStaticMesh(FPortalSolverUtilities::GetPortalSolverMesh(PortalSolverMesh));
			
			RETURN_SUCCESS()
			break;
		}
		
	case PSE_COMMAND_DYNAMIC_MESH_SET_VISIBILITY:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			
			FPortalSolverUtilities::SetActorVisibility(DynamicMesh, PseData.Get<8, int8>() != 0);
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_DYNAMIC_MESH_GET_VISIBILITY:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			
			RETURN_SUCCESS_DATA(int8, FPortalSolverUtilities::GetActorVisibility(DynamicMesh) ? 1 : 0)
			break;
		}
		
	case PSE_COMMAND_DYNAMIC_MESH_SET_TRANSFORM:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			
			DynamicMesh->SetActorTransform(PseTransformToFTransform(PseData.Get<8, PseTransform>()));
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_DYNAMIC_MESH_GET_TRANSFORM:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			
			RETURN_SUCCESS_DATA(PseTransform, FTransformToPseTransform(DynamicMesh->GetActorTransform()))
			break;
		}
		
	case PSE_COMMAND_DYNAMIC_MESH_DESTROY:
		{
			GET_GUID(0)
			CAST_DYNAMIC_MESH()
			
			DynamicMesh->Destroy();
			FNagatoStatics::DynamicObjects.Remove(GUID);
			
			RETURN_SUCCESS()
			break;
		}
	}
	
	return true;
}

bool FPseStatics::HandleElementCommand(const FPseData& PseData, uint32& SlotIndex)
{
	switch(PseData.Command)
	{
	default: return false;
		
	case PSE_COMMAND_ELEMENT_CREATE:
		{
			GET_CLASS(40)
			
			FNagatoGUID GUID = FNagatoStatics::GetUniqueGUID();
			ABaseElement* BaseElement = FNagatoStatics::CreateElement(GUID, PortalSolverClass, PseTransformToFTransform(PseData.Get<0, PseTransform>()));
			BaseElement->PseCallback = PseData.Get<42, uint64>();
			BaseElement->SetState(PseData.Get<50, uint64>());
			FPortalSolverUtilities::SetActorVisibility(BaseElement, PseData.Get<51, int8>() != 0);
			
			RETURN_SUCCESS_DATA(PseGUID, GUID)
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_CALLBACK:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			BaseElement->PseCallback = PseData.Get<8, uint64>();
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_CALLBACK:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			RETURN_SUCCESS_DATA(uint64, BaseElement->PseCallback)
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_STATE:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			BaseElement->SetState(PseData.Get<8, int8>());
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_STATE:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			RETURN_SUCCESS_DATA(int8, BaseElement->GetState())
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_VISIBILITY:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			FPortalSolverUtilities::SetActorVisibility(BaseElement, PseData.Get<8, int8>() != 0);
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_VISIBILITY:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			RETURN_SUCCESS_DATA(int8, FPortalSolverUtilities::GetActorVisibility(BaseElement) ? 1 : 0)
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_TRANSFORM:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			BaseElement->SetActorTransform(PseTransformToFTransform(PseData.Get<8, PseTransform>()));
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_TRANSFORM:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			RETURN_SUCCESS_DATA(PseTransform, FTransformToPseTransform(BaseElement->GetActorTransform()))
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_CLASS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			GET_CLASS(8)
			
			const FTransform Transform = BaseElement->GetActorTransform();
			const bool bVisibility = FPortalSolverUtilities::GetActorVisibility(BaseElement);
			BaseElement->Destroy();
			
			BaseElement = FNagatoStatics::CreateElement(GUID, PortalSolverClass, Transform);
			FPortalSolverUtilities::SetActorVisibility(BaseElement, bVisibility);
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_CLASS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			RETURN_SUCCESS_DATA(PseClass, static_cast<PseClass>(BaseElement->PseClass))
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_REGISTER:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			int8 Index = PseData.Get<16, int8>();
			if(Index < 0 || Index >= 8) RETURN_ERROR(PSE_RESULT_ERROR_ARRAY_INDEX_OUT_OF_RANGE)
			
			BaseElement->Registers[Index] = PseData.Get<8, int32>();
			BaseElement->UpdateRegister(1 << Index);
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_REGISTER:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			int8 Index = PseData.Get<8, int8>();
			if(Index < 0 || Index >= 8) RETURN_ERROR(PSE_RESULT_ERROR_ARRAY_INDEX_OUT_OF_RANGE)
			
			RETURN_SUCCESS_DATA(int32, BaseElement->Registers[Index])
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_ALL_REGISTERS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			BaseElement->Registers[0] = PseData.Get< 8, int32>();
			BaseElement->Registers[1] = PseData.Get<12, int32>();
			BaseElement->Registers[2] = PseData.Get<16, int32>();
			BaseElement->Registers[3] = PseData.Get<20, int32>();
			BaseElement->Registers[4] = PseData.Get<24, int32>();
			BaseElement->Registers[5] = PseData.Get<28, int32>();
			BaseElement->Registers[6] = PseData.Get<32, int32>();
			BaseElement->Registers[7] = PseData.Get<36, int32>();
			BaseElement->UpdateRegister(0b11111111);
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_ALL_REGISTERS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS)
				.Set< 0, int32>(BaseElement->Registers[0])
				.Set< 4, int32>(BaseElement->Registers[1])
				.Set< 8, int32>(BaseElement->Registers[2])
				.Set<12, int32>(BaseElement->Registers[3])
				.Set<16, int32>(BaseElement->Registers[4])
				.Set<20, int32>(BaseElement->Registers[5])
				.Set<24, int32>(BaseElement->Registers[6])
				.Set<28, int32>(BaseElement->Registers[7])
			);
			break;
		}
		
	case PSE_COMMAND_ELEMENT_SET_STATE_AND_CALLBACK_AND_ALL_REGISTERS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			BaseElement->Registers[0] = PseData.Get< 8, int32>();
			BaseElement->Registers[1] = PseData.Get<12, int32>();
			BaseElement->Registers[2] = PseData.Get<16, int32>();
			BaseElement->Registers[3] = PseData.Get<20, int32>();
			BaseElement->Registers[4] = PseData.Get<24, int32>();
			BaseElement->Registers[5] = PseData.Get<28, int32>();
			BaseElement->Registers[6] = PseData.Get<32, int32>();
			BaseElement->Registers[7] = PseData.Get<36, int32>();
			BaseElement->UpdateRegister(0b11111111);
			BaseElement->SetState(PseData.Get<40, int8>());
			BaseElement->PseCallback = PseData.Get<40, uint64>();
			
			RETURN_SUCCESS()
			break;
		}
	case PSE_COMMAND_ELEMENT_GET_STATE_AND_CALLBACK_AND_ALL_REGISTERS:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			GPseCommandBuffer->Write(SlotIndex, FPseData::Create(PSE_RESULT_SUCCESS)
				.Set< 0, int32>(BaseElement->Registers[0])
				.Set< 4, int32>(BaseElement->Registers[1])
				.Set< 8, int32>(BaseElement->Registers[2])
				.Set<12, int32>(BaseElement->Registers[3])
				.Set<16, int32>(BaseElement->Registers[4])
				.Set<20, int32>(BaseElement->Registers[5])
				.Set<24, int32>(BaseElement->Registers[6])
				.Set<28, int32>(BaseElement->Registers[7])
				.Set<32, int32>(BaseElement->PseCallback)
				.Set<40, int32>(BaseElement->GetState())
			);
			break;
		}
		
	case PSE_COMMAND_ELEMENT_DESTROY:
		{
			GET_GUID(0)
			CAST_ELEMENT()
			
			if(ICubeElementInterface* CubeElementInterface = Cast<ICubeElementInterface>(BaseElement)) CubeElementInterface->Destroy();
			else BaseElement->Destroy();
			FNagatoStatics::DynamicObjects.Remove(GUID);
			
			RETURN_SUCCESS()
			break;
		}
	};
	
	return true;
}
