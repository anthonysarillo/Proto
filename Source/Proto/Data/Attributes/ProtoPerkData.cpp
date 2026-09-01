// Sarillo Creative Co.

#include "Data/Attributes/ProtoPerkData.h"

#include "Data/Items/ProtoItemData.h"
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

	if (GameplayModifierPerRank.CriticalChanceGranted < 0.f || GameplayModifierPerRank.CriticalChanceGranted > 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidCriticalChanceGranted", "CriticalChanceGranted must be between 0 and 1."));
	}

	if (GameplayModifierPerRank.InstantLevelsGrantedOnPurchase < 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidInstantLevelsGranted", "InstantLevelsGrantedOnPurchase cannot be negative."));
	}

	if (GameplayModifierPerRank.ReadyHolsterMontagePlayRateMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidReadyHolsterMultiplier", "ReadyHolsterMontagePlayRateMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.AttackRateMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidAttackRateMultiplier", "AttackRateMultiplier cannot be negative."));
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

	if (GameplayModifierPerRank.CriticalHitDamageMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidCriticalHitDamageMultiplier", "CriticalHitDamageMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.HealthMaxGranted < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidHealthMaxGranted", "HealthMaxGranted cannot be negative."));
	}

	if (GameplayModifierPerRank.ExplosiveAreaOfEffectMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidExplosiveAreaOfEffectMultiplier", "ExplosiveAreaOfEffectMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.FirstAidHealthRestoredMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidFirstAidHealthRestoredMultiplier", "FirstAidHealthRestoredMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.DrugActiveEffectDurationMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidDrugActiveEffectDurationMultiplier", "DrugActiveEffectDurationMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.DrugDependencyChanceMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidDrugDependencyChanceMultiplier", "DrugDependencyChanceMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.WeaponMuscleRequirementReduction < 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidWeaponMuscleRequirementReduction", "WeaponMuscleRequirementReduction cannot be negative."));
	}

	if (GameplayModifierPerRank.SpecializedTalentPicksGranted < 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidSpecializedTalentPicksGranted", "SpecializedTalentPicksGranted cannot be negative."));
	}

	if (GameplayModifierPerRank.SpecializedTalentBonus < 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidSpecializedTalentBonus", "SpecializedTalentBonus cannot be negative."));
	}

	if (GameplayModifierPerRank.LockpickAttemptBonus < 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidLockpickAttemptBonus", "LockpickAttemptBonus cannot be negative."));
	}

	if (GameplayModifierPerRank.StopMovementOnHitSeconds < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidStopMovementOnHitSeconds", "StopMovementOnHitSeconds cannot be negative."));
	}

	if (GameplayModifierPerRank.BlockedTargetDamageMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidBlockedTargetDamageMultiplier", "BlockedTargetDamageMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.SpreadMultiplierWhileAimingOrMoving < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidAimingMovingSpreadMultiplier", "SpreadMultiplierWhileAimingOrMoving cannot be negative."));
	}

	if (GameplayModifierPerRank.LightArmorOrNoArmorMovementSpeedMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidLightArmorMovementMultiplier", "LightArmorOrNoArmorMovementSpeedMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.BackpackMaxGranted < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidBackpackMaxGranted", "BackpackMaxGranted cannot be negative."));
	}

	if (GameplayModifierPerRank.SneakCriticalDamageMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidSneakCriticalDamageMultiplier", "SneakCriticalDamageMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.DamageThresholdGranted < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidDamageThresholdGranted", "DamageThresholdGranted cannot be negative."));
	}

	if (GameplayModifierPerRank.DamageResistanceGranted < 0.f || GameplayModifierPerRank.DamageResistanceGranted > 0.8f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidDamageResistanceGranted", "DamageResistanceGranted must be between 0 and 0.8."));
	}

	if (GameplayModifierPerRank.DamageThresholdBonusAgainstWeaponTypes < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidConditionalDamageThresholdGranted", "DamageThresholdBonusAgainstWeaponTypes cannot be negative."));
	}

	if (GameplayModifierPerRank.LowHealthThresholdPercent < 0.f || GameplayModifierPerRank.LowHealthThresholdPercent > 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidLowHealthThresholdPercent", "LowHealthThresholdPercent must be between 0 and 1."));
	}

	if (GameplayModifierPerRank.LowHealthDamageThresholdGranted < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidLowHealthDamageThresholdGranted", "LowHealthDamageThresholdGranted cannot be negative."));
	}

	for (int32 Index = 0; Index < GameplayModifierPerRank.LowHealthHumanOverrides.Num(); ++Index)
	{
		if (GameplayModifierPerRank.LowHealthHumanOverrides[Index].MinimumEffectiveValue < 1)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "InvalidLowHealthHumanOverride", "LowHealthHumanOverrides[{0}] must be at least 1."),
				FText::AsNumber(Index)));
		}
	}

	if (GameplayModifierPerRank.CurrencyLootMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidCurrencyLootMultiplier", "CurrencyLootMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.CurrencyLootChanceMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidCurrencyLootChanceMultiplier", "CurrencyLootChanceMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.AmmoLootQuantityMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidAmmoLootQuantityMultiplier", "AmmoLootQuantityMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.AmmoLootChanceMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidAmmoLootChanceMultiplier", "AmmoLootChanceMultiplier cannot be negative."));
	}

	if (GameplayModifierPerRank.ConversationIntimidationFleeSeconds < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoPerkData", "InvalidConversationIntimidationFleeSeconds", "ConversationIntimidationFleeSeconds cannot be negative."));
	}

	for (int32 Index = 0; Index < GameplayModifierPerRank.ItemsGrantedOnPurchase.Num(); ++Index)
	{
		if (!IsValid(GameplayModifierPerRank.ItemsGrantedOnPurchase[Index].Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "MissingGrantedItem", "ItemsGrantedOnPurchase[{0}] is not set."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < HumanRequirements.Num(); ++Index)
	{
		const FProtoPerkHumanRequirement& HumanRequirement = HumanRequirements[Index];
		if (HumanRequirement.bRequiresHumanAttribute && HumanRequirement.RequiredValue < 1)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "InvalidHumanRequirement", "HumanRequirements[{0}] must be at least 1 when enabled."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < TalentRequirements.Num(); ++Index)
	{
		const FProtoPerkTalentRequirement& TalentRequirement = TalentRequirements[Index];
		if (TalentRequirement.RequiredValue > 0 && !IsValid(TalentRequirement.TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoPerkData", "MissingTalentRequirementData", "TalentRequirements[{0}] has a required value but no TalentData."),
				FText::AsNumber(Index)));
		}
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
