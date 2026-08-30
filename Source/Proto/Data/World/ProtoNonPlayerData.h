// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoNonPlayerData.generated.h"

class UProtoAppearanceData;
class UProtoArmorData;
class UProtoBehaviorData;
class UProtoContactableData;
class UProtoConversationData;
class UProtoEnemyData;
class UProtoItemData;
class UProtoLootTableData;
class UProtoResourceData;
class UProtoVendorData;
class UProtoWeaponData;

USTRUCT(BlueprintType)
struct FProtoNonPlayerStartingItem
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Inventory")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Inventory", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(BlueprintReadOnly, Category="Proto|NonPlayer|Inventory|Runtime")
	float Condition = -1.f;
};

USTRUCT(BlueprintType)
struct FProtoNonPlayerStartingAmmo
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Ammo")
	TObjectPtr<UProtoResourceData> AmmoData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Ammo", meta=(ClampMin="0"))
	int32 Quantity = 0;
};

UCLASS(BlueprintType)
class PROTO_API UProtoNonPlayerData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|NonPlayer|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer")
	FName NonPlayerId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	FGameplayTag TribeTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	TObjectPtr<UProtoEnemyData> EnemyData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	TObjectPtr<UProtoBehaviorData> BehaviorData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Core")
	TObjectPtr<UProtoAppearanceData> AppearanceData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Interaction")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Conversation")
	TObjectPtr<UProtoConversationData> ConversationData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Vendor")
	TObjectPtr<UProtoVendorData> VendorData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Movement", meta=(ClampMin="0"))
	float WalkSpeed = 320.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Movement", meta=(ClampMin="0"))
	float Acceleration = 1200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Possessions", meta=(ClampMin="0"))
	int32 StartingCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Possessions")
	TArray<FProtoNonPlayerStartingItem> StartingItems;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Possessions")
	TArray<TObjectPtr<UProtoLootTableData>> StartingLootTables;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Ammo")
	FProtoNonPlayerStartingAmmo SmallIronAmmo;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Ammo")
	FProtoNonPlayerStartingAmmo BigIronAmmo;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Ammo")
	FProtoNonPlayerStartingAmmo SlugsAmmo;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Equipment")
	TObjectPtr<UProtoWeaponData> StartingWeapon = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Equipment")
	TObjectPtr<UProtoArmorData> StartingBodyArmor = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Equipment")
	TObjectPtr<UProtoArmorData> StartingHeadwear = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Equipment")
	TObjectPtr<UProtoArmorData> StartingFullBodyArmor = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Loot")
	bool bAddEquippedItemsToInventory = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Loot")
	bool bStartingCurrencyLootableOnDeath = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Loot")
	bool bStartingItemsLootableOnDeath = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|NonPlayer|Loot")
	bool bEquippedItemsLootableOnDeath = true;
};
