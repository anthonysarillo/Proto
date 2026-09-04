// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ProtoDamageTypes.h"
#include "Components/ActorComponent.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoInventoryComponent.generated.h"

class AProtoCharacter;
class UProtoActiveEffectComponent;
class UProtoCollectibleData;
class UProtoItemData;
class UProtoProvisionData;

USTRUCT(BlueprintType)
struct FProtoSavedInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	TSoftObjectPtr<UProtoItemData> ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	int32 LoadedAmmo = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	float Condition = -1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	bool bUnpackedSpec = false;
};

USTRUCT(BlueprintType)
struct FProtoInventoryQuickSlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory|Quick Slot", meta=(ClampMin="0"))
	int32 SlotIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory|Quick Slot")
	TObjectPtr<UProtoItemData> ItemData = nullptr;
};

USTRUCT(BlueprintType)
struct FProtoSavedInventoryQuickSlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory", meta=(ClampMin="0"))
	int32 SlotIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	TSoftObjectPtr<UProtoItemData> ItemData;
};

USTRUCT(BlueprintType)
struct FProtoSavedInventoryState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	TArray<FProtoSavedInventoryEntry> Items;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory", meta=(ClampMin="0"))
	int32 Currency = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory", meta=(ClampMin="0"))
	float BackpackMax = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Inventory")
	TArray<FProtoSavedInventoryQuickSlot> QuickSlots;
};

