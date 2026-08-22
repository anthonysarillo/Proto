// Sarillo Creative Co.

#include "Data/Attributes/ProtoPerkData.h"

#include "Data/Attributes/ProtoTalentData.h"

TArray<FText> UProtoPerkData::ValidateData() const
{
	TArray<FText> Warnings;

	if (PerkId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "MissingPerkId", "PerkId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (RequiredPlayerLevel < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidRequiredPlayerLevel", "RequiredPlayerLevel must be at least 1."));
	}

	if (MaxRanks < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidMaxRanks", "MaxRanks must be at least 1."));
	}

	if (HumanRequirement.bRequiresHumanAttribute && HumanRequirement.RequiredValue < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidHumanRequirement", "Human requirement must be at least 1 when enabled."));
	}

	if (TalentRequirement.RequiredValue > 0 && !IsValid(TalentRequirement.TalentData))
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "MissingTalentRequirementData", "Talent requirement has a required value but no TalentData."));
	}

	return Warnings;
}
