// Sarillo Creative Co.


#include "Characters/Player/Components/ProtoQuestComponent.h"

#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"

UProtoQuestComponent::UProtoQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoQuestComponent::BeginPlay()
{
	Super::BeginPlay();

	for (UProtoQuestData* QuestData : StartingQuests)
	{
		StartQuest(QuestData);
	}
}

bool UProtoQuestComponent::StartQuest(UProtoQuestData* QuestData)
{
	if (!IsValid(QuestData) || !QuestData->HasValidFirstStage())
	{
		return false;
	}

	if (FProtoActiveQuest* ExistingQuest = FindQuest(QuestData))
	{
		return ExistingQuest->Status == EProtoQuestRuntimeStatus::Active;
	}

	FProtoActiveQuest NewQuest;
	NewQuest.QuestData = QuestData;
	NewQuest.CurrentStageNumber = QuestData->GetFirstStageNumber();
	NewQuest.Status = EProtoQuestRuntimeStatus::Active;
	Quests.Add(NewQuest);

	if (!IsValid(CurrentQuestData))
	{
		SetCurrentQuestInternal(QuestData);
	}

	QueueQuestStartedPopup(QuestData, QuestData->FindStageByNumber(NewQuest.CurrentStageNumber));
	OnQuestsChanged.Broadcast();
	return true;
}

