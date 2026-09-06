// Sarillo Creative Co.


#include "Subsystems/ProtoSaveSubsystem.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
#include "Characters/Player/Components/ProtoCraftingComponent.h"
#include "Characters/Player/Components/ProtoActiveEffectComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/ProtoNonPlayer.h"
#include "Contact/ProtoContactableComponent.h"
#include "Data/Devices/ProtoDeviceData.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/World/ProtoCreatureData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoNonPlayerData.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Save/ProtoSaveCatalog.h"
#include "Subsystems/ProtoTimeSubsystem.h"
#include "World/Containers/ProtoContainer.h"
#include "World/Crafting/ProtoCraftingStation.h"
#include "World/Devices/ProtoDeviceActor.h"
#include "World/Doors/ProtoDoor.h"
#include "World/Items/ProtoWorldItem.h"
#include "World/Readables/ProtoReadableActor.h"
#include "World/Travel/ProtoTravelDoor.h"

namespace
{
	constexpr const TCHAR* SaveCatalogSlotName = TEXT("Proto_SaveCatalog");
}

void UProtoSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadCatalog();
}

bool UProtoSaveSubsystem::SaveManual(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName)
{
	return SaveToSlot(PlayerController, CharacterId, CharacterName, EProtoSaveSlotType::Manual, GetNextManualSaveIndex(CharacterId));
}

bool UProtoSaveSubsystem::QuickSave(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName)
{
	return SaveToSlot(PlayerController, CharacterId, CharacterName, EProtoSaveSlotType::Quick, 0);
}

bool UProtoSaveSubsystem::AutoSave(APlayerController* PlayerController, const FString& CharacterId, const FString& CharacterName)
{
	return SaveToSlot(PlayerController, CharacterId, CharacterName, EProtoSaveSlotType::Auto, GetNextAutoSaveIndex(CharacterId));
}

bool UProtoSaveSubsystem::OverwriteSave(APlayerController* PlayerController, const FProtoSaveMetadata& SaveMetadata)
{
	if (SaveMetadata.SlotName.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("OverwriteSave failed: metadata has no slot name."));
		return false;
	}

	UProtoSaveGame* SaveGame = BuildSaveGame(
		PlayerController,
		SaveMetadata.CharacterId,
		SaveMetadata.CharacterName,
		SaveMetadata.SlotType,
		SaveMetadata.SaveIndex,
		SaveMetadata.SlotName);

	if (!IsValid(SaveGame))
	{
		return false;
	}

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveGame, SaveMetadata.SlotName, UserIndex);
	if (bSaved)
	{
		RememberSave(SaveGame->Metadata);
		UE_LOG(LogTemp, Log, TEXT("Overwrote save slot %s."), *SaveMetadata.SlotName);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("OverwriteSave failed for slot %s."), *SaveMetadata.SlotName);
	}

	return bSaved;
}

bool UProtoSaveSubsystem::LoadSave(APlayerController* PlayerController, const FString& SlotName)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadSave failed: slot does not exist: %s."), *SlotName);
		return false;
	}

	const UProtoSaveGame* SaveGame = Cast<UProtoSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!IsValid(SaveGame))
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadSave failed: slot is not a Proto save: %s."), *SlotName);
		return false;
	}

	return ApplySaveGame(PlayerController, SaveGame);
}

bool UProtoSaveSubsystem::PrepareTravelSnapshot(APlayerController* PlayerController, const FString& CharacterId,
	const FString& CharacterName)
{
	PendingTravelSnapshot = BuildSaveGame(
		PlayerController,
		CharacterId,
		CharacterName,
		EProtoSaveSlotType::Auto,
		0,
		TEXT("TravelSnapshot"));

	if (!IsValid(PendingTravelSnapshot))
	{
		UE_LOG(LogTemp, Warning, TEXT("PrepareTravelSnapshot failed."));
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("Prepared travel snapshot for %s."), *PendingTravelSnapshot->Metadata.CharacterName);
	return true;
}

bool UProtoSaveSubsystem::ApplyPendingTravelSnapshot(APlayerController* PlayerController)
{
	if (!IsValid(PendingTravelSnapshot))
	{
		return false;
	}

	const UProtoSaveGame* TravelSnapshot = PendingTravelSnapshot;
	PendingTravelSnapshot = nullptr;

	const bool bApplied = ApplySaveGame(PlayerController, TravelSnapshot, false);
	UE_LOG(LogTemp, Log, TEXT("Applied pending travel snapshot. Success=%s."), bApplied ? TEXT("true") : TEXT("false"));
	return bApplied;
}

void UProtoSaveSubsystem::SetPendingLoadSlot(const FString& SlotName)
{
	PendingLoadSlotName = SlotName;
}

bool UProtoSaveSubsystem::ConsumePendingLoadSlot(FString& OutSlotName)
{
	if (PendingLoadSlotName.IsEmpty())
	{
		OutSlotName.Reset();
		return false;
	}

	OutSlotName = PendingLoadSlotName;
	PendingLoadSlotName.Reset();
	return true;
}

bool UProtoSaveSubsystem::DoesSaveExist(const FString& SlotName) const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}

