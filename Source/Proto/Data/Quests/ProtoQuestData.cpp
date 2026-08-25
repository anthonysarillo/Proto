// Sarillo Creative Co.


#include "Data/Quests/ProtoQuestData.h"

namespace
{
bool DoesQuestTagStartWith(const FGameplayTag& Tag, const TCHAR* Prefix)
{
	return Tag.IsValid() && Tag.ToString().StartsWith(Prefix);
}

bool IsBroadQuestCompletionEventTag(const FGameplayTag& Tag)
{
	if (!Tag.IsValid())
	{
		return false;
	}

	const FString TagString = Tag.ToString();
	return TagString == TEXT("Event.Pickup.Item")
		|| TagString == TEXT("Event.Contact.NonPlayer")
		|| TagString == TEXT("Event.Contact.Actor");
}
}

TArray<FText> UProtoQuestData::ValidateData() const
{
	TArray<FText> Warnings;

	if (QuestId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoQuestValidation", "MissingQuestId", "QuestId is None."));
	}

	if (QuestName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoQuestValidation", "MissingQuestName", "QuestName is empty."));
	}

	if (Stages.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoQuestValidation", "MissingStages", "Quest has no stages."));
		return Warnings;
	}

	TSet<int32> UsedStageNumbers;
	int32 PreviousStageNumber = INDEX_NONE;
	bool bHasFinishedOrFailedStage = false;

	for (int32 StageIndex = 0; StageIndex < Stages.Num(); ++StageIndex)
	{
		const FProtoQuestStage& Stage = Stages[StageIndex];

		if (Stage.StageNumber <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoQuestValidation", "InvalidStageNumber", "Stage index {0} has an invalid StageNumber. StageNumber must be greater than 0."),
				FText::AsNumber(StageIndex)));
		}

		if (UsedStageNumbers.Contains(Stage.StageNumber))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoQuestValidation", "DuplicateStageNumber", "StageNumber {0} is used more than once."),
				FText::AsNumber(Stage.StageNumber)));
		}
		UsedStageNumbers.Add(Stage.StageNumber);

		if (PreviousStageNumber != INDEX_NONE && Stage.StageNumber <= PreviousStageNumber)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoQuestValidation", "StageNumberOutOfOrder", "StageNumber {0} is not greater than the previous stage number {1}."),
				FText::AsNumber(Stage.StageNumber),
				FText::AsNumber(PreviousStageNumber)));
		}
		PreviousStageNumber = Stage.StageNumber;

		if (Stage.Description.IsEmpty())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoQuestValidation", "MissingStageDescription", "StageNumber {0} has an empty Description."),
				FText::AsNumber(Stage.StageNumber)));
		}

		if (StageIndex > 0 && !Stage.CompletionEventTag.IsValid())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoQuestValidation", "MissingStageCompletionEvent", "StageNumber {0} has no CompletionEventTag. Only the first stage should usually start without an event."),
				FText::AsNumber(Stage.StageNumber)));
		}
		else if (Stage.CompletionEventTag.IsValid())
		{
			if (DoesQuestTagStartWith(Stage.CompletionEventTag, TEXT("Quest.")))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoQuestValidation", "StageUsesQuestTag", "StageNumber {0} uses CompletionEventTag {1}. Objective completion should use Event.* tags, not Quest.* tags."),
					FText::AsNumber(Stage.StageNumber),
					FText::FromString(Stage.CompletionEventTag.ToString())));
			}
			else if (!DoesQuestTagStartWith(Stage.CompletionEventTag, TEXT("Event.")))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoQuestValidation", "StageUsesNonEventTag", "StageNumber {0} uses CompletionEventTag {1}. Objective completion should usually use an Event.* tag."),
					FText::AsNumber(Stage.StageNumber),
					FText::FromString(Stage.CompletionEventTag.ToString())));
			}

			if (QuestType != EProtoQuestType::Tutorial && IsBroadQuestCompletionEventTag(Stage.CompletionEventTag))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoQuestValidation", "BroadStageEventTag", "StageNumber {0} uses broad CompletionEventTag {1}. Authored quest objectives should usually use a specific Event.Quest.* tag."),
					FText::AsNumber(Stage.StageNumber),
					FText::FromString(Stage.CompletionEventTag.ToString())));
			}
		}

		if (Stage.StageResult == EProtoQuestStageResult::QuestFinished || Stage.StageResult == EProtoQuestStageResult::QuestFailed)
		{
			bHasFinishedOrFailedStage = true;
		}
	}

	if (!bHasFinishedOrFailedStage)
	{
		Warnings.Add(NSLOCTEXT("ProtoQuestValidation", "MissingTerminalStage", "Quest has no QuestFinished or QuestFailed stage."));
	}

	return Warnings;
}

FProtoQuestStage UProtoQuestData::GetFirstStage() const
{
	return Stages.IsEmpty() ? FProtoQuestStage() : Stages[0];
}

bool UProtoQuestData::HasValidFirstStage() const
{
	return !Stages.IsEmpty() && Stages[0].StageNumber > 0;
}

const FProtoQuestStage* UProtoQuestData::FindStageByNumber(int32 StageNumber) const
{
	for (const FProtoQuestStage& Stage : Stages)
	{
		if (Stage.StageNumber == StageNumber)
		{
			return &Stage;
		}
	}

	return nullptr;
}

const FProtoQuestStage* UProtoQuestData::FindNextStageAfter(int32 StageNumber) const
{
	for (int32 StageIndex = 0; StageIndex < Stages.Num(); ++StageIndex)
	{
		if (Stages[StageIndex].StageNumber == StageNumber)
		{
			const int32 NextStageIndex = StageIndex + 1;
			return Stages.IsValidIndex(NextStageIndex) ? &Stages[NextStageIndex] : nullptr;
		}
	}

	return nullptr;
}

int32 UProtoQuestData::GetFirstStageNumber() const
{
	return HasValidFirstStage() ? Stages[0].StageNumber : INDEX_NONE;
}
