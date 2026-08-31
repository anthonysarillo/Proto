// Sarillo Creative Co.

#include "UI/Popups/ProtoRepairSourcePopup.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "UI/PlayerMenu/InventoryMenu/ProtoInventoryEntry.h"

void UProtoRepairSourcePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoRepairSourcePopup::ConfigureRepairSources(
	const TArray<FProtoInventoryEntry>& SourceInventoryEntries,
	TSubclassOf<UProtoInventoryEntryWidget> NewRepairSourceEntryClass,
	UProtoEquipmentComponent* NewEquipmentComponent)
{
	RepairSourceEntryClass = NewRepairSourceEntryClass;
	EquipmentComponent = NewEquipmentComponent;

	if (!IsValid(RepairSourceScrollBox))
	{
		return;
	}

	RepairSourceScrollBox->ClearChildren();
	if (!RepairSourceEntryClass)
	{
		return;
	}

	for (const FProtoInventoryEntry& SourceInventoryEntry : SourceInventoryEntries)
	{
		UProtoInventoryEntryWidget* SourceEntryWidget = CreateWidget<UProtoInventoryEntryWidget>(GetOwningPlayer(), RepairSourceEntryClass);
		if (!IsValid(SourceEntryWidget))
		{
			continue;
		}

		SourceEntryWidget->SetInventoryEntry(SourceInventoryEntry);
		SourceEntryWidget->SetEquipmentComponent(EquipmentComponent);
		SourceEntryWidget->OnEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleSourceEntryClicked);

		if (UScrollBoxSlot* SourceEntrySlot = Cast<UScrollBoxSlot>(RepairSourceScrollBox->AddChild(SourceEntryWidget)))
		{
			SourceEntrySlot->SetPadding(SourceEntryPadding);
			SourceEntrySlot->SetHorizontalAlignment(SourceEntryHorizontalAlignment);
			SourceEntrySlot->SetVerticalAlignment(SourceEntryVerticalAlignment);
		}
	}
}

void UProtoRepairSourcePopup::HandleSourceEntryClicked(FProtoInventoryEntry SourceInventoryEntry)
{
	OnSourceSelected.Broadcast(SourceInventoryEntry);
	RemoveFromParent();
}

void UProtoRepairSourcePopup::HandleCancelButtonClicked()
{
	OnCanceled.Broadcast();
	RemoveFromParent();
}
