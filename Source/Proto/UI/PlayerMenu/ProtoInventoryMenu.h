// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/SlateWrapperTypes.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoInventoryMenu.generated.h"

class UButton;
class UImage;
class UProtoArmorData;
class UProtoConfirmationPopup;
class UProtoCollectibleData;
class UProtoCraftingComponent;
class UProtoCraftingSpecData;
class UProtoDropOrMendPopup;
class UProtoInventoryComponent;
class UProtoEquipmentComponent;
class UProtoInventoryEntryWidget;
class UProtoQuantityPopup;
class UProtoQuickSlotPopup;
class UProtoReadablePopup;
class UProtoRepairSourcePopup;
class UProtoUnpackSpecPopup;
class UProtoWeaponData;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoInventoryMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void RefreshInventory();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void ResetSelectedItemToEquipped();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory")
	TSubclassOf<UProtoInventoryEntryWidget> InventoryEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries")
	FMargin InventoryEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries")
	TEnumAsByte<EHorizontalAlignment> InventoryEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries")
	TEnumAsByte<EVerticalAlignment> InventoryEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Drop")
	TSubclassOf<UProtoConfirmationPopup> DropConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Drop")
	TSubclassOf<UProtoQuantityPopup> DropQuantityPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Drop")
	TSubclassOf<UProtoDropOrMendPopup> DropOrMendPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Repair")
	TSubclassOf<UProtoRepairSourcePopup> RepairSourcePopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Quick Slot")
	TSubclassOf<UProtoQuickSlotPopup> QuickSlotPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Readable")
	TSubclassOf<UProtoReadablePopup> ReadablePopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Spec")
	TSubclassOf<UProtoUnpackSpecPopup> UnpackSpecPopupClass;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> WeaponsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ArmorButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ProvisionsButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ResourcesButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CollectiblesButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> InventoryScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> SelectedItemImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedItemWeightText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedItemValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedItemDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UPROPERTY(Transient)
	EProtoItemCategory ActiveCategory = EProtoItemCategory::Weapon;

	UPROPERTY(Transient)
	FProtoInventoryEntry SelectedInventoryEntry;

	UPROPERTY(Transient)
	FProtoInventoryEntry SelectedMendTargetInventoryEntry;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingDropInventoryEntry;

	UPROPERTY(Transient)
	int32 PendingDropQuantity = 1;

	UPROPERTY(Transient)
	TObjectPtr<UProtoConfirmationPopup> ActiveDropConfirmationPopup;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuantityPopup> ActiveDropQuantityPopup;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingDropOrMendInventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoDropOrMendPopup> ActiveDropOrMendPopup;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingRepairTargetInventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoRepairSourcePopup> ActiveRepairSourcePopup;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingQuickSlotInventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuickSlotPopup> ActiveQuickSlotPopup;

	UPROPERTY(Transient)
	TObjectPtr<UProtoReadablePopup> ActiveReadablePopup;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingUnpackSpecInventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoUnpackSpecPopup> ActiveUnpackSpecPopup;

	void SetActiveCategory(EProtoItemCategory NewActiveCategory);
	void SetSelectedInventoryEntry(const FProtoInventoryEntry& NewSelectedInventoryEntry);
	void ClearSelectedInventoryEntry();
	void RefreshSelectedItemInfo();
	bool TryGetEquippedInventoryEntry(FProtoInventoryEntry& OutInventoryEntry) const;
	void ShowDropConfirmation(FProtoInventoryEntry InventoryEntry);
	void ShowDropQuantityPopup(FProtoInventoryEntry InventoryEntry);
	void ShowDropOrMendPopup(FProtoInventoryEntry InventoryEntry);
	void ShowRepairSourcePopup(FProtoInventoryEntry InventoryEntry);
	void ShowQuickSlotPopup(FProtoInventoryEntry InventoryEntry);
	void ShowReadablePopup(UProtoCollectibleData* CollectibleData);
	void ShowUnpackSpecPopup(FProtoInventoryEntry InventoryEntry);
	bool TryUnpackSpecInventoryEntry(const FProtoInventoryEntry& InventoryEntry);
	UProtoCraftingComponent* GetCraftingComponent() const;
	FText MakeSpecDescriptionText(const UProtoCollectibleData* CollectibleData, bool bUnpackedSpec) const;
	bool CanAddInventoryEntryToQuickSlot(const FProtoInventoryEntry& InventoryEntry) const;
	bool CanMendInventoryEntry(const FProtoInventoryEntry& InventoryEntry) const;
	bool TryMendInventoryEntry(const FProtoInventoryEntry& InventoryEntry);
	bool TryMendInventoryEntryWithSource(const FProtoInventoryEntry& TargetInventoryEntry, const FProtoInventoryEntry& SourceInventoryEntry);
	void DropPendingInventoryEntry();

	UFUNCTION()
	void HandleWeaponsButtonClicked();

	UFUNCTION()
	void HandleArmorButtonClicked();

	UFUNCTION()
	void HandleProvisionsButtonClicked();

	UFUNCTION()
	void HandleResourcesButtonClicked();

	UFUNCTION()
	void HandleCollectiblesButtonClicked();

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleEquipmentChanged();

	UFUNCTION()
	void HandleInventoryEntryClicked(FProtoInventoryEntry InventoryEntry);

	UFUNCTION()
	void HandleInventoryEntryRightClicked(FProtoInventoryEntry InventoryEntry);

	UFUNCTION()
	void HandleInventoryEntryHovered(FProtoInventoryEntry InventoryEntry);

	UFUNCTION()
	void HandleInventoryEntryUnhovered(FProtoInventoryEntry InventoryEntry);

	UFUNCTION()
	void HandleDropConfirmed();

	UFUNCTION()
	void HandleDropCanceled();

	UFUNCTION()
	void HandleDropQuantityConfirmed(int32 Quantity);

	UFUNCTION()
	void HandleDropQuantityCanceled();

	UFUNCTION()
	void HandleDropOrMendDrop();

	UFUNCTION()
	void HandleDropOrMendMend();

	UFUNCTION()
	void HandleDropOrMendAddToSlot();

	UFUNCTION()
	void HandleDropOrMendCanceled();

	UFUNCTION()
	void HandleRepairSourceSelected(FProtoInventoryEntry SourceInventoryEntry);

	UFUNCTION()
	void HandleRepairSourceCanceled();

	UFUNCTION()
	void HandleQuickSlotSelected(int32 SlotIndex);

	UFUNCTION()
	void HandleQuickSlotCanceled();

	UFUNCTION()
	void HandleUnpackSpecConfirmed();

	UFUNCTION()
	void HandleUnpackSpecCanceled();
};