bool UProtoQuestComponent::CompleteQuest(UProtoQuestData* QuestData)
{
	FProtoActiveQuest* ActiveQuest = FindQuest(QuestData);
	if (!ActiveQuest || ActiveQuest->Status != EProtoQuestRuntimeStatus::Active)
	{
		return false;
	}

	const FProtoQuestStage* CurrentStage = QuestData->FindStageByNumber(ActiveQuest->CurrentStageNumber);
	ActiveQuest->Status = EProtoQuestRuntimeStatus::Completed;
	AwardQuestExperience(QuestData);
	if (IsValid(QuestData))
	{
		if (AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
		{
			if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
			{
				if (CurrentStage)
				{
					PlayerController->QueueQuestObjectivePopup(CurrentStage->Description, true);
				}
				PlayerController->QueueQuestCompletedPopup(QuestData->QuestName);
			}
		}
	}
	RefreshCurrentQuestAfterStatusChange(QuestData);
	OnQuestsChanged.Broadcast();
	return true;
}

bool UProtoQuestComponent::FailQuest(UProtoQuestData* QuestData)
{
	FProtoActiveQuest* ActiveQuest = FindQuest(QuestData);
	if (!ActiveQuest || ActiveQuest->Status != EProtoQuestRuntimeStatus::Active)
	{
		return false;
	}

	const FProtoQuestStage* CurrentStage = QuestData->FindStageByNumber(ActiveQuest->CurrentStageNumber);
	ActiveQuest->Status = EProtoQuestRuntimeStatus::Failed;
	QueueQuestFailedPopup(QuestData, CurrentStage);
	RefreshCurrentQuestAfterStatusChange(QuestData);
	OnQuestsChanged.Broadcast();
	return true;
}

bool UProtoQuestComponent::AdvanceQuestByEvent(FGameplayTag QuestEventTag)
{
	bool bAdvancedAnyQuest = false;

	for (FProtoActiveQuest& Quest : Quests)
	{
		if (Quest.Status != EProtoQuestRuntimeStatus::Active || !IsValid(Quest.QuestData))
		{
			continue;
		}

		if (AdvanceSpecificQuestByEvent(Quest.QuestData, QuestEventTag))
		{
			bAdvancedAnyQuest = true;
		}
	}

	return bAdvancedAnyQuest;
}

bool UProtoQuestComponent::AdvanceSpecificQuestByEvent(UProtoQuestData* QuestData, FGameplayTag QuestEventTag)
{
	FProtoActiveQuest* ActiveQuest = FindQuest(QuestData);
	if (!ActiveQuest || ActiveQuest->Status != EProtoQuestRuntimeStatus::Active || !QuestEventTag.IsValid())
	{
		return false;
	}

	const FProtoQuestStage* CurrentStage = QuestData->FindStageByNumber(ActiveQuest->CurrentStageNumber);
	if (!CurrentStage || CurrentStage->CompletionEventTag != QuestEventTag)
	{
		return false;
	}

	if (CurrentStage->StageResult == EProtoQuestStageResult::QuestFinished)
	{
		ActiveQuest->Status = EProtoQuestRuntimeStatus::Completed;
		AwardQuestExperience(QuestData);
		QueueQuestFinishedPopup(QuestData, *CurrentStage);
		RefreshCurrentQuestAfterStatusChange(QuestData);
		OnQuestsChanged.Broadcast();
		return true;
	}

	if (CurrentStage->StageResult == EProtoQuestStageResult::QuestFailed)
	{
		ActiveQuest->Status = EProtoQuestRuntimeStatus::Failed;
		QueueQuestFailedPopup(QuestData, CurrentStage);
		RefreshCurrentQuestAfterStatusChange(QuestData);
		OnQuestsChanged.Broadcast();
		return true;
	}

	const FProtoQuestStage* NextStage = QuestData->FindNextStageAfter(ActiveQuest->CurrentStageNumber);
	if (!NextStage)
	{
		ActiveQuest->Status = EProtoQuestRuntimeStatus::Completed;
		AwardQuestExperience(QuestData);
		QueueQuestFinishedPopup(QuestData, *CurrentStage);
		RefreshCurrentQuestAfterStatusChange(QuestData);
		OnQuestsChanged.Broadcast();
		return true;
	}

	ActiveQuest->CurrentStageNumber = NextStage->StageNumber;
	QueueQuestAdvancedPopup(QuestData, *CurrentStage, NextStage);
	OnQuestsChanged.Broadcast();
	return true;
}

bool UProtoQuestComponent::IsQuestActive(UProtoQuestData* QuestData) const
{
	const FProtoActiveQuest* Quest = FindQuest(QuestData);
	return Quest && Quest->Status == EProtoQuestRuntimeStatus::Active;
}

bool UProtoQuestComponent::SetCurrentQuest(UProtoQuestData* NewCurrentQuestData)
{
	const FProtoActiveQuest* Quest = FindQuest(NewCurrentQuestData);
	if (!Quest || Quest->Status != EProtoQuestRuntimeStatus::Active)
	{
		return false;
	}

	SetCurrentQuestInternal(NewCurrentQuestData);
	OnQuestsChanged.Broadcast();
	return true;
}

FProtoActiveQuest UProtoQuestComponent::GetCurrentQuest() const
{
	const FProtoActiveQuest* Quest = FindQuest(CurrentQuestData);
	return Quest ? *Quest : FProtoActiveQuest();
}

FProtoSavedQuestState UProtoQuestComponent::MakeSaveData() const
{
	FProtoSavedQuestState SaveData;
	SaveData.CurrentQuestData = CurrentQuestData.Get();

	for (const FProtoActiveQuest& Quest : Quests)
	{
		if (!IsValid(Quest.QuestData))
		{
			continue;
		}

		FProtoSavedQuest SavedQuest;
		SavedQuest.QuestData = Quest.QuestData.Get();
		SavedQuest.CurrentStageNumber = Quest.CurrentStageNumber;
		SavedQuest.Status = Quest.Status;
		SaveData.Quests.Add(SavedQuest);
	}

	return SaveData;
}

void UProtoQuestComponent::ApplySaveData(const FProtoSavedQuestState& SaveData)
{
	Quests.Reset();
	CurrentQuestData = nullptr;

	for (const FProtoSavedQuest& SavedQuest : SaveData.Quests)
	{
		UProtoQuestData* QuestData = ResolveSavedQuestData(SavedQuest.QuestData);
		if (!IsValid(QuestData))
		{
			continue;
		}

		const int32 SavedStageNumber = SavedQuest.CurrentStageNumber;
		const bool bHasSavedStage = QuestData->FindStageByNumber(SavedStageNumber) != nullptr;
		const int32 RuntimeStageNumber = bHasSavedStage ? SavedStageNumber : QuestData->GetFirstStageNumber();
		if (RuntimeStageNumber == INDEX_NONE)
		{
			continue;
		}

		FProtoActiveQuest RuntimeQuest;
		RuntimeQuest.QuestData = QuestData;
		RuntimeQuest.CurrentStageNumber = RuntimeStageNumber;
		RuntimeQuest.Status = SavedQuest.Status;
		Quests.Add(RuntimeQuest);
	}

	UProtoQuestData* SavedCurrentQuestData = ResolveSavedQuestData(SaveData.CurrentQuestData);
	if (IsQuestActive(SavedCurrentQuestData))
	{
		CurrentQuestData = SavedCurrentQuestData;
	}
	else
	{
		CurrentQuestData = FindFirstActiveQuestData();
	}

	OnCurrentQuestChanged.Broadcast(CurrentQuestData);
	OnQuestsChanged.Broadcast();
}

FProtoActiveQuest* UProtoQuestComponent::FindQuest(UProtoQuestData* QuestData)
{
	if (!IsValid(QuestData))
	{
		return nullptr;
	}

	for (FProtoActiveQuest& Quest : Quests)
	{
		if (Quest.QuestData == QuestData)
		{
			return &Quest;
		}
	}

	return nullptr;
}

const FProtoActiveQuest* UProtoQuestComponent::FindQuest(UProtoQuestData* QuestData) const
{
	if (!IsValid(QuestData))
	{
		return nullptr;
	}

	for (const FProtoActiveQuest& Quest : Quests)
	{
		if (Quest.QuestData == QuestData)
		{
			return &Quest;
		}
	}

	return nullptr;
}

UProtoQuestData* UProtoQuestComponent::ResolveSavedQuestData(const TSoftObjectPtr<UProtoQuestData>& SavedQuestData) const
{
	if (SavedQuestData.IsNull())
	{
		return nullptr;
	}

	UProtoQuestData* QuestData = SavedQuestData.Get();
	if (IsValid(QuestData))
	{
		return QuestData;
	}

	TSoftObjectPtr<UProtoQuestData> QuestDataToLoad = SavedQuestData;
	return QuestDataToLoad.LoadSynchronous();
}

void UProtoQuestComponent::SetCurrentQuestInternal(UProtoQuestData* NewCurrentQuestData)
{
	if (CurrentQuestData == NewCurrentQuestData)
	{
		return;
	}

	CurrentQuestData = NewCurrentQuestData;
	OnCurrentQuestChanged.Broadcast(CurrentQuestData);
}

void UProtoQuestComponent::RefreshCurrentQuestAfterStatusChange(UProtoQuestData* ChangedQuestData)
{
	if (CurrentQuestData != ChangedQuestData)
	{
		return;
	}

	SetCurrentQuestInternal(FindFirstActiveQuestData());
}

UProtoQuestData* UProtoQuestComponent::FindFirstActiveQuestData() const
{
	for (const FProtoActiveQuest& Quest : Quests)
	{
		if (Quest.Status == EProtoQuestRuntimeStatus::Active && IsValid(Quest.QuestData))
		{
			return Quest.QuestData;
		}
	}

	return nullptr;
}

void UProtoQuestComponent::QueueQuestStartedPopup(UProtoQuestData* QuestData, const FProtoQuestStage* FirstStage) const
{
	if (!IsValid(QuestData))
	{
		return;
	}

	if (const AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
	{
		if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
		{
			PlayerController->QueueQuestAddedPopup(QuestData->QuestName);
			if (FirstStage)
			{
				PlayerController->QueueQuestObjectivePopup(FirstStage->Description, false);
			}
		}
	}
}

void UProtoQuestComponent::QueueQuestAdvancedPopup(UProtoQuestData* QuestData, const FProtoQuestStage& CompletedStage, const FProtoQuestStage* NextStage) const
{
	if (!IsValid(QuestData))
	{
		return;
	}

	if (const AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
	{
		if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
		{
			PlayerController->QueueQuestObjectiveAdvancedPopup(
				CompletedStage.Description,
				true,
				NextStage ? NextStage->Description : FText::GetEmpty());
		}
	}
}

void UProtoQuestComponent::QueueQuestFinishedPopup(UProtoQuestData* QuestData, const FProtoQuestStage& FinalStage) const
{
	if (!IsValid(QuestData))
	{
		return;
	}

	if (const AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
	{
		if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
		{
			PlayerController->QueueQuestObjectivePopup(FinalStage.Description, true);
			PlayerController->QueueQuestCompletedPopup(QuestData->QuestName);
		}
	}
}

void UProtoQuestComponent::QueueQuestFailedPopup(UProtoQuestData* QuestData, const FProtoQuestStage* FailedStage) const
{
	if (!IsValid(QuestData))
	{
		return;
	}

	if (const AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
	{
		if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
		{
			if (FailedStage)
			{
				PlayerController->QueueQuestObjectivePopup(FailedStage->Description, true);
			}
			PlayerController->QueueQuestFailedPopup(QuestData->QuestName);
		}
	}
}

void UProtoQuestComponent::AwardQuestExperience(UProtoQuestData* QuestData) const
{
	if (!IsValid(QuestData) || QuestData->ExperienceReward <= 0)
	{
		return;
	}

	AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner());
	if (!IsValid(OwningPlayer))
	{
		return;
	}

	AProtoPlayerState* ProtoPlayerState = OwningPlayer->GetPlayerState<AProtoPlayerState>();
	UProtoProgressionComponent* ProgressionComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetProgressionComponent()
		: nullptr;
	if (!IsValid(ProgressionComponent))
	{
		return;
	}

	const int32 PreviousPlayerLevel = ProgressionComponent->GetPlayerLevel();
	const int32 PreviousExperience = ProgressionComponent->GetCurrentExperience();
	const int32 PreviousExperienceRequiredForCurrentLevel = ProgressionComponent->GetExperienceRequiredForCurrentLevel();
	const int32 PreviousExperienceRequiredForNextLevel = ProgressionComponent->GetExperienceToNextLevel();

	ProgressionComponent->AddExperience(QuestData->ExperienceReward);

	if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
	{
		PlayerController->ShowExperiencePopup(
			QuestData->ExperienceReward,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			ProgressionComponent->GetPlayerLevel(),
			ProgressionComponent->GetCurrentExperience(),
			ProgressionComponent->GetExperienceRequiredForCurrentLevel(),
			ProgressionComponent->GetExperienceToNextLevel());
	}
}
