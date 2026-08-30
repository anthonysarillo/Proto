// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoCreatureData.generated.h"

class UProtoBehaviorData;
class UProtoContactableData;
class UProtoEnemyData;
class UProtoItemData;
class UProtoLootTableData;
class UProtoWeaponData;

USTRUCT(BlueprintType)
struct FProtoCreatureLootItem
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Creature|Loot|Runtime")
	float Condition = -1.f;
};

UCLASS(BlueprintType)
class PROTO_API UProtoCreatureData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Creature|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature")
	FName CreatureId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Core")
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Core")
	TObjectPtr<UProtoBehaviorData> BehaviorData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Combat")
	TObjectPtr<UProtoWeaponData> NaturalWeaponData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Contact")
	bool bAllowContact = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Movement", meta=(ClampMin="0"))
	float WalkSpeed = 280.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Movement", meta=(ClampMin="0"))
	float Acceleration = 900.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot", meta=(ClampMin="0"))
	int32 StartingCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot")
	TArray<FProtoCreatureLootItem> StartingLoot;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot")
	TArray<TObjectPtr<UProtoLootTableData>> StartingLootTables;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot")
	bool bStartingCurrencyLootableOnDeath = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Creature|Loot")
	bool bStartingLootAvailableOnDeath = true;
};
