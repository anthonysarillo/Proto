// Sarillo Creative Co.

#include "Subsystems/ProtoWorldRegistrySubsystem.h"

#include "Characters/ProtoCharacter.h"
#include "World/Items/ProtoWorldItem.h"
#include "World/Locations/ProtoLocationTrigger.h"
#include "World/Quests/ProtoQuestEventTrigger.h"

void UProtoWorldRegistrySubsystem::RegisterCharacter(AProtoCharacter* Character)
{
	RegisterActor(Characters, Character);
}

void UProtoWorldRegistrySubsystem::UnregisterCharacter(AProtoCharacter* Character)
{
	UnregisterActor(Characters, Character);
}

TArray<AProtoCharacter*> UProtoWorldRegistrySubsystem::GetRegisteredCharacters()
{
	return GetRegisteredActors(Characters);
}

void UProtoWorldRegistrySubsystem::RegisterWorldItem(AProtoWorldItem* WorldItem)
{
	RegisterActor(WorldItems, WorldItem);
}

void UProtoWorldRegistrySubsystem::UnregisterWorldItem(AProtoWorldItem* WorldItem)
{
	UnregisterActor(WorldItems, WorldItem);
}

TArray<AProtoWorldItem*> UProtoWorldRegistrySubsystem::GetRegisteredWorldItems()
{
	return GetRegisteredActors(WorldItems);
}

void UProtoWorldRegistrySubsystem::RegisterQuestEventTrigger(AProtoQuestEventTrigger* QuestEventTrigger)
{
	RegisterActor(QuestEventTriggers, QuestEventTrigger);
}

void UProtoWorldRegistrySubsystem::UnregisterQuestEventTrigger(AProtoQuestEventTrigger* QuestEventTrigger)
{
	UnregisterActor(QuestEventTriggers, QuestEventTrigger);
}

TArray<AProtoQuestEventTrigger*> UProtoWorldRegistrySubsystem::GetRegisteredQuestEventTriggers()
{
	return GetRegisteredActors(QuestEventTriggers);
}

void UProtoWorldRegistrySubsystem::RegisterLocationTrigger(AProtoLocationTrigger* LocationTrigger)
{
	RegisterActor(LocationTriggers, LocationTrigger);
}

void UProtoWorldRegistrySubsystem::UnregisterLocationTrigger(AProtoLocationTrigger* LocationTrigger)
{
	UnregisterActor(LocationTriggers, LocationTrigger);
}

TArray<AProtoLocationTrigger*> UProtoWorldRegistrySubsystem::GetRegisteredLocationTriggers()
{
	return GetRegisteredActors(LocationTriggers);
}
