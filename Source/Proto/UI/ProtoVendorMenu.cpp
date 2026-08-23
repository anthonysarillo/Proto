// Sarillo Creative Co.

#include "UI/ProtoVendorMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Contact/ProtoContactableComponent.h"
#include "Data/Items/ProtoItemData.h"

void UProtoVendorEntryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}
}

void UProtoVendorEntryWidget::SetVendorEntry(const FProtoInventoryEntry& NewInventoryEntry, bool bNewIsPlayerItem, int32 NewPrice)
{
	InventoryEntry = NewInventoryEntry;
	bIsPlayerItem = bNewIsPlayerItem;
	Price = NewPrice;

	if (IsValid(ItemNameText))
	{
		ItemNameText->SetText(IsValid(InventoryEntry.ItemData)
			? InventoryEntry.ItemData->DisplayName
			: NSLOCTEXT("ProtoVendorEntry", "MissingItemName", "Missing Item"));
	}

	if (IsValid(QuantityText))
	{
		QuantityText->SetText(FText::Format(
			NSLOCTEXT("ProtoVendorEntry", "QuantityFormat", "x{0}"),
			FText::AsNumber(InventoryEntry.Quantity)));
	}

	if (IsValid(PriceText))
	{
		PriceText->SetText(FText::Format(
			NSLOCTEXT("ProtoVendorEntry", "PriceFormat", "{0}"),
			FText::AsNumber(Price)));
	}
}

void UProtoVendorEntryWidget::HandleEntryButtonClicked()
{
	OnVendorEntryClicked.Broadcast(InventoryEntry, bIsPlayerItem, Price);
}

void UProtoVendorMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoVendorMenu::NativeDestruct()
{
	if (UProtoInventoryComponent* VendorInventory = GetVendorInventory())
	{
		VendorInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleVendorInventoryChanged);
		VendorInventory->OnCurrencyChanged.RemoveDynamic(this, &ThisClass::HandleVendorCurrencyChanged);
	}

	if (UProtoInventoryComponent* PlayerInventory = GetPlayerInventory())
	{
		PlayerInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandlePlayerInventoryChanged);
		PlayerInventory->OnCurrencyChanged.RemoveDynamic(this, &ThisClass::HandlePlayerCurrencyChanged);
	}

	Super::NativeDestruct();
}

void UProtoVendorMenu::SetVendorContext(AActor* NewVendorActor, AProtoCharacter* NewBuyingCharacter)
{
	if (UProtoInventoryComponent* VendorInventory = GetVendorInventory())
	{
		VendorInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleVendorInventoryChanged);
		VendorInventory->OnCurrencyChanged.RemoveDynamic(this, &ThisClass::HandleVendorCurrencyChanged);
	}

	if (UProtoInventoryComponent* PlayerInventory = GetPlayerInventory())
	{
		PlayerInventory->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandlePlayerInventoryChanged);
		PlayerInventory->OnCurrencyChanged.RemoveDynamic(this, &ThisClass::HandlePlayerCurrencyChanged);
	}

	VendorActor = NewVendorActor;
	BuyingCharacter = NewBuyingCharacter;

	if (UProtoInventoryComponent* VendorInventory = GetVendorInventory())
	{
		VendorInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleVendorInventoryChanged);
		VendorInventory->OnCurrencyChanged.AddUniqueDynamic(this, &ThisClass::HandleVendorCurrencyChanged);
	}

	if (UProtoInventoryComponent* PlayerInventory = GetPlayerInventory())
	{
		PlayerInventory->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandlePlayerInventoryChanged);
		PlayerInventory->OnCurrencyChanged.AddUniqueDynamic(this, &ThisClass::HandlePlayerCurrencyChanged);
	}

	RefreshVendor();
}

void UProtoVendorMenu::RefreshVendor()
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();

	if (IsValid(VendorTitleText))
	{
		if (IsValid(VendorActor))
		{
			if (const UProtoContactableComponent* ContactableComponent = VendorActor->FindComponentByClass<UProtoContactableComponent>())
			{
				VendorTitleText->SetText(ContactableComponent->GetDisplayName());
			}
			else
			{
				VendorTitleText->SetText(FText::FromString(VendorActor->GetName()));
			}
		}
		else
		{
			VendorTitleText->SetText(NSLOCTEXT("ProtoVendorMenu", "MissingVendor", "Vendor"));
		}
	}

	if (IsValid(VendorCurrencyText))
	{
		VendorCurrencyText->SetText(FText::Format(
			NSLOCTEXT("ProtoVendorMenu", "VendorCurrencyFormat", "Currency {0}"),
			FText::AsNumber(IsValid(VendorInventory) ? VendorInventory->GetCurrency() : 0)));
	}

	if (IsValid(PlayerCurrencyText))
	{
		PlayerCurrencyText->SetText(FText::Format(
			NSLOCTEXT("ProtoVendorMenu", "PlayerCurrencyFormat", "Currency {0}"),
			FText::AsNumber(IsValid(PlayerInventory) ? PlayerInventory->GetCurrency() : 0)));
	}

	if (IsValid(VendorItemScrollBox))
	{
		VendorItemScrollBox->ClearChildren();
		if (IsValid(VendorInventory))
		{
			for (const FProtoInventoryEntry& InventoryEntry : VendorInventory->GetItems())
			{
				if (IsValid(InventoryEntry.ItemData) && InventoryEntry.Quantity > 0)
				{
					AddEntryToScrollBox(VendorItemScrollBox, InventoryEntry, false, CalculateBuyPrice(InventoryEntry));
				}
			}
		}
	}

	if (IsValid(PlayerItemScrollBox))
	{
		PlayerItemScrollBox->ClearChildren();
		if (IsValid(PlayerInventory))
		{
			for (const FProtoInventoryEntry& InventoryEntry : PlayerInventory->GetItems())
			{
				if (IsValid(InventoryEntry.ItemData) && InventoryEntry.Quantity > 0)
				{
					AddEntryToScrollBox(PlayerItemScrollBox, InventoryEntry, true, CalculateSellPrice(InventoryEntry));
				}
			}
		}
	}
}

