// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "ProtoVendorComponent.generated.h"

class UProtoInventoryComponent;
class UProtoItemData;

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

	UFUNCTION(BlueprintPure, Category="Proto|Vendor")
	bool IsVendorEnabled() const;

	UFUNCTION(BlueprintPure, Category="Proto|Vendor")
	UProtoVendorData* GetVendorData() const { return VendorData; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Vendor")
	FOnProtoVendorRestocked OnVendorRestocked;

private:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Vendor|Data", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoVendorData> VendorData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	bool bApplyStartingStockOnBeginPlay = true;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	bool bRestockOnBeginPlay = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	bool bStartingStockApplied = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Vendor|Restock", AdvancedDisplay, meta=(AllowPrivateAccess="true"))
	float LastRestockTimeSeconds = -1.f;

	UProtoInventoryComponent* GetOwnerInventory() const;
	void AddVendorEntriesToInventory(const TArray<FProtoVendorInventoryEntry>& Entries) const;
};
