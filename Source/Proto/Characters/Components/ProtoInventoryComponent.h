// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoInventoryComponent.generated.h"

class AProtoCharacter;
class UProtoItemData;

USTRUCT(BlueprintType)
struct FProtoInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory", meta=(ClampMin="1"))
	int32 Quantity = 1;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoBackpackChanged, float, Backpack, float, BackpackMax);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoCurrencyChanged, int32, Currency);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoInventoryComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool AddItem(UProtoItemData* ItemData, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool RemoveItem(UProtoItemData* ItemData, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool DropItem(UProtoItemData* ItemData, int32 Quantity = 1);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Ammo")
	int32 CountAmmo(EProtoAmmoItemType AmmoItemType) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Ammo")
	int32 RemoveAmmo(EProtoAmmoItemType AmmoItemType, int32 Quantity);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Currency")
	bool AddCurrency(int32 Amount);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Currency")
	bool RemoveCurrency(int32 Amount);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Currency")
	int32 GetCurrency() const { return Currency; }

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	TArray<FProtoInventoryEntry> GetItems() const { return Items; }

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Backpack")
	float GetBackpack() const { return Backpack; }

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Backpack")
	float GetBackpackMax() const { return BackpackMax; }

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Backpack")
	bool IsBackpackFullOrOver() const { return Backpack >= BackpackMax; }

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Backpack")
	void SetBackpackMax(float NewBackpackMax);

	UPROPERTY(BlueprintAssignable, Category="Proto|Inventory")
	FOnProtoInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Inventory|Backpack")
	FOnProtoBackpackChanged OnBackpackChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Inventory|Currency")
	FOnProtoCurrencyChanged OnCurrencyChanged;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory", meta=(AllowPrivateAccess="true"))
	TArray<FProtoInventoryEntry> Items;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Currency", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 Currency = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Backpack", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BackpackMax = 150.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Inventory|Backpack", meta=(AllowPrivateAccess="true"))
	float Backpack = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Drop", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DropDistance = 125.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Drop", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DropHeightOffset = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Drop", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DropForwardImpulse = 125.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Drop", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DropUpImpulse = 80.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Drop", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DropRandomSideImpulse = 40.f;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter = nullptr;

	void RecalculateBackpack();
	void BroadcastInventoryChanged();
	int32 FindItemIndex(UProtoItemData* ItemData) const;
};
