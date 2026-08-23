// Sarillo Creative Co.

#include "UI/ProtoLootMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Contact/ProtoContactableComponent.h"
#include "Data/Items/ProtoItemData.h"

void UProtoLootEntryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}
}

void UProtoLootEntryWidget::SetLootEntry(const FProtoLootEntry& NewLootEntry)
{
	LootEntry = NewLootEntry;

	if (IsValid(EntryNameText))
	{
		if (LootEntry.EntryType == EProtoLootEntryType::Currency)
		{
			EntryNameText->SetText(NSLOCTEXT("ProtoLootEntry", "CurrencyName", "Currency"));
		}
		else
		{
			EntryNameText->SetText(IsValid(LootEntry.InventoryEntry.ItemData)
				? LootEntry.InventoryEntry.ItemData->DisplayName
				: NSLOCTEXT("ProtoLootEntry", "MissingItemName", "Missing Item"));
		}
	}

	if (IsValid(QuantityText))
	{
		const int32 Quantity = LootEntry.EntryType == EProtoLootEntryType::Currency
			? LootEntry.CurrencyAmount
			: LootEntry.InventoryEntry.Quantity;
		QuantityText->SetText(FText::Format(
			NSLOCTEXT("ProtoLootEntry", "QuantityFormat", "x{0}"),
			FText::AsNumber(Quantity)));
	}
}

void UProtoLootEntryWidget::HandleEntryButtonClicked()
{
	OnLootEntryClicked.Broadcast(LootEntry);
}

void UProtoLootMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(TakeAllButton))
	{
		TakeAllButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTakeAllButtonClicked);
	}

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoLootMenu::NativeDestruct()
{
	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	Super::NativeDestruct();
}

void UProtoLootMenu::SetLootContext(AActor* NewLootSource, AProtoCharacter* NewLootingCharacter)
{
	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	LootSource = NewLootSource;
	LootingCharacter = NewLootingCharacter;

	if (UProtoInventoryComponent* SourceInventory = GetLootSourceInventory())
	{
		SourceInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleLootSourceInventoryChanged);
	}

	RefreshLoot();
}

void UProtoLootMenu::RefreshLoot()
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();

	if (IsValid(LootTitleText))
	{
		if (IsValid(LootSource))
		{
			if (const UProtoContactableComponent* ContactableComponent = LootSource->FindComponentByClass<UProtoContactableComponent>())
			{
				LootTitleText->SetText(ContactableComponent->GetDisplayName());
			}
			else
			{
				LootTitleText->SetText(FText::FromString(LootSource->GetName()));
			}
		}
		else
		{
			LootTitleText->SetText(NSLOCTEXT("ProtoLootMenu", "MissingLootSource", "Loot"));
		}
	}

	if (!IsValid(LootScrollBox))
	{
		return;
	}

	LootScrollBox->ClearChildren();
	if (!IsValid(SourceInventory) || !LootEntryClass)
	{
		CloseIfEmpty();
		return;
	}

	if (SourceInventory->GetCurrency() > 0)
	{
		FProtoLootEntry CurrencyLootEntry;
		CurrencyLootEntry.EntryType = EProtoLootEntryType::Currency;
		CurrencyLootEntry.CurrencyAmount = SourceInventory->GetCurrency();

		UProtoLootEntryWidget* EntryWidget = CreateWidget<UProtoLootEntryWidget>(GetOwningPlayer(), LootEntryClass);
		if (IsValid(EntryWidget))
		{
			EntryWidget->SetLootEntry(CurrencyLootEntry);
			EntryWidget->OnLootEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleLootEntryClicked);

			if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(LootScrollBox->AddChild(EntryWidget)))
			{
				EntrySlot->SetPadding(LootEntryPadding);
				EntrySlot->SetHorizontalAlignment(LootEntryHorizontalAlignment);
				EntrySlot->SetVerticalAlignment(LootEntryVerticalAlignment);
			}
		}
	}

	for (const FProtoInventoryEntry& InventoryEntry : SourceInventory->GetItems())
	{
		if (!IsValid(InventoryEntry.ItemData) || InventoryEntry.Quantity <= 0)
		{
			continue;
		}

		FProtoLootEntry ItemLootEntry;
		ItemLootEntry.EntryType = EProtoLootEntryType::Item;
		ItemLootEntry.InventoryEntry = InventoryEntry;

		UProtoLootEntryWidget* EntryWidget = CreateWidget<UProtoLootEntryWidget>(GetOwningPlayer(), LootEntryClass);
		if (!IsValid(EntryWidget))
		{
			continue;
		}

		EntryWidget->SetLootEntry(ItemLootEntry);
		EntryWidget->OnLootEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleLootEntryClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(LootScrollBox->AddChild(EntryWidget)))
		{
			EntrySlot->SetPadding(LootEntryPadding);
			EntrySlot->SetHorizontalAlignment(LootEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(LootEntryVerticalAlignment);
		}
	}

	CloseIfEmpty();
}

