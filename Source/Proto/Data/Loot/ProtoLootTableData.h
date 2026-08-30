// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoLootTableData.generated.h"

class UProtoInventoryComponent;
class UProtoItemData;

USTRUCT(BlueprintType)
struct FProtoLootTableItem
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot", meta=(ClampMin="0", ClampMax="1"))
	float Chance = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot", meta=(ClampMin="1"))
	int32 MinQuantity = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot", meta=(ClampMin="1"))
	int32 MaxQuantity = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot", meta=(ClampMin="1"))
	int32 MinPlayerLevel = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot", meta=(ClampMin="0"))
	int32 MaxPlayerLevel = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Condition")
	bool bOverrideCondition = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Condition", meta=(ClampMin="0", ClampMax="1", EditCondition="bOverrideCondition"))
	float MinConditionPercent = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Condition", meta=(ClampMin="0", ClampMax="1", EditCondition="bOverrideCondition"))
	float MaxConditionPercent = 1.f;
};

UCLASS(BlueprintType)
class PROTO_API UProtoLootTableData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Loot|Validation")
	TArray<FText> ValidateData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Loot")
	void AddGeneratedLootToInventory(UProtoInventoryComponent* InventoryComponent, int32 PlayerLevel) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot")
	FName LootTableId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Currency", meta=(ClampMin="0", ClampMax="1"))
	float CurrencyChance = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Currency", meta=(ClampMin="0"))
	int32 MinCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot|Currency", meta=(ClampMin="0"))
	int32 MaxCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Loot")
	TArray<FProtoLootTableItem> Items;

private:
	static float GetItemMaxCondition(const UProtoItemData* ItemData);
	static int32 ResolveQuantity(const FProtoLootTableItem& LootItem);
	static float ResolveCondition(const FProtoLootTableItem& LootItem);
	static bool IsLevelAllowed(const FProtoLootTableItem& LootItem, int32 PlayerLevel);
};
