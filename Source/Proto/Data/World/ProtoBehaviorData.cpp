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

	return Warnings;
}