UProtoInventoryComponent* UProtoLootMenu::GetLootSourceInventory() const
{
	return IsValid(LootSource) ? LootSource->FindComponentByClass<UProtoInventoryComponent>() : nullptr;
}

UProtoInventoryComponent* UProtoLootMenu::GetLootingInventory() const
{
	return IsValid(LootingCharacter) ? LootingCharacter->GetInventoryComponent() : nullptr;
}

void UProtoLootMenu::CloseIfEmpty()
{
	const UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	if (IsValid(SourceInventory) && SourceInventory->HasLoot())
	{
		return;
	}

	DisableLootSourceContactIfEmpty();
	OnCloseRequested.Broadcast();
}

void UProtoLootMenu::DisableLootSourceContactIfEmpty() const
{
	const UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	if (!IsValid(SourceInventory) || SourceInventory->HasLoot() || !IsValid(LootSource))
	{
		return;
	}

	if (UProtoContactableComponent* ContactableComponent = LootSource->FindComponentByClass<UProtoContactableComponent>())
	{
		ContactableComponent->SetRuntimeContactInfo(
			ContactableComponent->GetContactableType(),
			ContactableComponent->GetDisplayName(),
			FText::GetEmpty(),
			FText::GetEmpty(),
			false);
	}
}

void UProtoLootMenu::HandleTakeAllButtonClicked()
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	UProtoInventoryComponent* TargetInventory = GetLootingInventory();
	if (!IsValid(SourceInventory) || !IsValid(TargetInventory))
	{
		return;
	}

	SourceInventory->TransferAllTo(TargetInventory);
	RefreshLoot();
}

void UProtoLootMenu::HandleCloseButtonClicked()
{
	OnCloseRequested.Broadcast();
}

void UProtoLootMenu::HandleLootEntryClicked(FProtoLootEntry LootEntry)
{
	UProtoInventoryComponent* SourceInventory = GetLootSourceInventory();
	UProtoInventoryComponent* TargetInventory = GetLootingInventory();
	if (!IsValid(SourceInventory) || !IsValid(TargetInventory))
	{
		return;
	}

	if (LootEntry.EntryType == EProtoLootEntryType::Currency)
	{
		const int32 CurrencyToTransfer = FMath::Min(SourceInventory->GetCurrency(), LootEntry.CurrencyAmount);
		if (CurrencyToTransfer > 0 && TargetInventory->AddCurrency(CurrencyToTransfer))
		{
			SourceInventory->RemoveCurrency(CurrencyToTransfer);
		}
	}
	else
	{
		SourceInventory->TransferItemTo(TargetInventory, LootEntry.InventoryEntry, LootEntry.InventoryEntry.Quantity);
	}

	RefreshLoot();
}

void UProtoLootMenu::HandleLootSourceInventoryChanged()
{
	RefreshLoot();
}
