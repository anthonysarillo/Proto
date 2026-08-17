// Sarillo Creative Co.

#include "Data/Items/ProtoCollectibleData.h"

UProtoCollectibleData::UProtoCollectibleData()
{
	ItemCategory = EProtoItemCategory::Collectible;
}

TArray<FText> UProtoCollectibleData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (CollectibleItemType == EProtoCollectibleItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoCollectibleValidation", "MissingCollectibleItemType", "CollectibleItemType is None."));
	}

	return Warnings;
}
