// Sarillo Creative Co.

#include "Conversation/ProtoConversationData.h"

#include "Data/Events/ProtoEventData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Quests/ProtoQuestData.h"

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

		if (Topic.QuestAction != EProtoConversationQuestAction::None)
		{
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
