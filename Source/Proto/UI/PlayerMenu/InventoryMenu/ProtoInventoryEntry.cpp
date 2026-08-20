// Sarillo Creative Co.

#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "InputCoreTypes.h"

void UProtoInventoryEntryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}

	RefreshEquippedState();
	RefreshDurabilityBar();
}

FReply UProtoInventoryEntryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		OnEntryRightClicked.Broadcast(InventoryEntry);
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UProtoInventoryEntryWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	OnEntryHovered.Broadcast(InventoryEntry);
}

void UProtoInventoryEntryWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	OnEntryUnhovered.Broadcast(InventoryEntry);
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
	RefreshDurabilityBar();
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
		&& EquipmentComponent->IsItemEquipped(InventoryEntry.ItemData);

	EquippedIconImage->SetVisibility(bIsEquipped ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void UProtoInventoryEntryWidget::RefreshDurabilityBar()
{
	if (!IsValid(DurabilityBar))
	{
		return;
	}

	float MaxCondition = 0.f;
	float CurrentCondition = 0.f;

	if (const UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(InventoryEntry.ItemData))
	{
		MaxCondition = WeaponData->MaxCondition;
		CurrentCondition = InventoryEntry.Condition >= 0.f ? InventoryEntry.Condition : WeaponData->StartingCondition;
	}
	else if (const UProtoArmorData* ArmorData = Cast<UProtoArmorData>(InventoryEntry.ItemData))
	{
		MaxCondition = ArmorData->MaxCondition;
		CurrentCondition = InventoryEntry.Condition >= 0.f ? InventoryEntry.Condition : ArmorData->StartingCondition;
	}

	if (MaxCondition <= 0.f)
	{
		DurabilityBar->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	DurabilityBar->SetPercent(FMath::Clamp(CurrentCondition / MaxCondition, 0.f, 1.f));
	DurabilityBar->SetVisibility(ESlateVisibility::HitTestInvisible);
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
