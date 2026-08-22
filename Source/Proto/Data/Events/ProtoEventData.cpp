// Sarillo Creative Co.

#include "Data/Events/ProtoEventData.h"

#include "Data/Attributes/ProtoPerkData.h"
#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoEventData::ValidateData() const
{
	TArray<FText> Warnings;

	if (EventId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "MissingEventId", "EventId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "MissingDisplayName", "DisplayName is empty."));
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
		&& Reward.ExperienceGained == 0
		&& !IsValid(Reward.PerkGiven.Get())
		&& ChallengeReports.Num() == 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoEventData", "NoConsequences", "Event has no RespectDelta, HonorDeltas, Reward, or ChallengeReports."));
	}

	return Warnings;
}
