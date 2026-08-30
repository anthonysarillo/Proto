// Sarillo Creative Co.

#include "Data/World/ProtoCreatureData.h"

#include "Contact/ProtoContactableData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/World/ProtoEnemyData.h"

TArray<FText> UProtoCreatureData::ValidateData() const
{
	TArray<FText> Warnings;

	if (CreatureId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingCreatureId", "CreatureId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!IsValid(EnemyData))
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingEnemyData", "EnemyData is not set."));
	}

	if (!IsValid(BehaviorData))
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingBehaviorData", "BehaviorData is not set."));
	}

	if (!IsValid(NaturalWeaponData))
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingNaturalWeaponData", "NaturalWeaponData is not set."));
	}

	if (bAllowContact && !IsValid(ContactableData))
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "MissingContactableData", "AllowContact is true but ContactableData is not set."));
	}

	if (WalkSpeed <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "InvalidWalkSpeed", "WalkSpeed must be greater than 0."));
	}

	if (Acceleration <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoCreatureData", "InvalidAcceleration", "Acceleration must be greater than 0."));
	}

	for (int32 LootIndex = 0; LootIndex < StartingLoot.Num(); ++LootIndex)
	{
		const FProtoCreatureLootItem& LootItem = StartingLoot[LootIndex];
		if (!IsValid(LootItem.ItemData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoCreatureData", "MissingLootItem", "StartingLoot[{0}] has no ItemData."),
				FText::AsNumber(LootIndex)));
		}

		if (LootItem.Quantity <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoCreatureData", "InvalidLootQuantity", "StartingLoot[{0}] has invalid Quantity."),
				FText::AsNumber(LootIndex)));
		}
	}

	for (int32 LootTableIndex = 0; LootTableIndex < StartingLootTables.Num(); ++LootTableIndex)
	{
		if (!IsValid(StartingLootTables[LootTableIndex].Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoCreatureData", "MissingStartingLootTable", "StartingLootTables[{0}] has no LootTableData."),
				FText::AsNumber(LootTableIndex)));
		}
	}

	return Warnings;
}
