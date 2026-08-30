// Sarillo Creative Co.

#include "Data/World/ProtoBehaviorData.h"

TArray<FText> UProtoBehaviorData::ValidateData() const
{
	TArray<FText> Warnings;

	if (BehaviorId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "MissingBehaviorId", "BehaviorId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (Role == EProtoActorRole::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "MissingRole", "Role is None."));
	}

	if (MaximumCombatDistance > 0.f && PreferredCombatDistance > MaximumCombatDistance)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "PreferredDistanceTooHigh", "PreferredCombatDistance is greater than MaximumCombatDistance."));
	}

	if (MinimumCombatDistance > 0.f && MaximumCombatDistance > 0.f && MinimumCombatDistance > MaximumCombatDistance)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "MinimumDistanceTooHigh", "MinimumCombatDistance is greater than MaximumCombatDistance."));
	}

	if (bCanWarn && WarningDistance <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidWarningDistance", "CanWarn is enabled but WarningDistance is 0."));
	}

	if (bCanAlertAllies && AllyAlertRadius <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidAllyAlertRadius", "CanAlertAllies is enabled but AllyAlertRadius is 0."));
	}

	if (LoseSightMemoryTime < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidLoseSightMemoryTime", "LoseSightMemoryTime cannot be negative."));
	}

	if (SearchDuration < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidSearchDuration", "SearchDuration cannot be negative."));
	}

	if (LineOfSightTraceHeight < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidLineOfSightTraceHeight", "LineOfSightTraceHeight cannot be negative."));
	}

	if (StealthedDetectionRadiusMultiplier < 0.f || StealthedDetectionRadiusMultiplier > 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidStealthedDetectionRadiusMultiplier", "StealthedDetectionRadiusMultiplier must be between 0 and 1."));
	}

	if (StealthTalentDetectionRadiusReductionPerPoint < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidStealthTalentDetectionRadiusReductionPerPoint", "StealthTalentDetectionRadiusReductionPerPoint cannot be negative."));
	}

	if (MinimumStealthedDetectionRadius < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidMinimumStealthedDetectionRadius", "MinimumStealthedDetectionRadius cannot be negative."));
	}

	if (StealthedDetectionHalfAngleDegrees < 0.f || StealthedDetectionHalfAngleDegrees > 180.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidStealthedDetectionHalfAngleDegrees", "StealthedDetectionHalfAngleDegrees must be between 0 and 180."));
	}

	if (AttackRateMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidAttackRateMultiplier", "AttackRateMultiplier must be greater than 0."));
	}

	if (RangedAccuracy < 0.f || RangedAccuracy > 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidRangedAccuracy", "RangedAccuracy must be between 0 and 1."));
	}

	if (MeleeAccuracy < 0.f || MeleeAccuracy > 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidMeleeAccuracy", "MeleeAccuracy must be between 0 and 1."));
	}

	if (CombatRepositionInterval < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidCombatRepositionInterval", "CombatRepositionInterval cannot be negative."));
	}

	if (RangedBackpedalDistance < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidRangedBackpedalDistance", "RangedBackpedalDistance cannot be negative."));
	}

	if (RangedRepositionAcceptanceRadius < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoBehaviorData", "InvalidRangedRepositionAcceptanceRadius", "RangedRepositionAcceptanceRadius cannot be negative."));
	}

	return Warnings;
}
