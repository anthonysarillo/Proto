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

	if ((CollectibleItemType == EProtoCollectibleItemType::Note
			|| CollectibleItemType == EProtoCollectibleItemType::Audio
			|| CollectibleItemType == EProtoCollectibleItemType::Disc)
		&& ReadableBody.IsEmpty()
		&& !IsValid(AudioLogSound.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoCollectibleValidation", "MissingReadableContent", "Readable collectible has no ReadableBody or AudioLogSound."));
	}

	return Warnings;
}

bool UProtoCollectibleData::IsReadable() const
{
	return CollectibleItemType == EProtoCollectibleItemType::Note
		|| CollectibleItemType == EProtoCollectibleItemType::Audio
		|| CollectibleItemType == EProtoCollectibleItemType::Disc;
}
