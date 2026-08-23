// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoVendorData.generated.h"

class UProtoItemData;

USTRUCT(BlueprintType)
struct FProtoVendorInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Vendor")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Vendor", meta=(ClampMin="1"))
	int32 Quantity = 1;
};

UCLASS(BlueprintType)
class PROTO_API UProtoVendorData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Vendor|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor")
	FName VendorId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor")
	FText DisplayName = NSLOCTEXT("ProtoVendor", "DefaultVendorName", "Vendor");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Currency", meta=(ClampMin="0"))
	int32 StartingCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Currency", meta=(ClampMin="0"))
	int32 RestockCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock")
	bool bCanRestock = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", meta=(ClampMin="0", EditCondition="bCanRestock"))
	float RestockIntervalSeconds = 86400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<FProtoVendorInventoryEntry> StartingInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<FProtoVendorInventoryEntry> RestockInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Rules")
	TArray<EProtoItemCategory> AllowedSellCategories =
	{
		EProtoItemCategory::Weapon,
		EProtoItemCategory::Armor,
		EProtoItemCategory::Provision,
		EProtoItemCategory::Resource,
		EProtoItemCategory::Collectible
	};
};
