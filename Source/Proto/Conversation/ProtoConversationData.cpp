// Sarillo Creative Co.

#include "Conversation/ProtoConversationData.h"

#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Quests/ProtoQuestData.h"
#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoConversationData::ValidateData() const
{
	TArray<FText> Warnings;

	if (ConversationId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoConversationValidation", "MissingConversationId", "ConversationId is None."));
	}

	if (Topics.Num() <= 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoConversationValidation", "MissingTopics", "Conversation has no topics."));
		return Warnings;
	}

	bool bHasStartTopic = false;
	TSet<FName> TopicIds;
	for (const FProtoConversationTopic& Topic : Topics)
	{
		if (Topic.TopicId == NAME_None)
		{
			Warnings.Add(NSLOCTEXT("ProtoConversationValidation", "MissingTopicId", "A conversation topic has no TopicId."));
			continue;
		}

		if (TopicIds.Contains(Topic.TopicId))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "DuplicateTopicId", "Duplicate conversation TopicId: {0}."),
				FText::FromName(Topic.TopicId)));
		}
		TopicIds.Add(Topic.TopicId);

		bHasStartTopic |= Topic.bStartsConversation;
		if (Topic.SpeakerResponseText.IsEmpty())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingSpeakerText", "Topic {0} has no speaker response text."),
				FText::FromName(Topic.TopicId)));
		}

		if (Topic.bRequiresHumanCheck && Topic.RequiredHumanValue <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "InvalidHumanCheck", "Topic {0} has a Human check with no required value."),
				FText::FromName(Topic.TopicId)));
		}

		for (int32 CheckIndex = 0; CheckIndex < Topic.HumanChecks.Num(); ++CheckIndex)
		{
			if (Topic.HumanChecks[CheckIndex].RequiredValue < 1)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "InvalidHumanCheckArrayValue", "Topic {0} HumanChecks[{1}] requires a value of at least 1."),
					FText::FromName(Topic.TopicId),
					FText::AsNumber(CheckIndex)));
			}
		}

		if (Topic.bRequiresTalentCheck)
		{
			if (!IsValid(Topic.RequiredTalent))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "MissingTalentCheckData", "Topic {0} has a Talent check with no RequiredTalent."),
					FText::FromName(Topic.TopicId)));
			}

			if (Topic.RequiredTalentValue <= 0)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "InvalidTalentCheckValue", "Topic {0} has a Talent check with no required value."),
					FText::FromName(Topic.TopicId)));
			}
		}

		for (int32 CheckIndex = 0; CheckIndex < Topic.TalentChecks.Num(); ++CheckIndex)
		{
			const FProtoTalentCheck& TalentCheck = Topic.TalentChecks[CheckIndex];
			if (!IsValid(TalentCheck.TalentData))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "MissingTalentCheckArrayData", "Topic {0} TalentChecks[{1}] has no TalentData."),
					FText::FromName(Topic.TopicId),
					FText::AsNumber(CheckIndex)));
			}

			if (TalentCheck.RequiredValue < 1)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "InvalidTalentCheckArrayValue", "Topic {0} TalentChecks[{1}] requires a value of at least 1."),
					FText::FromName(Topic.TopicId),
					FText::AsNumber(CheckIndex)));
			}
		}

		if (Topic.QuestAction != EProtoConversationQuestAction::None)
		{
			if (IsValid(Topic.EventToRecord))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "EventAndQuestAction", "Topic {0} records an event and also has a QuestAction. Prefer recording an event and letting active quests advance from that event tag unless this is a special case."),
					FText::FromName(Topic.TopicId)));
			}

			if (Topic.QuestAction != EProtoConversationQuestAction::AdvanceByEvent && !IsValid(Topic.QuestData))
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "MissingQuestActionData", "Topic {0} has a QuestAction with no QuestData."),
					FText::FromName(Topic.TopicId)));
			}

			if (Topic.QuestAction == EProtoConversationQuestAction::AdvanceByEvent && !Topic.QuestEventTag.IsValid())
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "MissingQuestEventTag", "Topic {0} advances a quest by event but has no QuestEventTag."),
					FText::FromName(Topic.TopicId)));
			}
		}

		if (Topic.ServiceAction != EProtoConversationServiceAction::None)
		{
			if (Topic.bOpensVendor)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "ServiceAndVendorAction", "Topic {0} opens a vendor and also runs a service. Split those into separate responses unless this is intentional."),
					FText::FromName(Topic.TopicId)));
			}

			if (Topic.RewardBundle.bFullyHealPlayer)
			{
				Warnings.Add(FText::Format(
					NSLOCTEXT("ProtoConversationValidation", "ServiceAndFullHealReward", "Topic {0} runs a service and also fully heals through RewardBundle. Use ServiceAction for doctor-style healing."),
					FText::FromName(Topic.TopicId)));
			}
		}

		if (Topic.Conditions.bRequiresQuestStatus && !IsValid(Topic.Conditions.RequiredQuest))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingConditionQuest", "Topic {0} has a quest condition with no RequiredQuest."),
				FText::FromName(Topic.TopicId)));
		}

		if (Topic.Conditions.bRequiresRecordedEvent && !IsValid(Topic.Conditions.RequiredRecordedEvent))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingConditionRecordedEvent", "Topic {0} requires a recorded event but has no RequiredRecordedEvent."),
				FText::FromName(Topic.TopicId)));
		}

		if (Topic.Conditions.bRequiresEventNotRecorded && !IsValid(Topic.Conditions.RequiredUnrecordedEvent))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingConditionUnrecordedEvent", "Topic {0} requires an unrecorded event but has no RequiredUnrecordedEvent."),
				FText::FromName(Topic.TopicId)));
		}

		if (Topic.Conditions.bRequiresHonorRange && !IsValid(Topic.Conditions.RequiredHonorTribe))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingConditionHonorTribe", "Topic {0} has an honor condition with no RequiredHonorTribe."),
				FText::FromName(Topic.TopicId)));
		}

		if (Topic.Conditions.bRequiresItem && !IsValid(Topic.Conditions.RequiredItem))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoConversationValidation", "MissingConditionItem", "Topic {0} has an item condition with no RequiredItem."),
				FText::FromName(Topic.TopicId)));
		}
	}

	if (!bHasStartTopic)
	{
		Warnings.Add(NSLOCTEXT("ProtoConversationValidation", "MissingStartTopic", "Conversation has no starting topic."));
	}

	return Warnings;
}

FProtoConversationTopic UProtoConversationData::GetStartingTopic() const
{
	for (const FProtoConversationTopic& Topic : Topics)
	{
		if (Topic.bStartsConversation)
		{
			return Topic;
		}
	}

	return Topics.Num() > 0 ? Topics[0] : FProtoConversationTopic();
}

bool UProtoConversationData::FindTopic(FName TopicId, FProtoConversationTopic& OutTopic) const
{
	for (const FProtoConversationTopic& Topic : Topics)
	{
		if (Topic.TopicId == TopicId)
		{
			OutTopic = Topic;
			return true;
		}
	}

	return false;
}

TArray<FProtoConversationTopic> UProtoConversationData::GetResponsesForTopic(FName ParentTopicId) const
{
	TArray<FProtoConversationTopic> Responses;
	for (const FProtoConversationTopic& Topic : Topics)
	{
		if (Topic.ParentTopicId == ParentTopicId && !Topic.TopicText.IsEmpty())
		{
			Responses.Add(Topic);
		}
	}

	Responses.Sort([](const FProtoConversationTopic& Left, const FProtoConversationTopic& Right)
	{
		return Left.RowNumber < Right.RowNumber;
	});

	return Responses;
}
