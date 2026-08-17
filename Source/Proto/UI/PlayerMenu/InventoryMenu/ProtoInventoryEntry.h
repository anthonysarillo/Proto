// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoInventoryEntry.generated.h"

class UButton;
class UImage;
class UProgressBar;
class UProtoEquipmentComponent;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoInventoryEntryWidgetClicked, FProtoInventoryEntry, InventoryEntry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoInventoryEntryWidgetRightClicked, FProtoInventoryEntry, InventoryEntry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoInventoryEntryWidgetHovered, FProtoInventoryEntry, InventoryEntry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoInventoryEntryWidgetUnhovered, FProtoInventoryEntry, InventoryEntry);

UCLASS()
class PROTO_API UProtoInventoryEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetInventoryEntry(const FProtoInventoryEntry& NewInventoryEntry);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void RefreshEquippedState();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Inventory")
	FOnProtoInventoryEntryWidgetClicked OnEntryClicked;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Inventory")
	FOnProtoInventoryEntryWidgetRightClicked OnEntryRightClicked;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Inventory")
	FOnProtoInventoryEntryWidgetHovered OnEntryHovered;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Inventory")
	FOnProtoInventoryEntryWidgetUnhovered OnEntryUnhovered;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> EquippedIconImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuantityText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> DurabilityBar;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Inventory", meta=(AllowPrivateAccess="true"))
	FProtoInventoryEntry InventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UFUNCTION()
	void HandleEntryButtonClicked();

	void RefreshDurabilityBar();
};
