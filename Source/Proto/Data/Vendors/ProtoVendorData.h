// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoVendorData.generated.h"

class UProtoItemData;
class UProtoLootTableData;
class UProtoTalentData;
class UProtoTribeData;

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor")
	TObjectPtr<UProtoTribeData> TribeData = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Currency", meta=(ClampMin="0"))
	int32 StartingCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Currency", meta=(ClampMin="0"))
	int32 RestockCurrency = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing")
	bool bUseTradeTalentPricing = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(EditCondition="bUseTradeTalentPricing"))
	TObjectPtr<UProtoTalentData> TradeTalent = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0", EditCondition="bUseTradeTalentPricing"))
	float BuyPercentAtTradeZero = 155.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0", EditCondition="bUseTradeTalentPricing"))
	float BuyPercentAtTradeMax = 110.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0", EditCondition="bUseTradeTalentPricing"))
	float SellPercentAtTradeZero = 45.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0", EditCondition="bUseTradeTalentPricing"))
	float SellPercentAtTradeMax = 90.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing")
	bool bUseRespectPricing = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0.01", EditCondition="bUseRespectPricing"))
	float UtmostRespectBuyPriceMultiplier = 0.95f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0.01", EditCondition="bUseRespectPricing"))
	float HighRespectBuyPriceMultiplier = 0.98f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0.01", EditCondition="bUseRespectPricing"))
	float NeutralRespectBuyPriceMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0.01", EditCondition="bUseRespectPricing"))
	float LowRespectBuyPriceMultiplier = 1.05f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Pricing", meta=(ClampMin="0.01", EditCondition="bUseRespectPricing"))
	float EvilRespectBuyPriceMultiplier = 1.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock")
	bool bCanRestock = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", meta=(ClampMin="0", EditCondition="bCanRestock"))
	float RestockIntervalSeconds = 86400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<FProtoVendorInventoryEntry> StartingInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<TObjectPtr<UProtoLootTableData>> StartingLootTables;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<FProtoVendorInventoryEntry> RestockInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Vendor|Inventory")
	TArray<TObjectPtr<UProtoLootTableData>> RestockLootTables;
};