bool UProtoSaveSubsystem::DeleteSave(const FString& SlotName)
{
	if (SlotName.IsEmpty())
	{
		return false;
	}

	const bool bDeleted = !UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex)
		|| UGameplayStatics::DeleteGameInSlot(SlotName, UserIndex);

	if (bDeleted)
	{
		KnownSaves.RemoveAll([&SlotName](const FProtoSaveMetadata& Metadata)
		{
			return Metadata.SlotName == SlotName;
		});

		if (PendingLoadSlotName == SlotName)
		{
			PendingLoadSlotName.Reset();
		}

		SaveCatalog();
		UE_LOG(LogTemp, Log, TEXT("Deleted save slot %s."), *SlotName);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("DeleteSave failed for slot %s."), *SlotName);
	}

	return bDeleted;
}

bool UProtoSaveSubsystem::HasAnySave() const
{
	for (const FProtoSaveMetadata& Metadata : KnownSaves)
	{
		if (!Metadata.SlotName.IsEmpty() && UGameplayStatics::DoesSaveGameExist(Metadata.SlotName, UserIndex))
		{
			return true;
		}
	}

	return false;
}

bool UProtoSaveSubsystem::GetMostRecentSaveMetadata(FProtoSaveMetadata& OutMetadata) const
{
	bool bFoundSave = false;
	for (const FProtoSaveMetadata& Metadata : KnownSaves)
	{
		if (Metadata.SlotName.IsEmpty() || !UGameplayStatics::DoesSaveGameExist(Metadata.SlotName, UserIndex))
		{
			continue;
		}

		if (!bFoundSave || Metadata.RealSaveTime > OutMetadata.RealSaveTime)
		{
			OutMetadata = Metadata;
			bFoundSave = true;
		}
	}

	return bFoundSave;
}

FString UProtoSaveSubsystem::GetQuickSaveSlotName(const FString& CharacterId) const
{
	return BuildSlotName(CharacterId, TEXT("Quick"));
}

FString UProtoSaveSubsystem::GetAutoSaveSlotName(const FString& CharacterId, int32 AutoSaveIndex) const
{
	return BuildSlotName(CharacterId, FString::Printf(TEXT("Auto_%d"), FMath::Clamp(AutoSaveIndex, 0, AutoSaveSlotCount - 1)));
}

FString UProtoSaveSubsystem::GetManualSaveSlotName(const FString& CharacterId, int32 ManualSaveIndex) const
{
	return BuildSlotName(CharacterId, FString::Printf(TEXT("Manual_%03d"), FMath::Max(0, ManualSaveIndex)));
}

void UProtoSaveSubsystem::MarkWorldItemDestroyed(FName WorldStateId)
{
	if (!WorldStateId.IsNone())
	{
		DestroyedWorldItemIds.AddUnique(WorldStateId);
	}
}

