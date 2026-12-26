// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "PortalSolverTypes.generated.h"

/*
USTRUCT()
struct FOffset2D
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	int16 X = 0;
	UPROPERTY(EditAnywhere)
	int16 Y = 0;

	FOffset2D() = default;
	FOffset2D(int16 InX, int16 InY) : X(InX), Y(InY) {}
	
	static uint32 Pack(const FOffset2D& Offset2D)
	{
		return
			(static_cast<uint32>(static_cast<uint16>(Offset2D.X)) << 16) |
			(static_cast<uint16>(Offset2D.Y));
	}
	
	static FOffset2D Unpack(const int32 Int)
	{
		return FOffset2D(
			static_cast<int16>((Int >> 16) & 0xFFFF),
			static_cast<int16>(Int & 0xFFFF)
		);
	}

	FString ToString() const
	{
		return FString::Printf(TEXT("X=%d, Y=%d"), X, Y);
	}
	
	operator FString() const
	{
		return ToString();
	}
	
	bool operator==(const FOffset2D& Other) const
	{
		return X == Other.X && Y == Other.Y;
	}
};

FORCEINLINE uint32 GetTypeHash(const FOffset2D& Offset)
{
	return FCrc::MemCrc32(&Offset, sizeof(FOffset2D));
}
*/
