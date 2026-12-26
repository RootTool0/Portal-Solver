// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "Editor/Pse/Shared/structures.h"
#include "Statics/LaserElementStatics.h"

enum class ELaserColor : PseRegister;

namespace RegisterUtilities
{
	// FColor
	FORCEINLINE FColor GetFColor(const PseRegister InRegister, const uint8 InOffset)
	{
		return FColor
		(
			static_cast<uint8>((InRegister >> InOffset >> 16) & 0xFF),
			static_cast<uint8>((InRegister >> InOffset >>  8) & 0xFF),
			static_cast<uint8>((InRegister >> InOffset >>  0) & 0xFF),
			255
		);
	}
	
	FORCEINLINE void SetFColor(PseRegister& OutRegister, const uint8 InOffset, const FColor InValue)
	{
		OutRegister = (OutRegister & ~(0x00FFFFFF << InOffset))
			| (static_cast<PseRegister>(InValue.R) << InOffset << 16)
			| (static_cast<PseRegister>(InValue.G) << InOffset <<  8)
			| (static_cast<PseRegister>(InValue.B) << InOffset <<  0);
	}
	
	FORCEINLINE void FColor(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, FColor& OutValue)
	{
		if(bToRegister) SetFColor(OutRegister, InOffset, OutValue);
		else OutValue = GetFColor(OutRegister, InOffset);
	}
	
	// FLinearColor
	FORCEINLINE FLinearColor GetFLinearColor(const PseRegister InRegister, const uint8 InOffset)
	{
		return GetFColor(InRegister, InOffset);
	}
	
	FORCEINLINE void SetFLinearColor(PseRegister& OutRegister, const uint8 InOffset, const FLinearColor InValue)
	{
		SetFColor(OutRegister, InOffset, InValue.ToFColor(true));
	}
	
	FORCEINLINE void FLinearColor(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, FLinearColor& OutValue)
	{
		if(bToRegister) SetFLinearColor(OutRegister, InOffset, OutValue);
		else OutValue = GetFLinearColor(OutRegister, InOffset);
	}
	
	// LaserColor
	FORCEINLINE ELaserColor GetLaserColor(const PseRegister InRegister, const uint8 InOffset)
	{
		return static_cast<ELaserColor>((InRegister >> InOffset) & 0x00FFFFFF);
	}
	
	FORCEINLINE void SetLaserColor(PseRegister& OutRegister, const uint8 InOffset, const ELaserColor InValue)
	{
		OutRegister = (OutRegister & ~(0x00FFFFFF << InOffset)) | (static_cast<PseRegister>(InValue) & 0x00FFFFFF << InOffset);
	}
	
	FORCEINLINE void LaserColor(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, ELaserColor& OutValue)
	{
		if(bToRegister) SetLaserColor(OutRegister, InOffset, OutValue);
		else OutValue = GetLaserColor(OutRegister, InOffset);
	}
	
	FORCEINLINE void LaserColor(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, ELaserColorEditor& OutValue)
	{
		if(bToRegister) SetLaserColor(OutRegister, InOffset, FLaserElementStatics::ToLaserColor(OutValue));
		else OutValue = FLaserElementStatics::ToLaserColorEditor(GetLaserColor(OutRegister, InOffset));
	}
	
	// Bit
	FORCEINLINE void SetBit(PseRegister& OutRegister, const uint8 InOffset, const bool bInValue)
	{
		OutRegister = (OutRegister & ~(1 << InOffset)) | (static_cast<PseRegister>(bInValue) << InOffset);
	}
	
	FORCEINLINE bool GetBit(const PseRegister InRegister, const uint8 InOffset)
	{
		return (InRegister & (1 << InOffset)) != 0;
	}
	
	FORCEINLINE void Bit(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, bool& OutValue)
	{
		if(bToRegister) SetBit(OutRegister, InOffset, OutValue);
		else OutValue = GetBit(OutRegister, InOffset);
	}
	
	// Int
	template<typename T>
	FORCEINLINE T GetInt(const PseRegister InRegister, const uint8 InOffset)
	{
        constexpr uint8_t BitSize = sizeof(T) * 8;
		static_assert(sizeof(T) * 8 <= 32, "T is big!");
        constexpr uint32_t Mask = (BitSize == 32) ? 0xFFFFFFFF : ((1U << BitSize) - 1);
		return static_cast<T>((InRegister >> InOffset) & Mask);
	}
	
	template<typename T>
	FORCEINLINE void SetInt(PseRegister& OutRegister, const uint8 InOffset, const T InValue)
	{
        constexpr uint8_t BitSize = sizeof(T) * 8;
		static_assert(sizeof(T) * 8 <= 32, "T is big!");
        constexpr uint32_t Mask = (BitSize == 32) ? 0xFFFFFFFF : ((1U << BitSize) - 1);
		OutRegister = (OutRegister & ~(Mask << InOffset)) | ((static_cast<PseRegister>(InValue) & Mask) << InOffset);
	}
	
	template<typename T, typename Q>
	FORCEINLINE void Int(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, Q& OutValue)
	{
		if(bToRegister) SetInt<T>(OutRegister, InOffset, static_cast<T>(OutValue));
		else OutValue = static_cast<Q>(GetInt<T>(OutRegister, InOffset));
	}
	
	// BitAs
	template<typename T, uint8 BitCount>
	FORCEINLINE T GetBitsAs(const PseRegister InRegister, const uint8 InOffset)
	{
		static_assert(BitCount > 0 && BitCount <= 32, "BitCount must be between 1 and 32!");
        constexpr uint32_t Mask = (BitCount == 32) ? 0xFFFFFFFF : ((1U << BitCount) - 1);
		return static_cast<T>((static_cast<PseRegister>(InRegister) >> InOffset) & Mask);
	}
	
	template<typename T, uint8 BitCount>
	FORCEINLINE void SetBitsAs(PseRegister& OutRegister, const uint8 InOffset, const T InValue)
	{
		static_assert(BitCount > 0 && BitCount <= 32, "BitCount must be between 1 and 32!");
        constexpr uint32_t Mask = (BitCount == 32) ? 0xFFFFFFFF : ((1U << BitCount) - 1);
		OutRegister = static_cast<PseRegister>((static_cast<PseRegister>(OutRegister) & ~(Mask << InOffset)) | ((static_cast<PseRegister>(InValue) & Mask) << InOffset));
	}
	
	template<typename T, uint8 BitCount, typename Q>
	FORCEINLINE void BitsAs(const bool& bToRegister, PseRegister& OutRegister, const uint8 InOffset, Q& OutValue)
	{
		if(bToRegister) SetBitsAs<T, BitCount>(OutRegister, InOffset, static_cast<T>(OutValue));
		else OutValue = static_cast<Q>(GetBitsAs<T, BitCount>(OutRegister, InOffset));
	}
}
