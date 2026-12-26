// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "Shared/enums.h"
#include "Shared/structures.h"

struct alignas(64) FPseData
{
	union
	{
		PseCommand Command;
		PseEvent Event;
		PseResult Result;
		uint32_t Enum;
	};
	
	uint8 Data[60];
	
	template<int32_t Offset, typename T>
	T Get() const { return *reinterpret_cast<const T*>(&Data[Offset]); }
	
	template<int32_t Offset, typename T>
	FPseData& Set(const T& InData) { FMemory::Memcpy(&Data[Offset], &InData, sizeof(T)); return *this; }
	
	static FPseData Create(uint32_t InPseEnum) { FPseData PseData; PseData.Enum = InPseEnum; return PseData; }
};

struct alignas(64) FPseCommandBuffer
{
	bool TryGet(FPseData& OutPseData, uint32& OutSlotIndex)
	{
		uint32 Game = GameIndex.load(std::memory_order_relaxed);
		uint32 Pse = PseIndex.load(std::memory_order_acquire);
		
		if(Game == Pse) return false;
		
		OutSlotIndex = Game;
		std::memcpy(&OutPseData, &Buffer[Game & (PSE_COMMAND_BUFFER_SIZE - 1)], 64);
		return true;
	}
	
	void Write(uint32 InSlotIndex, const FPseData& InPseData)
	{
		std::memcpy(&Buffer[InSlotIndex & (PSE_COMMAND_BUFFER_SIZE - 1)], &InPseData, 64);
		GameIndex.store(InSlotIndex + 1, std::memory_order_release);
	}

private:
	alignas(64) FPseData Buffer[PSE_COMMAND_BUFFER_SIZE] = {};
	alignas(64) std::atomic<uint32> PseIndex = 0;
	alignas(64) std::atomic<uint32> GameIndex = 0;
};

struct alignas(64) FPseEventBuffer
{
	void Write(const FPseData& InPseData)
	{
		uint32 Game = GameIndex.load(std::memory_order_relaxed);
		std::memcpy(&Buffer[Game & (PSE_EVENT_BUFFER_SIZE - 1)], &InPseData, 64);
		GameIndex.store(Game + 1, std::memory_order_release);
	}

private:
	alignas(64) FPseData Buffer[PSE_EVENT_BUFFER_SIZE] = {};
	alignas(64) std::atomic<uint32> GameIndex{0};
};

struct alignas(64) FPseBuffers
{
	alignas(64) FPseCommandBuffer PseCommandBuffer;
	alignas(64) FPseEventBuffer PseEventBuffer;
};
