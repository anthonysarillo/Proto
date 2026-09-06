// Sarillo Creative Co.

#include "Data/Items/ProtoCollectibleData.h"

#include "Data/Crafting/ProtoCraftingSpecData.h"
#include "World/Readables/ProtoReadableActor.h"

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

	if (IsReadable() && !ReadableActorClass)
	{
		Warnings.Add(NSLOCTEXT("ProtoCollectibleValidation", "MissingReadableActorClass", "Readable collectible has no ReadableActorClass."));
	}

	if ((CollectibleItemType == EProtoCollectibleItemType::Key
			|| CollectibleItemType == EProtoCollectibleItemType::QuestItem)
		&& bCanDrop)
	{
		Warnings.Add(NSLOCTEXT("ProtoCollectibleValidation", "KeyOrQuestItemCanDrop", "Keys and quest items should usually have bCanDrop disabled."));
	}

	if (CollectibleItemType == EProtoCollectibleItemType::Spec && !IsValid(CraftingSpecData.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoCollectibleValidation", "MissingCraftingSpecData", "Spec collectible has no CraftingSpecData."));
	}

	return Warnings;
}

bool UProtoCollectibleData::IsReadable() const
{
	return CollectibleItemType == EProtoCollectibleItemType::Note
		|| CollectibleItemType == EProtoCollectibleItemType::Audio
		|| CollectibleItemType == EProtoCollectibleItemType::Disc;
}

bool UProtoCollectibleData::IsKey() const
{
	return CollectibleItemType == EProtoCollectibleItemType::Key;
}

bool UProtoCollectibleData::IsQuestItem() const
{
	return CollectibleItemType == EProtoCollectibleItemType::QuestItem;
}
