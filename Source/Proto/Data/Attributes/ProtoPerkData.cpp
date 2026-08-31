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

	if (GameplayModifierPerRank.ReloadTimeMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidReloadTimeMultiplier", "ReloadTimeMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.ThrowableExplosiveVelocityMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidThrowableVelocityMultiplier", "ThrowableExplosiveVelocityMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.ThrowableExplosiveRangeMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidThrowableRangeMultiplier", "ThrowableExplosiveRangeMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.CriticalDamageAgainstCreaturesMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidCreatureCriticalMultiplier", "CriticalDamageAgainstCreaturesMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.SpreadMultiplierWhileAimingOrMoving < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidAimingMovingSpreadMultiplier", "SpreadMultiplierWhileAimingOrMoving cannot be negative."));
	}

	if (GameplayModifierPerRank.LightArmorOrNoArmorMovementSpeedMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidLightArmorMovementMultiplier", "LightArmorOrNoArmorMovementSpeedMultiplier cannot be negative."));
	}

	if (HumanRequirement.bRequiresHumanAttribute && HumanRequirement.RequiredValue < 1)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidHumanRequirement", "Human requirement must be at least 1 when enabled."));
	}

	if (TalentRequirement.RequiredValue > 0 && !IsValid(TalentRequirement.TalentData))
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "MissingTalentRequirementData", "Talent requirement has a required value but no TalentData."));
	}

	for (int32 Index = 0; Index < HumanModifiersPerRank.Num(); ++Index)
	{
		if (HumanModifiersPerRank[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "EmptyHumanModifier", "HumanModifiersPerRank[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < TalentModifiersPerRank.Num(); ++Index)
	{
		if (!IsValid(TalentModifiersPerRank[Index].TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "MissingTalentModifierData", "TalentModifiersPerRank[{0}] has no TalentData."),
				FText::AsNumber(Index)));
		}

		if (TalentModifiersPerRank[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "EmptyTalentModifier", "TalentModifiersPerRank[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < GameplayEffectsPerRank.Num(); ++Index)
	{
		if (!GameplayEffectsPerRank[Index])
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "MissingGameplayEffect", "GameplayEffectsPerRank[{0}] is not set."),
				FText::AsNumber(Index)));
		}
	}

	return Warnings;
}