USTRUCT(BlueprintType)
struct FProtoInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Inventory", meta=(ClampMin="1"))
	int32 Quantity = 1;

	UPROPERTY(BlueprintReadWrite, Category="Proto|Inventory|Runtime")
	int32 ClipAmmo = INDEX_NONE;

	UPROPERTY(BlueprintReadWrite, Category="Proto|Inventory|Runtime")
	float Condition = -1.f;

	UPROPERTY(BlueprintReadWrite, Category="Proto|Inventory|Runtime")
	bool bUnpackedSpec = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoBackpackChanged, float, Backpack, float, BackpackMax);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoCurrencyChanged, int32, Currency);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoQuickSlotsChanged);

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
	bool AddItemWithClipAmmo(UProtoItemData* ItemData, int32 Quantity, int32 ClipAmmo);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool AddItemWithInstanceData(UProtoItemData* ItemData, int32 Quantity, int32 ClipAmmo, float Condition);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool RemoveItem(UProtoItemData* ItemData, int32 Quantity = 1);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	bool HasItem(UProtoItemData* ItemData, int32 Quantity = 1) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	int32 CountItem(UProtoItemData* ItemData) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool DropItem(UProtoItemData* ItemData, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool DropInventoryEntry(const FProtoInventoryEntry& InventoryEntry, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Spec")
	bool UnpackSpec(UProtoCollectibleData* CollectibleData);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Spec")
	bool HasUnpackedSpec(UProtoCollectibleData* CollectibleData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	bool CanDropInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	bool CanTransferInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Provision")
	bool UseProvision(UProtoProvisionData* ProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Provision")
	bool UseMenderProvisionOnItem(UProtoProvisionData* ProvisionData, UProtoItemData* TargetItemData);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Repair")
	bool UseSimilarItemToMend(const FProtoInventoryEntry& TargetInventoryEntry);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Repair")
	bool UseSimilarItemToMendWithSource(const FProtoInventoryEntry& TargetInventoryEntry, const FProtoInventoryEntry& SourceInventoryEntry);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Provision")
	UProtoProvisionData* FindMenderProvisionForItem(UProtoItemData* TargetItemData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Repair")
	bool CanUseSimilarItemToMend(const FProtoInventoryEntry& TargetInventoryEntry) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Repair")
	bool CanUseSimilarItemToMendWithSource(const FProtoInventoryEntry& TargetInventoryEntry, const FProtoInventoryEntry& SourceInventoryEntry) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Repair")
	TArray<FProtoInventoryEntry> GetSimilarMendSourceEntries(const FProtoInventoryEntry& TargetInventoryEntry) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Repair")
	TArray<FProtoInventoryEntry> GetMendSourceEntriesForItem(const FProtoInventoryEntry& TargetInventoryEntry) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Provision")
	bool UseAddictionMenderOnDependency(UProtoActiveEffectComponent* ActiveEffectComponent, UProtoProvisionData* DependencyProvisionData);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Provision")
	bool UseFirstAidKitOnBodyPart(EProtoBodyPart BodyPart);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Provision")
	bool UseBodyMenderOnBodyPart(EProtoBodyPart BodyPart);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Provision")
	UProtoProvisionData* FindAddictionMenderProvision() const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Provision")
	UProtoProvisionData* FindFirstAidKitForBodyPart(EProtoBodyPart BodyPart) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Provision")
	UProtoProvisionData* FindBodyMenderProvision() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool TransferItemTo(UProtoInventoryComponent* TargetInventory, const FProtoInventoryEntry& InventoryEntry, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool TransferAllTo(UProtoInventoryComponent* TargetInventory);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	void ClearItems();

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Currency")
	void ClearCurrency();

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	bool HasLoot() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool SetWeaponClipAmmo(UProtoItemData* ItemData, int32 ClipAmmo);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory")
	bool SetItemCondition(UProtoItemData* ItemData, float Condition);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory")
	float GetItemCondition(UProtoItemData* ItemData) const;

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

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Quick Slot")
	bool SetQuickSlot(int32 SlotIndex, UProtoItemData* ItemData);

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Quick Slot")
	bool ClearQuickSlot(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Quick Slot")
	UProtoItemData* GetQuickSlotItem(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category="Proto|Inventory|Quick Slot")
	TArray<FProtoInventoryQuickSlot> GetQuickSlots() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Quick Slot")
	bool ActivateQuickSlot(int32 SlotIndex);

	bool GetInventoryEntry(UProtoItemData* ItemData, FProtoInventoryEntry& OutInventoryEntry) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Save")
	FProtoSavedInventoryState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Inventory|Save")
	void ApplySaveData(const FProtoSavedInventoryState& SaveData);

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

	UPROPERTY(BlueprintAssignable, Category="Proto|Inventory|Quick Slot")
	FOnProtoQuickSlotsChanged OnQuickSlotsChanged;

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

	static constexpr int32 MaxQuickSlots = 4;

	UPROPERTY(Transient)
	TArray<FProtoInventoryQuickSlot> QuickSlots;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter = nullptr;

	void RecalculateBackpack();
	void BroadcastInventoryChanged();
	int32 FindItemIndex(UProtoItemData* ItemData) const;
	int32 FindMatchingItemIndex(const FProtoInventoryEntry& InventoryEntry) const;
	static bool CanStackItem(UProtoItemData* ItemData);
	static bool InventoryEntriesMatch(const FProtoInventoryEntry& A, const FProtoInventoryEntry& B);
	static bool IsSpecItem(UProtoItemData* ItemData);
	static int32 GetDefaultClipAmmo(UProtoItemData* ItemData);
	static float GetDefaultCondition(UProtoItemData* ItemData);
	static float GetMaxCondition(UProtoItemData* ItemData);
	bool IsValidQuickSlotIndex(int32 SlotIndex) const;
	bool CanAssignQuickSlotItem(UProtoItemData* ItemData) const;
	bool DoesOwnerHaveSimilarItemMendingPerk() const;
	bool AreSimilarMendItems(UProtoItemData* TargetItemData, UProtoItemData* SourceItemData) const;
	int32 FindSimilarMendItemIndex(const FProtoInventoryEntry& TargetInventoryEntry) const;
	float GetBodyPartRestoreAmountForProvision(const UProtoProvisionData* ProvisionData, EProtoBodyPart BodyPart) const;
	void ClearQuickSlotsForMissingItem(UProtoItemData* ItemData);
	void QueueInventoryGameplayMessage(const FText& Message) const;
};
