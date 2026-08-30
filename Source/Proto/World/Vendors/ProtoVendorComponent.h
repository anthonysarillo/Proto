// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoVendorComponent.generated.h"

class UProtoInventoryComponent;
class UProtoItemData;
class UProtoLootTableData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoVendorRestocked);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoVendorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoVendorComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Vendor")
	void ApplyVendorData();

	UFUNCTION(BlueprintCallable, Category="Proto|Vendor")
	void SetVendorData(UProtoVendorData* NewVendorData, bool bApplyNow = true);

	UFUNCTION(BlueprintCallable, Category="Proto|Vendor")
	bool RestockVendor(bool bForce = false);

	UFUNCTION(BlueprintCallable, Category="Proto|Vendor|Save")
	FProtoSavedVendorState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Vendor|Save")
	void ApplySaveData(const FProtoSavedVendorState& SaveData);

	UFUNCTION(BlueprintPure, Category="Proto|Vendor")
	bool IsVendorEnabled() const;

	UFUNCTION(BlueprintPure, Category="Proto|Vendor")
	UProtoVendorData* GetVendorData() const { return VendorData; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Vendor")
	FOnProtoVendorRestocked OnVendorRestocked;

private:
	UPROPERTY(Transient)
	TObjectPtr<UProtoVendorData> VendorData = nullptr;

	UPROPERTY(Transient)
	bool bApplyStartingStockOnBeginPlay = true;

	UPROPERTY(Transient)
	bool bRestockOnBeginPlay = false;

	UPROPERTY(Transient)
	bool bStartingStockApplied = false;

	UPROPERTY(Transient)
	float LastRestockTimeSeconds = -1.f;

	UProtoInventoryComponent* GetOwnerInventory() const;
	void AddVendorEntriesToInventory(const TArray<FProtoVendorInventoryEntry>& Entries) const;
	void TopUpVendorEntriesInInventory(const TArray<FProtoVendorInventoryEntry>& Entries) const;
	void AddLootTablesToInventory(const TArray<TObjectPtr<UProtoLootTableData>>& LootTables) const;
	int32 CountInventoryQuantity(UProtoItemData* ItemData) const;
	float GetCurrentGameSeconds() const;
	int32 GetCurrentPlayerLevel() const;
};
