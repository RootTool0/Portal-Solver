// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/CullingStatics.h"

#include "EngineUtils.h"
#include "PortalSolverUtilities.h"
#include "GameCore/AbsoluteSolverActor.h"
#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"

FName IndexToTag(uint8 Index) { return FName(*("Room." + FString::FromInt(Index))); }

bool HandleTags1(const TArray<FName>& Tags, const FName& InRoom, const FName& InRoom1)
{
	for(const FName& Tag : Tags)
		if(Tag == InRoom || Tag == InRoom1)
			return true;
	
	return false;
}

bool HandleTags2(const TArray<FName>& Tags, const FName& InRoom, const FName& InRoom1, const FName& InRoom2)
{
	for(const FName& Tag : Tags)
		if(Tag == InRoom || Tag == InRoom1 || Tag == InRoom2)
			return true;
	
	return false;
}

void FCullingStatics::Room1Immediately(UWorld* World, uint8 Index1)
{
	const FName Tag	 = "Room";
	const FName Tag1 = IndexToTag(Index1);
	
	for(TActorIterator<AActor> It(World); It; ++It)
		if(It && !It->IsA<ASingleplayerCharacter>() && !It->IsA<AAbsoluteSolverActor>())
			FPortalSolverUtilities::SetActorVisibility(*It, HandleTags1(It->Tags, Tag, Tag1));
}

void FCullingStatics::Room2Immediately(UWorld* World, uint8 Index1, uint8 Index2)
{
	const FName Tag  = "Room";
	const FName Tag1 = IndexToTag(Index1);
	const FName Tag2 = IndexToTag(Index2);
	
	for(TActorIterator<AActor> It(World); It; ++It)
		if(It && !It->IsA<ASingleplayerCharacter>() && !It->IsA<AAbsoluteSolverActor>())
			FPortalSolverUtilities::SetActorVisibility(*It, HandleTags2(It->Tags, Tag, Tag1, Tag2));
}

#if WITH_EDITOR
void FCullingStatics::All(UWorld* World, bool bShow)
{
	for(TActorIterator<AActor> It(World); It; ++It)
		if(It && !It->IsA<ASingleplayerCharacter>() && !It->IsA<AAbsoluteSolverActor>())
			FPortalSolverUtilities::SetActorVisibility(*It, bShow);
}

void FCullingStatics::ShowUntagged(UWorld* World)
{
	for(TActorIterator<AActor> It(World); It; ++It)
		if(It && !It->IsA<ASingleplayerCharacter>() && !It->IsA<AAbsoluteSolverActor>())
			FPortalSolverUtilities::SetActorVisibility(*It, It->Tags.IsEmpty());
}
#endif
