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

	return Warnings;
}
