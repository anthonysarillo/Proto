// Sarillo Creative Co.

#include "Data/Attributes/ProtoChallengeData.h"

int32 UProtoChallengeData::GetTargetAmount() const
{
	switch (ChallengeType)
	{
	case EProtoChallengeType::Kill:
		return FMath::Max(1, KillRules.AmountToKill);
	case EProtoChallengeType::Damage:
		return FMath::Max(1, DamageRules.AmountOfDamageType);
	case EProtoChallengeType::Other:
	default:
		return FMath::Max(1, OtherRules.AmountToDo);
	}
}

TArray<FText> UProtoChallengeData::ValidateData() const
{
	TArray<FText> Warnings;

	if (ChallengeId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoChallengeData", "MissingChallengeId", "ChallengeId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoChallengeData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!bRecurring && MaxRanks < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoChallengeData", "InvalidMaxRanks", "MaxRanks must be at least 1 when the challenge is not recurring."));
	}

	if (GetTargetAmount() < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoChallengeData", "InvalidTargetAmount", "Target amount must be at least 1."));
	}

	return Warnings;
}
