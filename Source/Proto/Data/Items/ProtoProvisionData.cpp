// Sarillo Creative Co.

#include "Data/Items/ProtoProvisionData.h"

UProtoProvisionData::UProtoProvisionData()
{
	ItemCategory = EProtoItemCategory::Provision;
}

TArray<FText> UProtoProvisionData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (ProvisionItemType == EProtoProvisionItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MissingProvisionItemType", "ProvisionItemType is None."));
	}

	if (HealthRestore <= 0.f
		&& FMath::IsNearlyZero(HungerDelta)
		&& FMath::IsNearlyZero(ThirstDelta)
		&& FMath::IsNearlyZero(ExhaustionDelta))
	{
		Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MissingUseEffect", "Provision has no immediate use effect."));
	}

	return Warnings;
}
