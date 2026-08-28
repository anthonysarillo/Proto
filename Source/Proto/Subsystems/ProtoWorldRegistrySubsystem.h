// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ProtoWorldRegistrySubsystem.generated.h"

class AProtoCharacter;
class AProtoLocationTrigger;
class AProtoQuestEventTrigger;
class AProtoWorldItem;

UCLASS()
class PROTO_API UProtoWorldRegistrySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void RegisterCharacter(AProtoCharacter* Character);
	void UnregisterCharacter(AProtoCharacter* Character);
	TArray<AProtoCharacter*> GetRegisteredCharacters();

	void RegisterWorldItem(AProtoWorldItem* WorldItem);
	void UnregisterWorldItem(AProtoWorldItem* WorldItem);
	TArray<AProtoWorldItem*> GetRegisteredWorldItems();

	void RegisterQuestEventTrigger(AProtoQuestEventTrigger* QuestEventTrigger);
	void UnregisterQuestEventTrigger(AProtoQuestEventTrigger* QuestEventTrigger);
	TArray<AProtoQuestEventTrigger*> GetRegisteredQuestEventTriggers();

	void RegisterLocationTrigger(AProtoLocationTrigger* LocationTrigger);
	void UnregisterLocationTrigger(AProtoLocationTrigger* LocationTrigger);
	TArray<AProtoLocationTrigger*> GetRegisteredLocationTriggers();

private:
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<AProtoCharacter>> Characters;

	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<AProtoWorldItem>> WorldItems;

	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<AProtoQuestEventTrigger>> QuestEventTriggers;

	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<AProtoLocationTrigger>> LocationTriggers;

	template<typename TActor>
	static void RegisterActor(TArray<TWeakObjectPtr<TActor>>& Actors, TActor* Actor)
	{
		if (!IsValid(Actor))
		{
			return;
		}

		for (const TWeakObjectPtr<TActor>& ExistingActor : Actors)
		{
			if (ExistingActor.Get() == Actor)
			{
				return;
			}
		}

		Actors.Add(Actor);
	}

	template<typename TActor>
	static void UnregisterActor(TArray<TWeakObjectPtr<TActor>>& Actors, TActor* Actor)
	{
		Actors.RemoveAll([Actor](const TWeakObjectPtr<TActor>& ExistingActor)
		{
			return !ExistingActor.IsValid() || ExistingActor.Get() == Actor;
		});
	}

	template<typename TActor>
	static TArray<TActor*> GetRegisteredActors(TArray<TWeakObjectPtr<TActor>>& Actors)
	{
		TArray<TActor*> Result;
		Actors.RemoveAll([](const TWeakObjectPtr<TActor>& ExistingActor)
		{
			return !ExistingActor.IsValid();
		});

		for (const TWeakObjectPtr<TActor>& Actor : Actors)
		{
			if (TActor* ResolvedActor = Actor.Get())
			{
				Result.Add(ResolvedActor);
			}
		}

		return Result;
	}
};
