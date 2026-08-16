// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoInventoryMenu.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Components/ScrollBox.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"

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
		return;
	}

	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		UProtoInventoryEntry* EntryWidget = CreateWidget<UProtoInventoryEntry>(GetOwningPlayer(), InventoryEntryClass);
		if (!IsValid(EntryWidget))
		{
			continue;
		}

		EntryWidget->SetInventoryEntry(InventoryEntry);
		EntryWidget->SetEquipmentComponent(EquipmentComponent);
		EntryWidget->OnEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleInventoryEntryClicked);
		InventoryScrollBox->AddChild(EntryWidget);
	}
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
