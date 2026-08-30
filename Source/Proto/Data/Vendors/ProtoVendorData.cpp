// Sarillo Creative Co.

#include "Data/Vendors/ProtoVendorData.h"

#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoVendorData::ValidateData() const
{
	TArray<FText> Warnings;

	if (VendorId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "MissingVendorId", "VendorId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (IsValid(TribeData.Get()) && !TribeData->TribeTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "VendorTribeMissingTag", "TribeData is set but has no TribeTag."));
	}

	if (bUseTradeTalentPricing)
	{
		if (!IsValid(TradeTalent.Get()))
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "MissingTradeTalent", "bUseTradeTalentPricing is true but TradeTalent is not set."));
		}

		if (BuyPercentAtTradeZero < BuyPercentAtTradeMax)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidBuyTradeRange", "BuyPercentAtTradeZero should be greater than or equal to BuyPercentAtTradeMax."));
		}

		if (SellPercentAtTradeZero > SellPercentAtTradeMax)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidSellTradeRange", "SellPercentAtTradeZero should be less than or equal to SellPercentAtTradeMax."));
		}
	}

	if (bUseRespectPricing)
	{
		if (UtmostRespectBuyPriceMultiplier <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidUtmostRespectBuyPriceMultiplier", "UtmostRespectBuyPriceMultiplier must be greater than 0."));
		}

		if (HighRespectBuyPriceMultiplier <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidHighRespectBuyPriceMultiplier", "HighRespectBuyPriceMultiplier must be greater than 0."));
		}

		if (NeutralRespectBuyPriceMultiplier <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidNeutralRespectBuyPriceMultiplier", "NeutralRespectBuyPriceMultiplier must be greater than 0."));
		}

		if (LowRespectBuyPriceMultiplier <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidLowRespectBuyPriceMultiplier", "LowRespectBuyPriceMultiplier must be greater than 0."));
		}

		if (EvilRespectBuyPriceMultiplier <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidEvilRespectBuyPriceMultiplier", "EvilRespectBuyPriceMultiplier must be greater than 0."));
		}
	}

	if (bCanRestock && RestockIntervalSeconds <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoVendorValidation", "InvalidRestockInterval", "bCanRestock is true but RestockIntervalSeconds is 0."));
	}

	for (int32 EntryIndex = 0; EntryIndex < StartingInventory.Num(); ++EntryIndex)
	{
		const FProtoVendorInventoryEntry& Entry = StartingInventory[EntryIndex];
		if (!IsValid(Entry.ItemData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "MissingStartingInventoryItem", "StartingInventory index {0} has no ItemData."),
				FText::AsNumber(EntryIndex)));
		}

		if (Entry.Quantity <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "InvalidStartingInventoryQuantity", "StartingInventory index {0} has Quantity <= 0."),
				FText::AsNumber(EntryIndex)));
		}
	}

	for (int32 LootTableIndex = 0; LootTableIndex < StartingLootTables.Num(); ++LootTableIndex)
	{
		if (!IsValid(StartingLootTables[LootTableIndex].Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "MissingStartingLootTable", "StartingLootTables index {0} has no LootTableData."),
				FText::AsNumber(LootTableIndex)));
		}
	}

	for (int32 EntryIndex = 0; EntryIndex < RestockInventory.Num(); ++EntryIndex)
	{
		const FProtoVendorInventoryEntry& Entry = RestockInventory[EntryIndex];
		if (!IsValid(Entry.ItemData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "MissingRestockInventoryItem", "RestockInventory index {0} has no ItemData."),
				FText::AsNumber(EntryIndex)));
		}

		if (Entry.Quantity <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "InvalidRestockInventoryQuantity", "RestockInventory index {0} has Quantity <= 0."),
				FText::AsNumber(EntryIndex)));
		}
	}

	for (int32 LootTableIndex = 0; LootTableIndex < RestockLootTables.Num(); ++LootTableIndex)
	{
		if (!IsValid(RestockLootTables[LootTableIndex].Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoVendorValidation", "MissingRestockLootTable", "RestockLootTables index {0} has no LootTableData."),
				FText::AsNumber(LootTableIndex)));
		}
	}

	return Warnings;
}
