// Sarillo Creative Co.

#include "Data/Loot/ProtoLootTableData.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoResourceData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Kismet/GameplayStatics.h"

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
	AddRollResultToInventory(InventoryComponent, RollLootTable(PlayerLevel, InventoryComponent));
}

FProtoLootRollResult UProtoLootTableData::RollLootTable(int32 PlayerLevel, UObject* WorldContextObject) const
{
	FProtoLootRollResult LootResult;

	const float EffectiveCurrencyChance = FMath::Clamp(CurrencyChance * GetCurrencyLootChanceMultiplier(WorldContextObject), 0.f, 1.f);
	if (EffectiveCurrencyChance > 0.f && MaxCurrency > 0 && FMath::FRand() <= EffectiveCurrencyChance)
	{
		const float CurrencyMultiplier = GetCurrencyLootMultiplier(WorldContextObject);
		const int32 CurrencyToAdd = FMath::RoundToInt(static_cast<float>(FMath::RandRange(FMath::Max(0, MinCurrency), FMath::Max(MinCurrency, MaxCurrency))) * CurrencyMultiplier);
		if (CurrencyToAdd > 0)
		{
			LootResult.Currency = CurrencyToAdd;
		}
	}

	for (const FProtoLootTableItem& LootItem : Items)
	{
		const UProtoResourceData* ResourceData = Cast<UProtoResourceData>(LootItem.ItemData.Get());
		const bool bAmmoLoot = IsValid(ResourceData) && ResourceData->ResourceItemType == EProtoResourceItemType::Ammo;
		const float EffectiveItemChance = FMath::Clamp(LootItem.Chance * (bAmmoLoot ? GetAmmoLootChanceMultiplier(WorldContextObject) : 1.f), 0.f, 1.f);
		if (!IsValid(LootItem.ItemData.Get())
			|| !IsLevelAllowed(LootItem, PlayerLevel)
			|| FMath::FRand() > EffectiveItemChance)
		{
			continue;
		}

		FProtoLootRollEntry RollEntry;
		RollEntry.ItemData = LootItem.ItemData.Get();
		RollEntry.Quantity = ResolveQuantity(LootItem, WorldContextObject);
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
			bAddedAnyLoot |= AddRollResultToInventory(InventoryComponent, LootTable->RollLootTable(PlayerLevel, InventoryComponent));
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

int32 UProtoLootTableData::ResolveQuantity(const FProtoLootTableItem& LootItem, const UObject* WorldContextObject)
{
	const int32 MinQuantity = FMath::Max(1, LootItem.MinQuantity);
	const int32 MaxQuantity = FMath::Max(MinQuantity, LootItem.MaxQuantity);
	int32 Quantity = FMath::RandRange(MinQuantity, MaxQuantity);

	const UProtoResourceData* ResourceData = Cast<UProtoResourceData>(LootItem.ItemData.Get());
	if (IsValid(ResourceData) && ResourceData->ResourceItemType == EProtoResourceItemType::Ammo)
	{
		Quantity = FMath::Max(1, FMath::RoundToInt(static_cast<float>(Quantity) * GetAmmoLootQuantityMultiplier(WorldContextObject)));
	}

	return Quantity;
}

float UProtoLootTableData::GetCurrencyLootMultiplier(const UObject* WorldContextObject)
{
	const UWorld* World = IsValid(WorldContextObject) ? WorldContextObject->GetWorld() : nullptr;
	const APlayerController* PlayerController = IsValid(World) ? UGameplayStatics::GetPlayerController(World, 0) : nullptr;
	const AProtoPlayerState* ProtoPlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	return IsValid(PerkComponent) ? PerkComponent->GetCurrencyLootMultiplier() : 1.f;
}

float UProtoLootTableData::GetCurrencyLootChanceMultiplier(const UObject* WorldContextObject)
{
	const UWorld* World = IsValid(WorldContextObject) ? WorldContextObject->GetWorld() : nullptr;
	const APlayerController* PlayerController = IsValid(World) ? UGameplayStatics::GetPlayerController(World, 0) : nullptr;
	const AProtoPlayerState* ProtoPlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	return IsValid(PerkComponent) ? PerkComponent->GetCurrencyLootChanceMultiplier() : 1.f;
}

float UProtoLootTableData::GetAmmoLootQuantityMultiplier(const UObject* WorldContextObject)
{
	const UWorld* World = IsValid(WorldContextObject) ? WorldContextObject->GetWorld() : nullptr;
	const APlayerController* PlayerController = IsValid(World) ? UGameplayStatics::GetPlayerController(World, 0) : nullptr;
	const AProtoPlayerState* ProtoPlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	return IsValid(PerkComponent) ? PerkComponent->GetAmmoLootQuantityMultiplier() : 1.f;
}

float UProtoLootTableData::GetAmmoLootChanceMultiplier(const UObject* WorldContextObject)
{
	const UWorld* World = IsValid(WorldContextObject) ? WorldContextObject->GetWorld() : nullptr;
	const APlayerController* PlayerController = IsValid(World) ? UGameplayStatics::GetPlayerController(World, 0) : nullptr;
	const AProtoPlayerState* ProtoPlayerState = IsValid(PlayerController) ? PlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	return IsValid(PerkComponent) ? PerkComponent->GetAmmoLootChanceMultiplier() : 1.f;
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
