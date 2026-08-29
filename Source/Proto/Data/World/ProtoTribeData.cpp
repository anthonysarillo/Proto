// Sarillo Creative Co.

#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoTribeData::ValidateData() const
{
	TArray<FText> Warnings;

	if (TribeId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "MissingTribeId", "TribeId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!TribeTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "MissingTribeTag", "TribeTag is not set."));
	}

	if (LovedVendorPriceMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "InvalidLovedVendorPriceMultiplier", "LovedVendorPriceMultiplier must be greater than 0."));
	}

	if (LikedVendorPriceMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "InvalidLikedVendorPriceMultiplier", "LikedVendorPriceMultiplier must be greater than 0."));
	}

	if (NeutralVendorPriceMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "InvalidNeutralVendorPriceMultiplier", "NeutralVendorPriceMultiplier must be greater than 0."));
	}

	if (DislikedVendorPriceMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "InvalidDislikedVendorPriceMultiplier", "DislikedVendorPriceMultiplier must be greater than 0."));
	}

	if (HatedVendorPriceMultiplier <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "InvalidHatedVendorPriceMultiplier", "HatedVendorPriceMultiplier must be greater than 0."));
	}

	for (const TObjectPtr<UProtoTribeData>& AlliedTribe : AlliedTribes)
	{
		const UProtoTribeData* AlliedTribeData = AlliedTribe.Get();
		if (!IsValid(AlliedTribeData))
		{
			Warnings.Add(NSLOCTEXT("ProtoTribeData", "NullAlliedTribe", "AlliedTribes contains an empty entry."));
		}
		else if (AlliedTribeData == this)
		{
			Warnings.Add(NSLOCTEXT("ProtoTribeData", "SelfAlliedTribe", "AlliedTribes should not contain this tribe."));
		}
	}

	for (const TObjectPtr<UProtoTribeData>& HostileTribe : HostileTribes)
	{
		const UProtoTribeData* HostileTribeData = HostileTribe.Get();
		if (!IsValid(HostileTribeData))
		{
			Warnings.Add(NSLOCTEXT("ProtoTribeData", "NullHostileTribe", "HostileTribes contains an empty entry."));
		}
		else if (HostileTribeData == this)
		{
			Warnings.Add(NSLOCTEXT("ProtoTribeData", "SelfHostileTribe", "HostileTribes should not contain this tribe."));
		}
	}

	return Warnings;
}
