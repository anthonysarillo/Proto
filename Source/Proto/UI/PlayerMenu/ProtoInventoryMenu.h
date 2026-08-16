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
class UProtoInventoryComponent;
class UProtoEquipmentComponent;
class UProtoInventoryEntryWidget;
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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|Inventory", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoInventoryEntryWidget> InventoryEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries", meta=(AllowPrivateAccess="true"))
	FMargin InventoryEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EHorizontalAlignment> InventoryEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Inventory|Entries", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EVerticalAlignment> InventoryEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UPROPERTY(Transient)
	EProtoItemCategory ActiveCategory = EProtoItemCategory::Weapon;

	UPROPERTY(Transient)
	FProtoInventoryEntry SelectedInventoryEntry;

	void SetActiveCategory(EProtoItemCategory NewActiveCategory);
	void SetSelectedInventoryEntry(const FProtoInventoryEntry& NewSelectedInventoryEntry);
	void ClearSelectedInventoryEntry();
	void RefreshSelectedItemInfo();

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
	void HandleEquippedWeaponChanged(UProtoWeaponData* EquippedWeaponData);

	UFUNCTION()
	void HandleInventoryEntryClicked(FProtoInventoryEntry InventoryEntry);
};
