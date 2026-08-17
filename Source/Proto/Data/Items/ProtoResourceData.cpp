// Sarillo Creative Co.

#include "Data/Items/ProtoResourceData.h"

UProtoResourceData::UProtoResourceData()
{
	ItemCategory = EProtoItemCategory::Resource;
}

TArray<FText> UProtoResourceData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (ResourceItemType == EProtoResourceItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoResourceValidation", "MissingResourceItemType", "ResourceItemType is None."));
	}

	if (ResourceItemType == EProtoResourceItemType::Ammo && AmmoItemType == EProtoAmmoItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoResourceValidation", "MissingAmmoItemType", "AmmoItemType is None for ammo resources."));
	}

	return Warnings;
}
