// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoInventoryMenu.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"

void UProtoInventoryMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(WeaponsButton))
	{
		WeaponsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleWeaponsButtonClicked);
	}

	if (IsValid(ArmorButton))
	{
		ArmorButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleArmorButtonClicked);
	}

	if (IsValid(ProvisionsButton))
	{
		ProvisionsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleProvisionsButtonClicked);
	}

	if (IsValid(ResourcesButton))
	{
		ResourcesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResourcesButtonClicked);
	}

	if (IsValid(CollectiblesButton))
	{
		CollectiblesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCollectiblesButtonClicked);
	}
}

void UProtoInventoryMenu::NativeDestruct()
{
	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquippedWeaponChanged.RemoveDynamic(this, &ThisClass::HandleEquippedWeaponChanged);
	}

	Super::NativeDestruct();
}

void UProtoInventoryMenu::SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent)
{
	if (InventoryComponent == NewInventoryComponent)
	{
		RefreshInventory();
		return;
	}

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	InventoryComponent = NewInventoryComponent;

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	}

	RefreshInventory();
}

void UProtoInventoryMenu::SetEquipmentComponent(UProtoEquipmentComponent* NewEquipmentComponent)
{
	if (EquipmentComponent == NewEquipmentComponent)
	{
		RefreshInventory();
		return;
	}

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquippedWeaponChanged.RemoveDynamic(this, &ThisClass::HandleEquippedWeaponChanged);
	}

	EquipmentComponent = NewEquipmentComponent;

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->OnEquippedWeaponChanged.AddUniqueDynamic(this, &ThisClass::HandleEquippedWeaponChanged);
	}

	RefreshInventory();
}

void UProtoInventoryMenu::RefreshInventory()
{
	if (!IsValid(InventoryScrollBox))
	{
		return;
	}

	InventoryScrollBox->ClearChildren();

	if (!IsValid(InventoryComponent) || !InventoryEntryClass)
	{
		ClearSelectedInventoryEntry();
		return;
	}

	bool bSelectedItemStillVisible = false;

	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		if (!IsValid(InventoryEntry.ItemData) || InventoryEntry.ItemData->ItemCategory != ActiveCategory)
		{
			continue;
		}

		UProtoInventoryEntryWidget* EntryWidget = CreateWidget<UProtoInventoryEntryWidget>(GetOwningPlayer(), InventoryEntryClass);
		if (!IsValid(EntryWidget))
		{
			continue;
		}

		EntryWidget->SetInventoryEntry(InventoryEntry);
		EntryWidget->SetEquipmentComponent(EquipmentComponent);
		EntryWidget->OnEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryClicked);
		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(InventoryScrollBox->AddChild(EntryWidget)))
		{
			EntrySlot->SetPadding(InventoryEntryPadding);
			EntrySlot->SetHorizontalAlignment(InventoryEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(InventoryEntryVerticalAlignment);
		}

		if (IsValid(SelectedInventoryEntry.ItemData) && SelectedInventoryEntry.ItemData == InventoryEntry.ItemData)
		{
			bSelectedItemStillVisible = true;
			SelectedInventoryEntry = InventoryEntry;
		}
	}

	if (!bSelectedItemStillVisible)
	{
		ClearSelectedInventoryEntry();
	}
	else
	{
		RefreshSelectedItemInfo();
	}
}

void UProtoInventoryMenu::SetActiveCategory(EProtoItemCategory NewActiveCategory)
{
	if (ActiveCategory == NewActiveCategory)
	{
		return;
	}

	ActiveCategory = NewActiveCategory;
	ClearSelectedInventoryEntry();
	RefreshInventory();
}

void UProtoInventoryMenu::SetSelectedInventoryEntry(const FProtoInventoryEntry& NewSelectedInventoryEntry)
{
	SelectedInventoryEntry = NewSelectedInventoryEntry;
	RefreshSelectedItemInfo();
}

void UProtoInventoryMenu::ClearSelectedInventoryEntry()
{
	SelectedInventoryEntry = FProtoInventoryEntry();
	RefreshSelectedItemInfo();
}

void UProtoInventoryMenu::RefreshSelectedItemInfo()
{
	const UProtoItemData* ItemData = SelectedInventoryEntry.ItemData;

	if (IsValid(SelectedItemImage))
	{
		if (IsValid(ItemData) && IsValid(ItemData->InventoryImage))
		{
			SelectedItemImage->SetBrushFromTexture(ItemData->InventoryImage);
			SelectedItemImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			SelectedItemImage->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (IsValid(SelectedItemWeightText))
	{
		SelectedItemWeightText->SetText(IsValid(ItemData)
			? FText::Format(NSLOCTEXT("ProtoInventoryMenu", "SelectedItemWeightFormat", "WG {0}"), FText::AsNumber(ItemData->Weight))
			: FText::GetEmpty());
	}

	if (IsValid(SelectedItemValueText))
	{
		SelectedItemValueText->SetText(IsValid(ItemData)
			? FText::Format(NSLOCTEXT("ProtoInventoryMenu", "SelectedItemValueFormat", "VAL {0}"), FText::AsNumber(ItemData->Value))
			: FText::GetEmpty());
	}

	if (IsValid(SelectedItemDescriptionText))
	{
		SelectedItemDescriptionText->SetText(IsValid(ItemData) ? ItemData->Description : FText::GetEmpty());
	}
}

void UProtoInventoryMenu::HandleWeaponsButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Weapon);
}

void UProtoInventoryMenu::HandleArmorButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Armor);
}

void UProtoInventoryMenu::HandleProvisionsButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Provision);
}

void UProtoInventoryMenu::HandleResourcesButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Resource);
}

void UProtoInventoryMenu::HandleCollectiblesButtonClicked()
{
	SetActiveCategory(EProtoItemCategory::Collectible);
}

void UProtoInventoryMenu::HandleInventoryChanged()
{
	RefreshInventory();
}

void UProtoInventoryMenu::HandleEquippedWeaponChanged(UProtoWeaponData* /*EquippedWeaponData*/)
{
	RefreshInventory();
}

void UProtoInventoryMenu::HandleInventoryEntryClicked(FProtoInventoryEntry InventoryEntry)
{
	SetSelectedInventoryEntry(InventoryEntry);

	if (UProtoWeaponData* WeaponData = Cast<UProtoWeaponData>(InventoryEntry.ItemData))
	{
		if (IsValid(EquipmentComponent))
		{
			EquipmentComponent->EquipWeapon(WeaponData);
		}
	}

	if (IsValid(InventoryEntry.ItemData))
	{
		UE_LOG(LogTemp, Log, TEXT("Inventory menu selected item: %s."), *InventoryEntry.ItemData->DisplayName.ToString());
	}
}
