// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/CullingRoom.h"

#include "EngineUtils.h"

ACullingRoom::ACullingRoom()
{
    PrimaryActorTick.bCanEverTick = false;
}

#define CULLING_ROOM_ACTOR_CHECK if(!Actor || Actor == this || Actor->IsA<APostProcessVolume>() || Actor->IsA<ACullingRoom>()) continue 
//  || Actor->IsA<AExponentialHeightFog>()

#if WITH_EDITOR
void ACullingRoom::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    SetActorLabel(*FString::Printf(L"CullingRoom.%d", CullingRoomNumber));
}

void ACullingRoom::BakeZoneTag()
{
    if (UWorld* World = GetWorld())
    {
        ActorsInZone.Empty();

        for (TActorIterator<AActor> It(World); It; ++It)
        {
            AActor* Actor = *It;
            Actor->SetIsTemporarilyHiddenInEditor(false);
            
            CULLING_ROOM_ACTOR_CHECK;
            
            if(Actor->ActorHasTag(*FString::Printf(L"Room.%d", CullingRoomNumber)))
                ActorsInZone.Add(Actor);
        }
    }
}

void ACullingRoom::TestZoneTag()
{
    if (UWorld* World = GetWorld())
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            AActor* Actor = *It;
            CULLING_ROOM_ACTOR_CHECK;
            
            Actor->SetIsTemporarilyHiddenInEditor(!ActorsInZone.Contains(Actor));
        }
}

/*
void ACullingRoom::RenameTags()
{
    for(AActor* ActorInZone : ActorsInZone)
        if(ActorInZone && ActorInZone->Tags.Num() == 1) ActorInZone->Tags[0] = *FString::Printf(L"Room.%d", CullingRoomNumber);
}
*/

/*
void APS_RoomCulling::SetTagsInZone()
{
    for(AActor* Actor : ActorsInZone)
    {
        if(IsValid(Actor))
        {
            FString Tag = "Room." + FString::FromInt(CullingRoomNumber);
            if(!Actor->ActorHasTag(*Tag)) Actor->Tags.Add(*Tag);
        }
    }
}
*/

/*
void APS_RoomCulling::HideTagged()
{
    if (UWorld* World = GetWorld())
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            AActor* Actor = *It;
            if(!Actor || Actor == this || Actor->IsA<APostProcessVolume>() || Actor->IsA<APS_RoomCulling>()) continue;

            bool HasTag = false;
            for(const FName& Tag : Actor->Tags) if(Tag.ToString().Len() > 4 && Tag.ToString().Contains(L"Room.")) HasTag = true;
            Actor->SetIsTemporarilyHiddenInEditor(HasTag);
        }
}

void APS_RoomCulling::ShowMore1Tags()
{
    if (UWorld* World = GetWorld())
        for (TActorIterator<AActor> It(World); It; ++It)
        {
            AActor* Actor = *It;
            if(!Actor || Actor == this || Actor->IsA<APostProcessVolume>() || Actor->IsA<APS_RoomCulling>()) continue;

            Actor->SetIsTemporarilyHiddenInEditor(Actor->Tags.Num() <= 1);
        }
}
*/

#endif
