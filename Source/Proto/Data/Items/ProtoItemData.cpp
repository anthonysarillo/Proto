// Sarillo Creative Co.

#include "Data/Items/ProtoItemData.h"

TArray<FText> UProtoItemData::ValidateData() const
{
	TArray<FText> Warnings;

	if (ItemId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoItemValidation", "MissingItemId", "ItemId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoItemValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (ItemCategory == EProtoItemCategory::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoItemValidation", "MissingItemCategory", "ItemCategory is None."));
	}

	if (!IsValid(WorldMesh))
	{
		Warnings.Add(NSLOCTEXT("ProtoItemValidation", "MissingWorldMesh", "WorldMesh is missing."));
	}

	return Warnings;
}

FText UProtoItemData::MakeContactDetailText() const
{
	return FText::Format(
		NSLOCTEXT("ProtoItem", "ItemContactDetailFormat", "WG {0}   VAL {1}"),
		FText::AsNumber(Weight),
		FText::AsNumber(Value));
}
