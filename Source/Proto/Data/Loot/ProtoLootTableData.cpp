// Sarillo Creative Co.

#include "Data/Loot/ProtoLootTableData.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"

TArray<FText> UProtoLootTableData::ValidateData() const
{
	TArray<FText> Warnings;

	if (LootTableId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoLootTableData", "MissingLootTableId", "LootTableId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoLootTableData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (CurrencyChance > 0.f && MaxCurrency < MinCurrency)
	{
		Warnings.Add(NSLOCTEXT("ProtoLootTableData", "InvalidCurrencyRange", "MaxCurrency must be greater than or equal to MinCurrency."));
	}

	for (int32 ItemIndex = 0; ItemIndex < Items.Num(); ++ItemIndex)
	{
		const FProtoLootTableItem& LootItem = Items[ItemIndex];
		if (!IsValid(LootItem.ItemData.Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoLootTableData", "MissingItemData", "Items[{0}] has no ItemData."),
				FText::AsNumber(ItemIndex)));
		}

		if (LootItem.MaxQuantity < LootItem.MinQuantity)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoLootTableData", "InvalidQuantityRange", "Items[{0}] has MaxQuantity lower than MinQuantity."),
				FText::AsNumber(ItemIndex)));
		}

		if (LootItem.MaxPlayerLevel > 0 && LootItem.MaxPlayerLevel < LootItem.MinPlayerLevel)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoLootTableData", "InvalidLevelRange", "Items[{0}] has MaxPlayerLevel lower than MinPlayerLevel."),
				FText::AsNumber(ItemIndex)));
		}

		if (LootItem.bOverrideCondition && LootItem.MaxConditionPercent < LootItem.MinConditionPercent)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoLootTableData", "InvalidConditionRange", "Items[{0}] has MaxConditionPercent lower than MinConditionPercent."),
				FText::AsNumber(ItemIndex)));
		}
	}

	return Warnings;
}

void UProtoLootTableData::AddGeneratedLootToInventory(UProtoInventoryComponent* InventoryComponent, int32 PlayerLevel) const
{
	AddRollResultToInventory(InventoryComponent, RollLootTable(PlayerLevel));
}

FProtoLootRollResult UProtoLootTableData::RollLootTable(int32 PlayerLevel) const
{
	FProtoLootRollResult LootResult;

	if (CurrencyChance > 0.f && MaxCurrency > 0 && FMath::FRand() <= CurrencyChance)
	{
		const int32 CurrencyToAdd = FMath::RandRange(FMath::Max(0, MinCurrency), FMath::Max(MinCurrency, MaxCurrency));
		if (CurrencyToAdd > 0)
		{
			LootResult.Currency = CurrencyToAdd;
		}
	}

	for (const FProtoLootTableItem& LootItem : Items)
	{
		if (!IsValid(LootItem.ItemData.Get())
			|| !IsLevelAllowed(LootItem, PlayerLevel)
			|| FMath::FRand() > LootItem.Chance)
		{
			continue;
		}

		FProtoLootRollEntry RollEntry;
		RollEntry.ItemData = LootItem.ItemData.Get();
		RollEntry.Quantity = ResolveQuantity(LootItem);
		RollEntry.Condition = ResolveCondition(LootItem);
		LootResult.Items.Add(RollEntry);
	}

	return LootResult;
}

bool UProtoLootTableData::AddRollResultToInventory(UProtoInventoryComponent* InventoryComponent, const FProtoLootRollResult& LootResult)
{
	if (!IsValid(InventoryComponent))
	{
		return false;
	}

	bool bAddedAnyLoot = false;
	if (LootResult.Currency > 0)
	{
		bAddedAnyLoot |= InventoryComponent->AddCurrency(LootResult.Currency);
	}

	for (const FProtoLootRollEntry& RollEntry : LootResult.Items)
	{
		if (!IsValid(RollEntry.ItemData.Get()) || RollEntry.Quantity <= 0)
		{
			continue;
		}

		bAddedAnyLoot |= InventoryComponent->AddItemWithInstanceData(
			RollEntry.ItemData.Get(),
			RollEntry.Quantity,
			INDEX_NONE,
			RollEntry.Condition);
	}

	return bAddedAnyLoot;
}

bool UProtoLootTableData::AddLootTablesToInventory(UProtoInventoryComponent* InventoryComponent, const TArray<UProtoLootTableData*>& LootTables, int32 PlayerLevel)
{
	if (!IsValid(InventoryComponent))
	{
		return false;
	}

	bool bAddedAnyLoot = false;
	for (const UProtoLootTableData* LootTable : LootTables)
	{
		if (IsValid(LootTable))
		{
			bAddedAnyLoot |= AddRollResultToInventory(InventoryComponent, LootTable->RollLootTable(PlayerLevel));
		}
	}

	return bAddedAnyLoot;
}

float UProtoLootTableData::GetItemMaxCondition(const UProtoItemData* ItemData)
{
	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData))
	{
		return WeaponData->MaxCondition;
	}

	if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(ItemData))
	{
		return ArmorData->MaxCondition;
	}

	return 0.f;
}

int32 UProtoLootTableData::ResolveQuantity(const FProtoLootTableItem& LootItem)
{
	const int32 MinQuantity = FMath::Max(1, LootItem.MinQuantity);
	const int32 MaxQuantity = FMath::Max(MinQuantity, LootItem.MaxQuantity);
	return FMath::RandRange(MinQuantity, MaxQuantity);
}

float UProtoLootTableData::ResolveCondition(const FProtoLootTableItem& LootItem)
{
	if (!LootItem.bOverrideCondition)
	{
		return -1.f;
	}

	const float MaxCondition = GetItemMaxCondition(LootItem.ItemData);
	if (MaxCondition <= 0.f)
	{
		return -1.f;
	}

	const float MinPercent = FMath::Clamp(LootItem.MinConditionPercent, 0.f, 1.f);
	const float MaxPercent = FMath::Clamp(FMath::Max(MinPercent, LootItem.MaxConditionPercent), 0.f, 1.f);
	return MaxCondition * FMath::FRandRange(MinPercent, MaxPercent);
}

bool UProtoLootTableData::IsLevelAllowed(const FProtoLootTableItem& LootItem, int32 PlayerLevel)
{
	const int32 SafePlayerLevel = FMath::Max(1, PlayerLevel);
	return SafePlayerLevel >= FMath::Max(1, LootItem.MinPlayerLevel)
		&& (LootItem.MaxPlayerLevel <= 0 || SafePlayerLevel <= LootItem.MaxPlayerLevel);
}