TArray<FText> UProtoSaveSubsystem::ValidateCurrentWorldStateIds(const UObject* WorldContextObject) const
{
	TArray<FText> Warnings;
	UWorld* World = IsValid(WorldContextObject)
		? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull)
		: nullptr;
	if (!IsValid(World))
	{
		Warnings.Add(NSLOCTEXT("ProtoSaveValidation", "MissingWorld", "World state validation failed: World is invalid."));
		return Warnings;
	}

	TMap<FName, FString> SeenWorldStateIds;
	auto AddActorSetupWarning = [&Warnings](const AActor* Actor, const FText& WarningText)
	{
		if (!IsValid(Actor))
		{
			return;
		}

		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoSaveValidation", "ActorSetupWarningFormat", "{0}: {1}"),
			FText::FromString(Actor->GetName()),
			WarningText));
	};

	auto ValidateContactableComponent = [&AddActorSetupWarning](const AActor* Actor, const UProtoContactableComponent* ContactableComponent)
	{
		if (!IsValid(ContactableComponent))
		{
			AddActorSetupWarning(Actor, NSLOCTEXT("ProtoSaveValidation", "MissingContactableComponent", "Missing ContactableComponent."));
			return;
		}

		if (ContactableComponent->CanContact() && ContactableComponent->GetActionText().IsEmpty())
		{
			AddActorSetupWarning(Actor, NSLOCTEXT("ProtoSaveValidation", "MissingContactActionText", "Contactable action text is empty while contact is enabled."));
		}
	};

	auto ValidateActorId = [&Warnings, &SeenWorldStateIds](const AActor* Actor, FName ConfiguredWorldStateId, FName EffectiveWorldStateId, const FText& ActorType)
	{
		if (!IsValid(Actor))
		{
			return;
		}

		if (ConfiguredWorldStateId.IsNone())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoSaveValidation", "MissingWorldStateIdFormat", "{0} {1} has no explicit WorldStateId."),
				ActorType,
				FText::FromString(Actor->GetName())));
			return;
		}

		if (const FString* ExistingActorLabel = SeenWorldStateIds.Find(EffectiveWorldStateId))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoSaveValidation", "DuplicateWorldStateIdFormat", "Duplicate WorldStateId {0}: {1} and {2}."),
				FText::FromName(EffectiveWorldStateId),
				FText::FromString(*ExistingActorLabel),
				FText::FromString(Actor->GetName())));
			return;
		}

		SeenWorldStateIds.Add(EffectiveWorldStateId, Actor->GetName());
	};

	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(World, AProtoWorldItem::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoWorldItem* WorldItem = Cast<AProtoWorldItem>(Actor);
		if (IsValid(WorldItem) && !WorldItem->IsRuntimeSpawnedWorldItem())
		{
			if (!IsValid(WorldItem->GetItemData()))
			{
				AddActorSetupWarning(WorldItem, NSLOCTEXT("ProtoSaveValidation", "WorldItemMissingItemData", "World item has no ItemData."));
			}

			ValidateActorId(
				WorldItem,
				WorldItem->GetConfiguredWorldStateId(),
				WorldItem->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "WorldItemActorType", "World item"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoContainer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoContainer* Container = Cast<AProtoContainer>(Actor);
		if (IsValid(Container))
		{
			ValidateContactableComponent(Container, Container->GetContactableComponent());
			if (!IsValid(Container->GetInventoryComponent()))
			{
				AddActorSetupWarning(Container, NSLOCTEXT("ProtoSaveValidation", "ContainerMissingInventory", "Container has no InventoryComponent."));
			}

			ValidateActorId(
				Container,
				Container->GetConfiguredWorldStateId(),
				Container->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "ContainerActorType", "Container"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoTravelDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoTravelDoor* TravelDoor = Cast<AProtoTravelDoor>(Actor);
		if (IsValid(TravelDoor))
		{
			ValidateContactableComponent(TravelDoor, TravelDoor->GetContactableComponent());
			if (TravelDoor->GetDestinationMapName().IsNone())
			{
				AddActorSetupWarning(TravelDoor, NSLOCTEXT("ProtoSaveValidation", "TravelDoorMissingDestination", "Travel door has no DestinationMapName."));
			}

			ValidateActorId(
				TravelDoor,
				TravelDoor->GetConfiguredWorldStateId(),
				TravelDoor->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "TravelDoorActorType", "Travel door"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoDoor* Door = Cast<AProtoDoor>(Actor);
		if (IsValid(Door))
		{
			ValidateContactableComponent(Door, Door->GetContactableComponent());

			ValidateActorId(
				Door,
				Door->GetConfiguredWorldStateId(),
				Door->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "DoorActorType", "Door"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDeviceActor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoDeviceActor* DeviceActor = Cast<AProtoDeviceActor>(Actor);
		if (IsValid(DeviceActor))
		{
			ValidateContactableComponent(DeviceActor, DeviceActor->GetContactableComponent());
			if (!IsValid(DeviceActor->GetDeviceData()))
			{
				AddActorSetupWarning(DeviceActor, NSLOCTEXT("ProtoSaveValidation", "DeviceMissingData", "Device has no DeviceData."));
			}

			ValidateActorId(
				DeviceActor,
				DeviceActor->GetConfiguredWorldStateId(),
				DeviceActor->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "DeviceActorType", "Device"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoNonPlayer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoNonPlayer* NonPlayer = Cast<AProtoNonPlayer>(Actor);
		if (IsValid(NonPlayer))
		{
			ValidateContactableComponent(NonPlayer, NonPlayer->GetContactableComponent());
			if (!IsValid(NonPlayer->GetNonPlayerData()))
			{
				AddActorSetupWarning(NonPlayer, NSLOCTEXT("ProtoSaveValidation", "NonPlayerMissingData", "Nonplayer has no NonPlayerData."));
			}
			if (!IsValid(NonPlayer->GetCombatEnemyData()))
			{
				AddActorSetupWarning(NonPlayer, NSLOCTEXT("ProtoSaveValidation", "NonPlayerMissingEnemyData", "Nonplayer has no resolved EnemyData."));
			}
			if (!IsValid(NonPlayer->GetBehaviorData()))
			{
				AddActorSetupWarning(NonPlayer, NSLOCTEXT("ProtoSaveValidation", "NonPlayerMissingBehaviorData", "Nonplayer has no resolved BehaviorData."));
			}

			ValidateActorId(
				NonPlayer,
				NonPlayer->GetConfiguredWorldStateId(),
				NonPlayer->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "NonPlayerActorType", "Nonplayer"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoCreature::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoCreature* Creature = Cast<AProtoCreature>(Actor);
		if (IsValid(Creature))
		{
			ValidateContactableComponent(Creature, Creature->GetContactableComponent());
			if (!IsValid(Creature->GetCreatureData()))
			{
				AddActorSetupWarning(Creature, NSLOCTEXT("ProtoSaveValidation", "CreatureMissingData", "Creature has no CreatureData."));
			}
			if (!IsValid(Creature->GetCombatEnemyData()))
			{
				AddActorSetupWarning(Creature, NSLOCTEXT("ProtoSaveValidation", "CreatureMissingEnemyData", "Creature has no resolved EnemyData."));
			}
			if (!IsValid(Creature->GetBehaviorData()))
			{
				AddActorSetupWarning(Creature, NSLOCTEXT("ProtoSaveValidation", "CreatureMissingBehaviorData", "Creature has no resolved BehaviorData."));
			}

			ValidateActorId(
				Creature,
				Creature->GetConfiguredWorldStateId(),
				Creature->GetWorldStateId(),
				NSLOCTEXT("ProtoSaveValidation", "CreatureActorType", "Creature"));
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoCraftingStation::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoCraftingStation* CraftingStation = Cast<AProtoCraftingStation>(Actor);
		if (IsValid(CraftingStation))
		{
			ValidateContactableComponent(CraftingStation, CraftingStation->GetContactableComponent());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoReadableActor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoReadableActor* ReadableActor = Cast<AProtoReadableActor>(Actor);
		if (IsValid(ReadableActor))
		{
			ValidateContactableComponent(ReadableActor, ReadableActor->GetContactableComponent());
			if (!IsValid(ReadableActor->GetReadableData()))
			{
				AddActorSetupWarning(ReadableActor, NSLOCTEXT("ProtoSaveValidation", "ReadableMissingData", "Readable actor has no ReadableData."));
			}
			else if (!ReadableActor->GetReadableData()->IsReadable())
			{
				AddActorSetupWarning(ReadableActor, NSLOCTEXT("ProtoSaveValidation", "ReadableDataNotReadable", "Readable actor uses collectible data that is not a note, audio log, or disc."));
			}
		}
	}

	if (Warnings.Num() == 0)
	{
		UE_LOG(LogTemp, Log, TEXT("Proto world state ID validation passed."));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Proto world state ID validation found %d warning(s)."), Warnings.Num());
		for (const FText& Warning : Warnings)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s"), *Warning.ToString());
		}
	}

	return Warnings;
}

bool UProtoSaveSubsystem::SaveToSlot(APlayerController* PlayerController, const FString& CharacterId,
	const FString& CharacterName, EProtoSaveSlotType SlotType, int32 SaveIndex)
{
	const FString EffectiveCharacterId = CharacterId.IsEmpty() ? TEXT("DefaultCharacter") : CharacterId;

	FString SlotName;
	switch (SlotType)
	{
	case EProtoSaveSlotType::Quick:
		SlotName = GetQuickSaveSlotName(EffectiveCharacterId);
		break;
	case EProtoSaveSlotType::Auto:
		SlotName = GetAutoSaveSlotName(EffectiveCharacterId, SaveIndex);
		break;
	case EProtoSaveSlotType::Manual:
	default:
		SlotName = GetManualSaveSlotName(EffectiveCharacterId, SaveIndex);
		break;
	}

	UProtoSaveGame* SaveGame = BuildSaveGame(PlayerController, EffectiveCharacterId, CharacterName, SlotType, SaveIndex, SlotName);
	if (!IsValid(SaveGame))
	{
		return false;
	}

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveGame, SlotName, UserIndex);
	if (bSaved)
	{
		RememberSave(SaveGame->Metadata);
		if (SlotType == EProtoSaveSlotType::Manual)
		{
			TrimManualSaves(EffectiveCharacterId);
		}

		UE_LOG(LogTemp, Log, TEXT("Saved game to slot %s."), *SlotName);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SaveGameToSlot failed for slot %s."), *SlotName);
	}

	return bSaved;
}

UProtoSaveGame* UProtoSaveSubsystem::BuildSaveGame(APlayerController* PlayerController, const FString& CharacterId,
	const FString& CharacterName, EProtoSaveSlotType SlotType, int32 SaveIndex, const FString& SlotName)
{
	if (!IsValid(PlayerController))
	{
		return nullptr;
	}

	const AProtoPlayer* Player = Cast<AProtoPlayer>(PlayerController->GetPawn());
	if (!IsValid(Player))
	{
		return nullptr;
	}

	UProtoSaveGame* SaveGame = Cast<UProtoSaveGame>(UGameplayStatics::CreateSaveGameObject(UProtoSaveGame::StaticClass()));
	if (!IsValid(SaveGame))
	{
		return nullptr;
	}

	SaveGame->Metadata.CharacterId = CharacterId.IsEmpty() ? TEXT("DefaultCharacter") : CharacterId;
	SaveGame->Metadata.CharacterName = CharacterName.IsEmpty() ? TEXT("Player") : CharacterName;
	SaveGame->Metadata.SlotName = SlotName;
	SaveGame->Metadata.SlotType = SlotType;
	SaveGame->Metadata.SaveIndex = SaveIndex;
	SaveGame->Metadata.RealSaveTime = FDateTime::Now();
	SaveGame->Metadata.PlayerLocation = Player->GetActorLocation();
	SaveGame->Metadata.MapName = GetCurrentMapName(PlayerController->GetWorld());
	SaveGame->Metadata.LocationName = FText::FromName(SaveGame->Metadata.MapName);
	SaveGame->Metadata.PlayTimeSeconds = UGameplayStatics::GetRealTimeSeconds(PlayerController);
	if (const UWorld* World = PlayerController->GetWorld())
	{
		if (const UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
		{
			SaveGame->TimeState = TimeSubsystem->MakeSaveData();
			SaveGame->Metadata.GameDay = SaveGame->TimeState.GameDay;
			SaveGame->Metadata.GameHour = SaveGame->TimeState.GameHour;
		}
	}

	if (const AProtoPlayerState* ProtoPlayerState = PlayerController->GetPlayerState<AProtoPlayerState>())
	{
		if (const UProtoProgressionComponent* ProgressionComponent = ProtoPlayerState->GetProgressionComponent())
		{
			SaveGame->ProgressionState = ProgressionComponent->MakeSaveData();
			SaveGame->Metadata.PlayerLevel = ProgressionComponent->GetPlayerLevel();
		}

		if (const UProtoConditionComponent* ConditionComponent = ProtoPlayerState->GetConditionComponent())
		{
			SaveGame->ConditionState = ConditionComponent->MakeSaveData();
		}

		if (const UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
		{
			SaveGame->ActiveEffectState = ActiveEffectComponent->MakeSaveData();
		}

		if (const UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent())
		{
			SaveGame->HumanState = HumanComponent->MakeSaveData();
		}

		if (const UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
		{
			SaveGame->TalentState = TalentComponent->MakeSaveData();
		}

		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			SaveGame->PerkState = PerkComponent->MakeSaveData();
		}

		if (const UProtoChallengeComponent* ChallengeComponent = ProtoPlayerState->GetChallengeComponent())
		{
			SaveGame->ChallengeState = ChallengeComponent->MakeSaveData();
		}

		if (const UProtoHonorComponent* HonorComponent = ProtoPlayerState->GetHonorComponent())
		{
			SaveGame->HonorState = HonorComponent->MakeSaveData();
		}

		if (const UProtoRespectComponent* RespectComponent = ProtoPlayerState->GetRespectComponent())
		{
			SaveGame->RespectState = RespectComponent->MakeSaveData();
		}

		if (const UProtoEventComponent* EventComponent = ProtoPlayerState->GetEventComponent())
		{
			SaveGame->EventState = EventComponent->MakeSaveData();
		}

		if (const UProtoCraftingComponent* CraftingComponent = ProtoPlayerState->GetCraftingComponent())
		{
			SaveGame->CraftingState = CraftingComponent->MakeSaveData();
		}
	}

	if (const UProtoQuestComponent* QuestComponent = Player->GetQuestComponent())
	{
		SaveGame->QuestState = QuestComponent->MakeSaveData();
	}

	if (const UProtoLocationComponent* LocationComponent = Player->GetLocationComponent())
	{
		SaveGame->LocationState = LocationComponent->MakeSaveData();
	}

	if (const UProtoAppearanceComponent* AppearanceComponent = Player->GetAppearanceComponent())
	{
		SaveGame->AppearanceState = AppearanceComponent->MakeSaveData();
	}

	if (const UProtoInventoryComponent* InventoryComponent = Player->GetInventoryComponent())
	{
		SaveGame->InventoryState = InventoryComponent->MakeSaveData();
	}

	if (const UProtoEquipmentComponent* EquipmentComponent = Player->GetEquipmentComponent())
	{
		SaveGame->EquipmentState = EquipmentComponent->MakeSaveData();
	}

	SaveGame->WorldState = BuildWorldState(PlayerController->GetWorld());

	return SaveGame;
}

bool UProtoSaveSubsystem::ApplySaveGame(APlayerController* PlayerController, const UProtoSaveGame* SaveGame, bool bRestorePlayerLocation)
{
	if (!IsValid(PlayerController) || !IsValid(SaveGame))
	{
		return false;
	}

	AProtoPlayer* Player = Cast<AProtoPlayer>(PlayerController->GetPawn());
	if (!IsValid(Player))
	{
		return false;
	}

	if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(PlayerController))
	{
		ProtoPlayerController->SetSaveCharacterIdentity(SaveGame->Metadata.CharacterId, SaveGame->Metadata.CharacterName);
	}

	if (bRestorePlayerLocation)
	{
		Player->SetActorLocation(SaveGame->Metadata.PlayerLocation, false, nullptr, ETeleportType::TeleportPhysics);
	}

	if (UWorld* World = PlayerController->GetWorld())
	{
		if (UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
		{
			TimeSubsystem->ApplySaveData(SaveGame->TimeState);
		}
	}

	if (UProtoQuestComponent* QuestComponent = Player->GetQuestComponent())
	{
		QuestComponent->ApplySaveData(SaveGame->QuestState);
	}

	if (UProtoLocationComponent* LocationComponent = Player->GetLocationComponent())
	{
		LocationComponent->ApplySaveData(SaveGame->LocationState);
	}

	if (UProtoAppearanceComponent* AppearanceComponent = Player->GetAppearanceComponent())
	{
		AppearanceComponent->ApplySaveData(SaveGame->AppearanceState);
	}

	if (UProtoInventoryComponent* InventoryComponent = Player->GetInventoryComponent())
	{
		InventoryComponent->ApplySaveData(SaveGame->InventoryState);
	}

	if (UProtoEquipmentComponent* EquipmentComponent = Player->GetEquipmentComponent())
	{
		EquipmentComponent->ApplySaveData(SaveGame->EquipmentState);
	}

	ApplyWorldState(PlayerController->GetWorld(), SaveGame->WorldState);

	if (AProtoPlayerState* ProtoPlayerState = PlayerController->GetPlayerState<AProtoPlayerState>())
	{
		if (UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
		{
			ActiveEffectComponent->ClearActiveEffects();
		}

		if (UProtoProgressionComponent* ProgressionComponent = ProtoPlayerState->GetProgressionComponent())
		{
			ProgressionComponent->ApplySaveData(SaveGame->ProgressionState);
		}

		if (UProtoConditionComponent* ConditionComponent = ProtoPlayerState->GetConditionComponent())
		{
			ConditionComponent->ApplySaveData(SaveGame->ConditionState);
		}

		if (UProtoHumanComponent* HumanComponent = ProtoPlayerState->GetHumanComponent())
		{
			HumanComponent->ApplySaveData(SaveGame->HumanState);
		}

		if (UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
		{
			TalentComponent->ApplySaveData(SaveGame->TalentState);
		}

		if (UProtoActiveEffectComponent* ActiveEffectComponent = ProtoPlayerState->GetActiveEffectComponent())
		{
			ActiveEffectComponent->InitializeActiveEffectDependencies(
				ProtoPlayerState->GetHumanComponent(),
				ProtoPlayerState->GetTalentComponent());
			ActiveEffectComponent->ApplySaveData(SaveGame->ActiveEffectState);
		}

		if (UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			PerkComponent->ApplySaveData(SaveGame->PerkState);
		}

		if (UProtoChallengeComponent* ChallengeComponent = ProtoPlayerState->GetChallengeComponent())
		{
			ChallengeComponent->ApplySaveData(SaveGame->ChallengeState);
		}

		if (UProtoHonorComponent* HonorComponent = ProtoPlayerState->GetHonorComponent())
		{
			HonorComponent->ApplySaveData(SaveGame->HonorState);
		}

		if (UProtoRespectComponent* RespectComponent = ProtoPlayerState->GetRespectComponent())
		{
			RespectComponent->ApplySaveData(SaveGame->RespectState);
		}

		if (UProtoEventComponent* EventComponent = ProtoPlayerState->GetEventComponent())
		{
			EventComponent->ApplySaveData(SaveGame->EventState);
		}

		if (UProtoCraftingComponent* CraftingComponent = ProtoPlayerState->GetCraftingComponent())
		{
			CraftingComponent->InitializeCraftingDependencies(
				ProtoPlayerState->GetHumanComponent(),
				ProtoPlayerState->GetTalentComponent());
			CraftingComponent->ApplySaveData(SaveGame->CraftingState);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded game from slot %s."), *SaveGame->Metadata.SlotName);
	return true;
}

FProtoSavedWorldState UProtoSaveSubsystem::BuildWorldState(UWorld* World) const
{
	FProtoSavedWorldState WorldState;
	WorldState.DestroyedWorldItemIds = DestroyedWorldItemIds;

	if (!IsValid(World))
	{
		return WorldState;
	}

	TArray<AActor*> Actors;

	UGameplayStatics::GetAllActorsOfClass(World, AProtoWorldItem::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoWorldItem* WorldItem = Cast<AProtoWorldItem>(Actor);
		if (!IsValid(WorldItem) || !IsValid(WorldItem->GetItemData()))
		{
			continue;
		}

		const FName WorldStateId = WorldItem->GetWorldStateId();
		if (WorldState.DestroyedWorldItemIds.Contains(WorldStateId))
		{
			continue;
		}

		WorldState.WorldItems.Add(WorldItem->MakeWorldItemSaveData());
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoContainer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoContainer* Container = Cast<AProtoContainer>(Actor);
		if (IsValid(Container))
		{
			WorldState.Containers.Add(Container->MakeContainerSaveData());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoTravelDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoTravelDoor* TravelDoor = Cast<AProtoTravelDoor>(Actor);
		if (IsValid(TravelDoor))
		{
			WorldState.TravelDoors.Add(TravelDoor->MakeTravelDoorSaveData());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoDoor* Door = Cast<AProtoDoor>(Actor);
		if (IsValid(Door))
		{
			WorldState.Doors.Add(Door->MakeDoorSaveData());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDeviceActor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoDeviceActor* DeviceActor = Cast<AProtoDeviceActor>(Actor);
		if (IsValid(DeviceActor))
		{
			WorldState.Devices.Add(DeviceActor->MakeDeviceSaveData());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoNonPlayer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoNonPlayer* NonPlayer = Cast<AProtoNonPlayer>(Actor);
		if (IsValid(NonPlayer))
		{
			WorldState.NonPlayers.Add(NonPlayer->MakeNonPlayerSaveData());
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoCreature::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		const AProtoCreature* Creature = Cast<AProtoCreature>(Actor);
		if (IsValid(Creature))
		{
			WorldState.Creatures.Add(Creature->MakeCreatureSaveData());
		}
	}

	return WorldState;
}

void UProtoSaveSubsystem::ApplyWorldState(UWorld* World, const FProtoSavedWorldState& WorldState)
{
	if (!IsValid(World))
	{
		return;
	}

	DestroyedWorldItemIds = WorldState.DestroyedWorldItemIds;

	TMap<FName, FProtoSavedWorldItemActorState> SavedWorldItemsById;
	for (const FProtoSavedWorldItemActorState& SavedWorldItem : WorldState.WorldItems)
	{
		if (!SavedWorldItem.WorldStateId.IsNone())
		{
			SavedWorldItemsById.Add(SavedWorldItem.WorldStateId, SavedWorldItem);
		}
	}

	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(World, AProtoWorldItem::StaticClass(), Actors);
	TSet<FName> ExistingWorldItemIds;
	for (AActor* Actor : Actors)
	{
		AProtoWorldItem* WorldItem = Cast<AProtoWorldItem>(Actor);
		if (!IsValid(WorldItem))
		{
			continue;
		}

		const FName WorldStateId = WorldItem->GetWorldStateId();
		ExistingWorldItemIds.Add(WorldStateId);
		if (WorldState.DestroyedWorldItemIds.Contains(WorldStateId))
		{
			WorldItem->Destroy();
			continue;
		}

		if (const FProtoSavedWorldItemActorState* SavedWorldItem = SavedWorldItemsById.Find(WorldStateId))
		{
			WorldItem->ApplyWorldItemSaveData(*SavedWorldItem);
		}
	}

	for (const FProtoSavedWorldItemActorState& SavedWorldItem : WorldState.WorldItems)
	{
		if (!SavedWorldItem.bRuntimeSpawned
			|| ExistingWorldItemIds.Contains(SavedWorldItem.WorldStateId)
			|| WorldState.DestroyedWorldItemIds.Contains(SavedWorldItem.WorldStateId))
		{
			continue;
		}

		TSubclassOf<AProtoWorldItem> WorldItemClass = SavedWorldItem.WorldItemClass.LoadSynchronous();
		if (!WorldItemClass)
		{
			WorldItemClass = AProtoWorldItem::StaticClass();
		}

		AProtoWorldItem* SpawnedWorldItem = World->SpawnActor<AProtoWorldItem>(WorldItemClass, SavedWorldItem.Transform);
		if (IsValid(SpawnedWorldItem))
		{
			SpawnedWorldItem->ApplyWorldItemSaveData(SavedWorldItem);
		}
	}

	TMap<FName, FProtoSavedContainerActorState> SavedContainersById;
	for (const FProtoSavedContainerActorState& SavedContainer : WorldState.Containers)
	{
		if (!SavedContainer.WorldStateId.IsNone())
		{
			SavedContainersById.Add(SavedContainer.WorldStateId, SavedContainer);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoContainer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoContainer* Container = Cast<AProtoContainer>(Actor);
		if (!IsValid(Container))
		{
			continue;
		}

		if (const FProtoSavedContainerActorState* SavedContainer = SavedContainersById.Find(Container->GetWorldStateId()))
		{
			Container->ApplyContainerSaveData(*SavedContainer);
		}
	}

	TMap<FName, FProtoSavedTravelDoorActorState> SavedTravelDoorsById;
	for (const FProtoSavedTravelDoorActorState& SavedTravelDoor : WorldState.TravelDoors)
	{
		if (!SavedTravelDoor.WorldStateId.IsNone())
		{
			SavedTravelDoorsById.Add(SavedTravelDoor.WorldStateId, SavedTravelDoor);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoTravelDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoTravelDoor* TravelDoor = Cast<AProtoTravelDoor>(Actor);
		if (!IsValid(TravelDoor))
		{
			continue;
		}

		if (const FProtoSavedTravelDoorActorState* SavedTravelDoor = SavedTravelDoorsById.Find(TravelDoor->GetWorldStateId()))
		{
			TravelDoor->ApplyTravelDoorSaveData(*SavedTravelDoor);
		}
	}

	TMap<FName, FProtoSavedDoorActorState> SavedDoorsById;
	for (const FProtoSavedDoorActorState& SavedDoor : WorldState.Doors)
	{
		if (!SavedDoor.WorldStateId.IsNone())
		{
			SavedDoorsById.Add(SavedDoor.WorldStateId, SavedDoor);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDoor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoDoor* Door = Cast<AProtoDoor>(Actor);
		if (!IsValid(Door))
		{
			continue;
		}

		if (const FProtoSavedDoorActorState* SavedDoor = SavedDoorsById.Find(Door->GetWorldStateId()))
		{
			Door->ApplyDoorSaveData(*SavedDoor);
		}
	}

	TMap<FName, FProtoSavedDeviceActorState> SavedDevicesById;
	for (const FProtoSavedDeviceActorState& SavedDevice : WorldState.Devices)
	{
		if (!SavedDevice.WorldStateId.IsNone())
		{
			SavedDevicesById.Add(SavedDevice.WorldStateId, SavedDevice);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoDeviceActor::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoDeviceActor* DeviceActor = Cast<AProtoDeviceActor>(Actor);
		if (!IsValid(DeviceActor))
		{
			continue;
		}

		if (const FProtoSavedDeviceActorState* SavedDevice = SavedDevicesById.Find(DeviceActor->GetWorldStateId()))
		{
			DeviceActor->ApplyDeviceSaveData(*SavedDevice);
		}
	}

	TMap<FName, FProtoSavedCharacterActorState> SavedNonPlayersById;
	for (const FProtoSavedCharacterActorState& SavedNonPlayer : WorldState.NonPlayers)
	{
		if (!SavedNonPlayer.WorldStateId.IsNone())
		{
			SavedNonPlayersById.Add(SavedNonPlayer.WorldStateId, SavedNonPlayer);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoNonPlayer::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoNonPlayer* NonPlayer = Cast<AProtoNonPlayer>(Actor);
		if (!IsValid(NonPlayer))
		{
			continue;
		}

		if (const FProtoSavedCharacterActorState* SavedNonPlayer = SavedNonPlayersById.Find(NonPlayer->GetWorldStateId()))
		{
			NonPlayer->ApplyNonPlayerSaveData(*SavedNonPlayer);
		}
	}

	TMap<FName, FProtoSavedCharacterActorState> SavedCreaturesById;
	for (const FProtoSavedCharacterActorState& SavedCreature : WorldState.Creatures)
	{
		if (!SavedCreature.WorldStateId.IsNone())
		{
			SavedCreaturesById.Add(SavedCreature.WorldStateId, SavedCreature);
		}
	}

	Actors.Reset();
	UGameplayStatics::GetAllActorsOfClass(World, AProtoCreature::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		AProtoCreature* Creature = Cast<AProtoCreature>(Actor);
		if (!IsValid(Creature))
		{
			continue;
		}

		if (const FProtoSavedCharacterActorState* SavedCreature = SavedCreaturesById.Find(Creature->GetWorldStateId()))
		{
			Creature->ApplyCreatureSaveData(*SavedCreature);
		}
	}
}

FName UProtoSaveSubsystem::GetCurrentMapName(UWorld* World) const
{
	if (!IsValid(World))
	{
		return NAME_None;
	}

	FString MapName = World->GetMapName();
	MapName.RemoveFromStart(World->StreamingLevelsPrefix);
	return FName(*MapName);
}

int32 UProtoSaveSubsystem::GetNextManualSaveIndex(const FString& CharacterId) const
{
	int32 HighestManualIndex = -1;
	for (const FProtoSaveMetadata& Metadata : KnownSaves)
	{
		if (Metadata.CharacterId == CharacterId && Metadata.SlotType == EProtoSaveSlotType::Manual)
		{
			HighestManualIndex = FMath::Max(HighestManualIndex, Metadata.SaveIndex);
		}
	}

	return HighestManualIndex + 1;
}

int32 UProtoSaveSubsystem::GetNextAutoSaveIndex(const FString& CharacterId)
{
	const int32 CurrentIndex = NextAutoSaveIndexByCharacter.FindRef(CharacterId);
	NextAutoSaveIndexByCharacter.FindOrAdd(CharacterId) = (CurrentIndex + 1) % AutoSaveSlotCount;
	SaveCatalog();
	return CurrentIndex;
}

void UProtoSaveSubsystem::RememberSave(const FProtoSaveMetadata& Metadata)
{
	KnownSaves.RemoveAll([&Metadata](const FProtoSaveMetadata& ExistingMetadata)
	{
		return ExistingMetadata.SlotName == Metadata.SlotName;
	});

	KnownSaves.Add(Metadata);
	SaveCatalog();
}

void UProtoSaveSubsystem::TrimManualSaves(const FString& CharacterId)
{
	TArray<FProtoSaveMetadata> ManualSaves;
	for (const FProtoSaveMetadata& Metadata : KnownSaves)
	{
		if (Metadata.CharacterId == CharacterId && Metadata.SlotType == EProtoSaveSlotType::Manual)
		{
			ManualSaves.Add(Metadata);
		}
	}

	ManualSaves.Sort([](const FProtoSaveMetadata& A, const FProtoSaveMetadata& B)
	{
		return A.RealSaveTime < B.RealSaveTime;
	});

	while (ManualSaves.Num() > MaxManualSavesPerCharacter)
	{
		const FProtoSaveMetadata SaveToDelete = ManualSaves[0];
		UGameplayStatics::DeleteGameInSlot(SaveToDelete.SlotName, UserIndex);
		KnownSaves.RemoveAll([&SaveToDelete](const FProtoSaveMetadata& Metadata)
		{
			return Metadata.SlotName == SaveToDelete.SlotName;
		});
		ManualSaves.RemoveAt(0);
	}

	SaveCatalog();
}

void UProtoSaveSubsystem::LoadCatalog()
{
	if (!UGameplayStatics::DoesSaveGameExist(SaveCatalogSlotName, UserIndex))
	{
		return;
	}

	const UProtoSaveCatalog* SaveCatalog = Cast<UProtoSaveCatalog>(UGameplayStatics::LoadGameFromSlot(SaveCatalogSlotName, UserIndex));
	if (!IsValid(SaveCatalog))
	{
		return;
	}

	KnownSaves = SaveCatalog->KnownSaves;
	NextAutoSaveIndexByCharacter = SaveCatalog->NextAutoSaveIndexByCharacter;
}

void UProtoSaveSubsystem::SaveCatalog() const
{
	UProtoSaveCatalog* SaveCatalog = Cast<UProtoSaveCatalog>(UGameplayStatics::CreateSaveGameObject(UProtoSaveCatalog::StaticClass()));
	if (!IsValid(SaveCatalog))
	{
		return;
	}

	SaveCatalog->KnownSaves = KnownSaves;
	SaveCatalog->NextAutoSaveIndexByCharacter = NextAutoSaveIndexByCharacter;
	UGameplayStatics::SaveGameToSlot(SaveCatalog, SaveCatalogSlotName, UserIndex);
}

FString UProtoSaveSubsystem::BuildSlotName(const FString& CharacterId, const FString& SlotSuffix) const
{
	const FString SafeCharacterId = CharacterId.IsEmpty() ? TEXT("DefaultCharacter") : CharacterId;
	return FString::Printf(TEXT("Proto_%s_%s"), *SafeCharacterId, *SlotSuffix);
}
