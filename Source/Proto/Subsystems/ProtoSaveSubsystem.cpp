// Sarillo Creative Co.


#include "Subsystems/ProtoSaveSubsystem.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoConditionComponent.h"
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
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Save/ProtoSaveCatalog.h"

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

	return SaveGame;
}

bool UProtoSaveSubsystem::ApplySaveGame(APlayerController* PlayerController, const UProtoSaveGame* SaveGame)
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

	Player->SetActorLocation(SaveGame->Metadata.PlayerLocation, false, nullptr, ETeleportType::TeleportPhysics);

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

	if (AProtoPlayerState* ProtoPlayerState = PlayerController->GetPlayerState<AProtoPlayerState>())
	{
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
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded game from slot %s."), *SaveGame->Metadata.SlotName);
	return true;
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
