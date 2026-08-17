// Sarillo Creative Co.

#include "Data/Items/ProtoArmorData.h"

UProtoArmorData::UProtoArmorData()
{
	ItemCategory = EProtoItemCategory::Armor;
}

TArray<FText> UProtoArmorData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (ArmorSlot == EProtoArmorSlot::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingArmorSlot", "ArmorSlot is None."));
	}

	if ((ArmorSlot == EProtoArmorSlot::Body || ArmorSlot == EProtoArmorSlot::FullBody) && BodyArmorType == EProtoBodyArmorType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingBodyArmorType", "BodyArmorType is None for body/full body armor."));
	}

	if (ArmorSlot == EProtoArmorSlot::Headwear && HeadwearType == EProtoHeadwearType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingHeadwearType", "HeadwearType is None for headwear."));
	}

	return Warnings;
}
