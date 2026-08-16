// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoInventoryEntry.generated.h"

class UButton;
class UImage;
class UProtoEquipmentComponent;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoInventoryEntryWidgetClicked, FProtoInventoryEntry, InventoryEntry);

UCLASS()
class PROTO_API UProtoInventoryEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetInventoryEntry(const FProtoInventoryEntry& NewInventoryEntry);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Inventory")
	void RefreshEquippedState();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Inventory")
	FOnProtoInventoryEntryWidgetClicked OnEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> EquippedIconImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuantityText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Inventory", meta=(AllowPrivateAccess="true"))
	FProtoInventoryEntry InventoryEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UFUNCTION()
	void HandleEntryButtonClicked();
};
