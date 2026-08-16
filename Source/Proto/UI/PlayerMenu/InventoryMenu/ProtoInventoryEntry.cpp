// Sarillo Creative Co.

#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"

void UProtoInventoryEntryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}

	RefreshEquippedState();
}

void UProtoInventoryEntryWidget::SetInventoryEntry(const FProtoInventoryEntry& NewInventoryEntry)
{
	InventoryEntry = NewInventoryEntry;

	if (IsValid(ItemNameText))
	{
		ItemNameText->SetText(IsValid(InventoryEntry.ItemData)
			? InventoryEntry.ItemData->DisplayName
			: NSLOCTEXT("ProtoInventoryEntry", "MissingItemName", "Missing Item"));
	}

	if (IsValid(QuantityText))
	{
		QuantityText->SetText(FText::Format(
			NSLOCTEXT("ProtoInventoryEntry", "QuantityFormat", "x{0}"),
			FText::AsNumber(InventoryEntry.Quantity)));
	}

	RefreshEquippedState();
}

void UProtoInventoryEntryWidget::SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent)
{
	EquipmentComponent = NewEquipmentComponent;
	RefreshEquippedState();
}

void UProtoInventoryEntryWidget::RefreshEquippedState()
{
	if (!IsValid(EquippedIconImage))
	{
		return;
	}

	const bool bIsEquipped = IsValid(EquipmentComponent)
		&& IsValid(InventoryEntry.ItemData)
		&& EquipmentComponent->GetEquippedWeaponData() == InventoryEntry.ItemData;

	EquippedIconImage->SetVisibility(bIsEquipped ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void UProtoInventoryEntryWidget::HandleEntryButtonClicked()
{
	OnEntryClicked.Broadcast(InventoryEntry);

	if (IsValid(InventoryEntry.ItemData))
	{
		UE_LOG(LogTemp, Log, TEXT("Inventory entry clicked: %s x%d."),
			*InventoryEntry.ItemData->DisplayName.ToString(),
			InventoryEntry.Quantity);
	}
}
