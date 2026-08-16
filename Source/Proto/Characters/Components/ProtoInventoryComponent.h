// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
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

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory", meta=(AllowPrivateAccess="true"))
	TArray<FProtoInventoryEntry> Items;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Inventory|Backpack", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BackpackMax = 150.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Inventory|Backpack", meta=(AllowPrivateAccess="true"))
	float Backpack = 0.f;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter = nullptr;

	void RecalculateBackpack();
	void BroadcastInventoryChanged();
	int32 FindItemIndex(UProtoItemData* ItemData) const;
};
