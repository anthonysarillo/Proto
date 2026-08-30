// Sarillo Creative Co.

#include "FunctionLibraries/ProtoItemValueFunctionLibrary.h"

#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"

int32 UProtoItemValueFunctionLibrary::CalculateInventoryEntryValue(const FProtoInventoryEntry& InventoryEntry)
{
	return CalculateItemValue(InventoryEntry.ItemData, InventoryEntry.Condition);
}

int32 UProtoItemValueFunctionLibrary::CalculateItemValue(const UProtoItemData* ItemData, float Condition)
{
	if (!IsValid(ItemData))
	{
		return 0;
	}

	const int32 BaseValue = FMath::Max(0, ItemData->Value);
	if (BaseValue <= 0)
	{
		return 0;
	}

	float MaxCondition = 0.f;
	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(ItemData))
	{
		MaxCondition = WeaponData->MaxCondition;
	}
	else if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(ItemData))
	{
		MaxCondition = ArmorData->MaxCondition;
	}

	if (MaxCondition <= 0.f || Condition < 0.f)
	{
		return BaseValue;
	}

	const float ConditionPercent = FMath::Clamp(Condition / MaxCondition, 0.f, 1.f);
	return FMath::FloorToInt(static_cast<float>(BaseValue) * FMath::Pow(ConditionPercent, 1.5f));
}

FText UProtoItemValueFunctionLibrary::MakeInventoryEntryDetailText(const FProtoInventoryEntry& InventoryEntry)
{
	return MakeItemDetailText(InventoryEntry.ItemData, InventoryEntry.Quantity, InventoryEntry.Condition);
}

FText UProtoItemValueFunctionLibrary::MakeItemDetailText(const UProtoItemData* ItemData, int32 Quantity, float Condition)
{
	if (!IsValid(ItemData))
	{
		return FText::GetEmpty();
	}

	const int32 SafeQuantity = FMath::Max(1, Quantity);
	const int32 TotalValue = CalculateItemValue(ItemData, Condition) * SafeQuantity;
	const float TotalWeight = ItemData->Weight * static_cast<float>(SafeQuantity);

	if (SafeQuantity > 1)
	{
		return FText::Format(
			NSLOCTEXT("ProtoItemValue", "StackedItemDetailFormat", "QTY {0}|WG {1}|VAL {2}"),
			FText::AsNumber(SafeQuantity),
			FText::AsNumber(TotalWeight),
			FText::AsNumber(TotalValue));
	}

	return FText::Format(
		NSLOCTEXT("ProtoItemValue", "ItemDetailFormat", "WG {0}|VAL {1}"),
		FText::AsNumber(TotalWeight),
		FText::AsNumber(TotalValue));
}
