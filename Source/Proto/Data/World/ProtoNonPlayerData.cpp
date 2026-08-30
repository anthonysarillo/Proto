// Sarillo Creative Co.

#include "Data/World/ProtoNonPlayerData.h"

#include "Contact/ProtoContactableData.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/World/ProtoBehaviorData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoResourceData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Data/Loot/ProtoLootTableData.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Types/ProtoItemTypes.h"

namespace
{
void ValidateStartingAmmo(
	const FProtoNonPlayerStartingAmmo& StartingAmmo,
	EProtoAmmoItemType ExpectedAmmoType,
	const FText& AmmoLabel,
	TArray<FText>& Warnings)
{
	if (StartingAmmo.Quantity <= 0)
	{
		return;
	}

	if (!IsValid(StartingAmmo.AmmoData))
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoNonPlayerData", "MissingStartingAmmoData", "{0} has Quantity set but no AmmoData."),
			AmmoLabel));
		return;
	}

	if (StartingAmmo.AmmoData->ResourceItemType != EProtoResourceItemType::Ammo)
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoNonPlayerData", "StartingAmmoNotAmmoResource", "{0} AmmoData is not an ammo resource."),
			AmmoLabel));
	}

	if (StartingAmmo.AmmoData->AmmoItemType != ExpectedAmmoType)
	{
		Warnings.Add(FText::Format(
			NSLOCTEXT("ProtoNonPlayerData", "StartingAmmoTypeMismatch", "{0} AmmoData does not match the expected ammo type."),
			AmmoLabel));
	}
}
}

TArray<FText> UProtoNonPlayerData::ValidateData() const
{
	TArray<FText> Warnings;

	if (NonPlayerId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingNonPlayerId", "NonPlayerId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (!IsValid(EnemyData))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingEnemyData", "EnemyData is not set."));
	}

	if (!IsValid(BehaviorData))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingBehaviorData", "BehaviorData is not set."));
	}

	if (!IsValid(AppearanceData) && (!IsValid(EnemyData) || !IsValid(EnemyData->AppearanceData.Get())))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingAppearanceData", "AppearanceData is not set and EnemyData has no fallback AppearanceData."));
	}

	if (!IsValid(ContactableData))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "MissingContactableData", "ContactableData is not set."));
	}

	if (WalkSpeed <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "InvalidWalkSpeed", "WalkSpeed must be greater than 0."));
	}

	if (Acceleration <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "InvalidAcceleration", "Acceleration must be greater than 0."));
	}

	for (int32 ItemIndex = 0; ItemIndex < StartingItems.Num(); ++ItemIndex)
	{
		const FProtoNonPlayerStartingItem& StartingItem = StartingItems[ItemIndex];
		if (!IsValid(StartingItem.ItemData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoNonPlayerData", "MissingStartingItem", "StartingItems[{0}] has no ItemData."),
				FText::AsNumber(ItemIndex)));
		}

		if (StartingItem.Quantity <= 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoNonPlayerData", "InvalidStartingItemQuantity", "StartingItems[{0}] has invalid Quantity."),
			FText::AsNumber(ItemIndex)));
		}
	}

	for (int32 LootTableIndex = 0; LootTableIndex < StartingLootTables.Num(); ++LootTableIndex)
	{
		if (!IsValid(StartingLootTables[LootTableIndex].Get()))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoNonPlayerData", "MissingStartingLootTable", "StartingLootTables[{0}] has no LootTableData."),
				FText::AsNumber(LootTableIndex)));
		}
	}

	ValidateStartingAmmo(SmallIronAmmo, EProtoAmmoItemType::SmallIron, NSLOCTEXT("ProtoNonPlayerData", "SmallIronAmmoLabel", "Small Iron Ammo"), Warnings);
	ValidateStartingAmmo(BigIronAmmo, EProtoAmmoItemType::BigIron, NSLOCTEXT("ProtoNonPlayerData", "BigIronAmmoLabel", "Big Iron Ammo"), Warnings);
	ValidateStartingAmmo(SlugsAmmo, EProtoAmmoItemType::Slugs, NSLOCTEXT("ProtoNonPlayerData", "SlugsAmmoLabel", "Slugs Ammo"), Warnings);

	if (IsValid(StartingFullBodyArmor) && (IsValid(StartingBodyArmor) || IsValid(StartingHeadwear)))
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "ConflictingStartingArmor", "StartingFullBodyArmor cannot be combined with StartingBodyArmor or StartingHeadwear."));
	}

	if (IsValid(StartingBodyArmor) && StartingBodyArmor->ArmorSlot != EProtoArmorSlot::Body)
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "InvalidStartingBodyArmor", "StartingBodyArmor must use ArmorSlot Body."));
	}

	if (IsValid(StartingHeadwear) && StartingHeadwear->ArmorSlot != EProtoArmorSlot::Headwear)
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "InvalidStartingHeadwear", "StartingHeadwear must use ArmorSlot Headwear."));
	}

	if (IsValid(StartingFullBodyArmor) && StartingFullBodyArmor->ArmorSlot != EProtoArmorSlot::FullBody)
	{
		Warnings.Add(NSLOCTEXT("ProtoNonPlayerData", "InvalidStartingFullBodyArmor", "StartingFullBodyArmor must use ArmorSlot FullBody."));
	}

	return Warnings;
}