UProtoInventoryComponent* UProtoVendorMenu::GetVendorInventory() const
{
	return IsValid(VendorActor) ? VendorActor->FindComponentByClass<UProtoInventoryComponent>() : nullptr;
}

UProtoInventoryComponent* UProtoVendorMenu::GetPlayerInventory() const
{
	return IsValid(BuyingCharacter) ? BuyingCharacter->GetInventoryComponent() : nullptr;
}

int32 UProtoVendorMenu::CalculateBuyPrice(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		? FMath::Max(0, FMath::RoundToInt(static_cast<float>(InventoryEntry.ItemData->Value) * BuyPriceMultiplier))
		: 0;
}

int32 UProtoVendorMenu::CalculateSellPrice(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		? FMath::Max(0, FMath::RoundToInt(static_cast<float>(InventoryEntry.ItemData->Value) * SellPriceMultiplier))
		: 0;
}

void UProtoVendorMenu::AddEntryToScrollBox(UScrollBox* ScrollBox, const FProtoInventoryEntry& InventoryEntry, bool bIsPlayerItem, int32 Price)
{
	if (!IsValid(ScrollBox) || !VendorEntryClass)
	{
		return;
	}

	UProtoVendorEntryWidget* EntryWidget = CreateWidget<UProtoVendorEntryWidget>(GetOwningPlayer(), VendorEntryClass);
	if (!IsValid(EntryWidget))
	{
		return;
	}

	EntryWidget->SetVendorEntry(InventoryEntry, bIsPlayerItem, Price);
	EntryWidget->OnVendorEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleVendorEntryClicked);

	if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(ScrollBox->AddChild(EntryWidget)))
	{
		EntrySlot->SetPadding(bIsPlayerItem ? PlayerEntryPadding : VendorEntryPadding);
		EntrySlot->SetHorizontalAlignment(bIsPlayerItem ? PlayerEntryHorizontalAlignment : VendorEntryHorizontalAlignment);
		EntrySlot->SetVerticalAlignment(bIsPlayerItem ? PlayerEntryVerticalAlignment : VendorEntryVerticalAlignment);
	}
}

void UProtoVendorMenu::QueueVendorMessage(const FText& Message) const
{
	if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
	{
		ProtoPlayerController->QueueGameplayPopupMessage(Message);
	}
}

bool UProtoVendorMenu::TryBuyItem(const FProtoInventoryEntry& InventoryEntry, int32 Price)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	if (PlayerInventory->GetCurrency() < Price)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "NotEnoughCurrency", "Not enough currency."));
		return false;
	}

	if (Price > 0 && !PlayerInventory->RemoveCurrency(Price))
	{
		return false;
	}

	if (Price > 0)
	{
		VendorInventory->AddCurrency(Price);
	}

	if (!VendorInventory->TransferItemTo(PlayerInventory, InventoryEntry, 1))
	{
		if (Price > 0)
		{
			VendorInventory->RemoveCurrency(Price);
			PlayerInventory->AddCurrency(Price);
		}
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "BuyFailed", "Could not buy item."));
		return false;
	}

	RefreshVendor();
	return true;
}

bool UProtoVendorMenu::TrySellItem(const FProtoInventoryEntry& InventoryEntry, int32 Price)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	if (VendorInventory->GetCurrency() < Price)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "VendorCannotAfford", "Vendor cannot afford that."));
		return false;
	}

	if (Price > 0 && !VendorInventory->RemoveCurrency(Price))
	{
		return false;
	}

	if (Price > 0)
	{
		PlayerInventory->AddCurrency(Price);
	}

	if (!PlayerInventory->TransferItemTo(VendorInventory, InventoryEntry, 1))
	{
		if (Price > 0)
		{
			PlayerInventory->RemoveCurrency(Price);
			VendorInventory->AddCurrency(Price);
		}
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "SellFailed", "Could not sell item."));
		return false;
	}

	RefreshVendor();
	return true;
}

void UProtoVendorMenu::HandleVendorInventoryChanged()
{
	RefreshVendor();
}

void UProtoVendorMenu::HandlePlayerInventoryChanged()
{
	RefreshVendor();
}

void UProtoVendorMenu::HandleVendorCurrencyChanged(int32 NewCurrency)
{
	(void)NewCurrency;
	RefreshVendor();
}

void UProtoVendorMenu::HandlePlayerCurrencyChanged(int32 NewCurrency)
{
	(void)NewCurrency;
	RefreshVendor();
}

void UProtoVendorMenu::HandleVendorEntryClicked(FProtoInventoryEntry InventoryEntry, bool bIsPlayerItem, int32 Price)
{
	if (bIsPlayerItem)
	{
		TrySellItem(InventoryEntry, Price);
	}
	else
	{
		TryBuyItem(InventoryEntry, Price);
	}
}

void UProtoVendorMenu::HandleCloseButtonClicked()
{
	OnCloseRequested.Broadcast();
}
