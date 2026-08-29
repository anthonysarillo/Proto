// Sarillo Creative Co.

#include "Data/Events/ProtoEventData.h"

#include "Data/Attributes/ProtoPerkData.h"
#include "Data/World/ProtoTribeData.h"

namespace
{
bool DoesEventTagStartWith(const FGameplayTag& Tag, const TCHAR* Prefix)
{
	return Tag.IsValid() && Tag.ToString().StartsWith(Prefix);
}
}

TArray<FText> UProtoEventData::ValidateData() const
{
	TArray<FText> Warnings;

	if (EventId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "MissingEventId", "EventId is not set."));
	}

	if (!EventTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "MissingEventTag", "EventTag is not set. Quests cannot advance from this event without an EventTag."));
	}
	else if (!DoesEventTagStartWith(EventTag, TEXT("Event.")))
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoEventData", "EventTagWrongRoot", "EventTag {0} should usually start with Event."),
			FText::FromString(EventTag.ToString())));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!bRecordOnlyOnce
		&& (RespectDelta != 0 || !HonorDeltas.IsEmpty() || Reward.HasAnyReward()))
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "RepeatableConsequences", "Event has consequences and is repeatable. This is valid for repeatable actions, but unique quest/conversation/device rewards should usually enable bRecordOnlyOnce."));
	}

	for (int32 Index = 0; Index < HonorDeltas.Num(); ++Index)
	{
		const FProtoEventHonorDelta& HonorDelta = HonorDeltas[Index];
		if (!IsValid(HonorDelta.TribeData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoEventData", "MissingHonorTribe", "HonorDeltas[{0}] has no TribeData."),
				FText::AsNumber(Index)));
		}

		if (HonorDelta.HonorDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoEventData", "ZeroHonorDelta", "HonorDeltas[{0}] has a zero HonorDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < ChallengeReports.Num(); ++Index)
	{
		const FProtoEventChallengeReport& ChallengeReport = ChallengeReports[Index];
		if (ChallengeReport.Requirement.IsNone())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoEventData", "MissingChallengeRequirement", "ChallengeReports[{0}] has no Requirement."),
				FText::AsNumber(Index)));
		}

		if (ChallengeReport.Amount < 1)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoEventData", "InvalidChallengeAmount", "ChallengeReports[{0}] Amount must be at least 1."),
				FText::AsNumber(Index)));
		}
	}

	if (RespectDelta == 0
		&& HonorDeltas.Num() == 0
		&& !Reward.HasAnyReward()
		&& ChallengeReports.Num() == 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "NoConsequences", "Event has no RespectDelta, HonorDeltas, Reward, or ChallengeReports."));
	}

	return Warnings;
}
