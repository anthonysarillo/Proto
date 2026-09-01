// Sarillo Creative Co.

#include "UI/ProtoVendorMenu.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Components/ProtoTribeComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Contact/ProtoContactableComponent.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Vendors/ProtoVendorData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoItemValueFunctionLibrary.h"
#include "World/Vendors/ProtoVendorComponent.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "UI/Popups/ProtoQuantityPopup.h"

namespace
{
bool VendorEntriesMatch(const FProtoInventoryEntry& A, const FProtoInventoryEntry& B)
{
	if (A.ItemData != B.ItemData)
	{
		return false;
	}

	if (A.bUnpackedSpec != B.bUnpackedSpec)
	{
		return false;
	}

	if (A.ClipAmmo != B.ClipAmmo)
	{
		return false;
	}

	return FMath::IsNearlyEqual(A.Condition, B.Condition, 0.01f);
}
}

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
			NSLOCTEXT("ProtoVendorEntry", "PriceFormat", "${0}"),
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

	if (IsValid(ResetTransactionButton))
	{
		ResetTransactionButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResetTransactionButtonClicked);
	}

	if (IsValid(AcceptTransactionButton))
	{
		AcceptTransactionButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAcceptTransactionButtonClicked);
	}

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoVendorMenu::NativeDestruct()
{
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}

	if (IsValid(ActiveConfirmationPopup))
	{
		ActiveConfirmationPopup->RemoveFromParent();
		ActiveConfirmationPopup = nullptr;
	}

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
	PendingBuyEntries.Reset();
	PendingSellEntries.Reset();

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
	const int32 PendingBuyTotal = CalculatePendingBuyTotal();
	const int32 PendingSellTotal = CalculatePendingSellTotal();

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
			NSLOCTEXT("ProtoVendorMenu", "VendorCurrencyFormat", "${0}"),
			FText::AsNumber(IsValid(VendorInventory) ? VendorInventory->GetCurrency() + PendingBuyTotal - PendingSellTotal : 0)));
	}

	if (IsValid(PlayerCurrencyText))
	{
		PlayerCurrencyText->SetText(FText::Format(
			NSLOCTEXT("ProtoVendorMenu", "PlayerCurrencyFormat", "${0}"),
			FText::AsNumber(IsValid(PlayerInventory) ? PlayerInventory->GetCurrency() - PendingBuyTotal + PendingSellTotal : 0)));
	}

	TArray<FProtoInventoryEntry> VendorDisplayEntries = IsValid(VendorInventory) ? VendorInventory->GetItems() : TArray<FProtoInventoryEntry>();
	TArray<FProtoInventoryEntry> PlayerDisplayEntries = IsValid(PlayerInventory) ? PlayerInventory->GetItems() : TArray<FProtoInventoryEntry>();

	for (const FProtoInventoryEntry& PendingBuyEntry : PendingBuyEntries)
	{
		RemoveDisplayQuantity(VendorDisplayEntries, PendingBuyEntry, PendingBuyEntry.Quantity);
		AddOrMergeDisplayEntry(PlayerDisplayEntries, PendingBuyEntry);
	}

	for (const FProtoInventoryEntry& PendingSellEntry : PendingSellEntries)
	{
		RemoveDisplayQuantity(PlayerDisplayEntries, PendingSellEntry, PendingSellEntry.Quantity);
		AddOrMergeDisplayEntry(VendorDisplayEntries, PendingSellEntry);
	}

	if (IsValid(VendorItemScrollBox))
	{
		VendorItemScrollBox->ClearChildren();
		for (const FProtoInventoryEntry& InventoryEntry : VendorDisplayEntries)
		{
			if (IsValid(InventoryEntry.ItemData)
				&& InventoryEntry.ItemData->bShowInInventoryMenu
				&& InventoryEntry.Quantity > 0)
			{
				AddEntryToScrollBox(VendorItemScrollBox, InventoryEntry, false, CalculateBuyPrice(InventoryEntry));
			}
		}
	}

	if (IsValid(PlayerItemScrollBox))
	{
		PlayerItemScrollBox->ClearChildren();
		for (const FProtoInventoryEntry& InventoryEntry : PlayerDisplayEntries)
		{
			if (IsValid(InventoryEntry.ItemData)
				&& InventoryEntry.ItemData->bShowInInventoryMenu
				&& (!IsValid(PlayerInventory) || PlayerInventory->CanTransferInventoryEntry(InventoryEntry))
				&& InventoryEntry.Quantity > 0)
			{
				AddEntryToScrollBox(PlayerItemScrollBox, InventoryEntry, true, CalculateSellPrice(InventoryEntry));
			}
		}
	}

	if (IsValid(AcceptTransactionButton))
	{
		AcceptTransactionButton->SetIsEnabled(PendingBuyEntries.Num() > 0 || PendingSellEntries.Num() > 0);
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

UProtoVendorData* UProtoVendorMenu::GetVendorData() const
{
	const UProtoVendorComponent* VendorComponent = IsValid(VendorActor)
		? VendorActor->FindComponentByClass<UProtoVendorComponent>()
		: nullptr;
	return IsValid(VendorComponent) ? VendorComponent->GetVendorData() : nullptr;
}

int32 UProtoVendorMenu::GetPlayerTradeValue(const UProtoTalentData* TradeTalent) const
{
	const AProtoPlayerState* ProtoPlayerState = IsValid(BuyingCharacter)
		? BuyingCharacter->GetPlayerState<AProtoPlayerState>()
		: nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetTalentComponent()
		: nullptr;
	return IsValid(TalentComponent) && IsValid(TradeTalent)
		? TalentComponent->GetTalentValue(TradeTalent)
		: 0;
}

float UProtoVendorMenu::GetTradeBuyPriceMultiplier() const
{
	const UProtoVendorData* CurrentVendorData = GetVendorData();
	if (!IsValid(CurrentVendorData)
		|| !CurrentVendorData->bUseTradeTalentPricing
		|| !IsValid(CurrentVendorData->TradeTalent.Get()))
	{
		return 1.f;
	}

	const float TradeAlpha = FMath::Clamp(static_cast<float>(GetPlayerTradeValue(CurrentVendorData->TradeTalent.Get())) / 100.f, 0.f, 1.f);
	const float BuyPercent = FMath::Lerp(CurrentVendorData->BuyPercentAtTradeZero, CurrentVendorData->BuyPercentAtTradeMax, TradeAlpha);
	return FMath::Max(0.f, BuyPercent / 100.f);
}

float UProtoVendorMenu::GetTradeSellPriceMultiplier() const
{
	const UProtoVendorData* CurrentVendorData = GetVendorData();
	if (!IsValid(CurrentVendorData)
		|| !CurrentVendorData->bUseTradeTalentPricing
		|| !IsValid(CurrentVendorData->TradeTalent.Get()))
	{
		return 1.f;
	}

	const float TradeAlpha = FMath::Clamp(static_cast<float>(GetPlayerTradeValue(CurrentVendorData->TradeTalent.Get())) / 100.f, 0.f, 1.f);
	const float SellPercent = FMath::Lerp(CurrentVendorData->SellPercentAtTradeZero, CurrentVendorData->SellPercentAtTradeMax, TradeAlpha);
	return FMath::Max(0.f, SellPercent / 100.f);
}

float UProtoVendorMenu::GetVendorTribeBuyPriceMultiplier() const
{
	const UProtoVendorData* CurrentVendorData = GetVendorData();
	if (!IsValid(CurrentVendorData) || !IsValid(CurrentVendorData->TribeData.Get()) || !IsValid(BuyingCharacter))
	{
		return 1.f;
	}

	const AProtoPlayerState* ProtoPlayerState = BuyingCharacter->GetPlayerState<AProtoPlayerState>();
	const UProtoTribeComponent* TribeComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetTribeComponent()
		: nullptr;
	return IsValid(TribeComponent)
		? TribeComponent->GetVendorPriceMultiplierForTribe(CurrentVendorData->TribeData.Get())
		: 1.f;
}

float UProtoVendorMenu::GetVendorTribeSellPriceMultiplier() const
{
	const UProtoVendorData* CurrentVendorData = GetVendorData();
	if (!IsValid(CurrentVendorData) || !IsValid(CurrentVendorData->TribeData.Get()) || !IsValid(BuyingCharacter))
	{
		return 1.f;
	}

	const AProtoPlayerState* ProtoPlayerState = BuyingCharacter->GetPlayerState<AProtoPlayerState>();
	const UProtoTribeComponent* TribeComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetTribeComponent()
		: nullptr;
	return IsValid(TribeComponent)
		? TribeComponent->GetVendorSellPriceMultiplierForTribe(CurrentVendorData->TribeData.Get())
		: 1.f;
}

float UProtoVendorMenu::GetRespectBuyPriceMultiplier() const
{
	const UProtoVendorData* CurrentVendorData = GetVendorData();
	if (!IsValid(CurrentVendorData) || !CurrentVendorData->bUseRespectPricing || !IsValid(BuyingCharacter))
	{
		return 1.f;
	}

	const AProtoPlayerState* ProtoPlayerState = BuyingCharacter->GetPlayerState<AProtoPlayerState>();
	const UProtoRespectComponent* RespectComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetRespectComponent()
		: nullptr;
	const EProtoRespectStanding Standing = IsValid(RespectComponent)
		? RespectComponent->GetStanding()
		: EProtoRespectStanding::Neutral;

	switch (Standing)
	{
	case EProtoRespectStanding::Utmost:
		return FMath::Max(0.01f, CurrentVendorData->UtmostRespectBuyPriceMultiplier);
	case EProtoRespectStanding::High:
		return FMath::Max(0.01f, CurrentVendorData->HighRespectBuyPriceMultiplier);
	case EProtoRespectStanding::Low:
		return FMath::Max(0.01f, CurrentVendorData->LowRespectBuyPriceMultiplier);
	case EProtoRespectStanding::Evil:
		return FMath::Max(0.01f, CurrentVendorData->EvilRespectBuyPriceMultiplier);
	case EProtoRespectStanding::Neutral:
	default:
		return FMath::Max(0.01f, CurrentVendorData->NeutralRespectBuyPriceMultiplier);
	}
}

float UProtoVendorMenu::GetRespectSellPriceMultiplier() const
{
	return FMath::Max(0.01f, 2.f - GetRespectBuyPriceMultiplier());
}

int32 UProtoVendorMenu::CalculateBuyPrice(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		? FMath::Max(0, FMath::RoundToInt(static_cast<float>(UProtoItemValueFunctionLibrary::CalculateInventoryEntryValue(InventoryEntry)) * BuyPriceMultiplier * GetTradeBuyPriceMultiplier() * GetVendorTribeBuyPriceMultiplier() * GetRespectBuyPriceMultiplier()))
		: 0;
}

int32 UProtoVendorMenu::CalculateSellPrice(const FProtoInventoryEntry& InventoryEntry) const
{
	return IsValid(InventoryEntry.ItemData)
		? FMath::Max(0, FMath::RoundToInt(static_cast<float>(UProtoItemValueFunctionLibrary::CalculateInventoryEntryValue(InventoryEntry)) * SellPriceMultiplier * GetTradeSellPriceMultiplier() * GetVendorTribeSellPriceMultiplier() * GetRespectSellPriceMultiplier()))
		: 0;
}

int32 UProtoVendorMenu::CalculatePendingBuyTotal() const
{
	int32 Total = 0;
	for (const FProtoInventoryEntry& PendingEntry : PendingBuyEntries)
	{
		Total += CalculateBuyPrice(PendingEntry) * PendingEntry.Quantity;
	}
	return Total;
}

int32 UProtoVendorMenu::CalculatePendingSellTotal() const
{
	int32 Total = 0;
	for (const FProtoInventoryEntry& PendingEntry : PendingSellEntries)
	{
		Total += CalculateSellPrice(PendingEntry) * PendingEntry.Quantity;
	}
	return Total;
}

int32 UProtoVendorMenu::GetPendingQuantityForItem(const TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry) const
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return 0;
	}

	int32 Quantity = 0;
	for (const FProtoInventoryEntry& PendingEntry : PendingEntries)
	{
		if (VendorEntriesMatch(PendingEntry, InventoryEntry))
		{
			Quantity += PendingEntry.Quantity;
		}
	}
	return Quantity;
}

bool UProtoVendorMenu::RemovePendingItem(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry)
{
	return RemovePendingQuantity(PendingEntries, InventoryEntry, 1);
}

bool UProtoVendorMenu::RemovePendingQuantity(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity)
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	int32 RemainingToRemove = FMath::Max(1, Quantity);
	bool bRemovedAny = false;
	for (int32 Index = 0; Index < PendingEntries.Num(); ++Index)
	{
		if (VendorEntriesMatch(PendingEntries[Index], InventoryEntry))
		{
			const int32 QuantityFromEntry = FMath::Min(PendingEntries[Index].Quantity, RemainingToRemove);
			PendingEntries[Index].Quantity -= QuantityFromEntry;
			RemainingToRemove -= QuantityFromEntry;
			bRemovedAny = true;
			if (PendingEntries[Index].Quantity <= 0)
			{
				PendingEntries.RemoveAt(Index);
				--Index;
			}

			if (RemainingToRemove <= 0)
			{
				return true;
			}
		}
	}

	return bRemovedAny;
}

void UProtoVendorMenu::AddPendingItem(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry)
{
	AddPendingQuantity(PendingEntries, InventoryEntry, 1);
}

void UProtoVendorMenu::AddPendingQuantity(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity)
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return;
	}

	const int32 QuantityToAdd = FMath::Max(1, Quantity);
	for (FProtoInventoryEntry& PendingEntry : PendingEntries)
	{
		if (VendorEntriesMatch(PendingEntry, InventoryEntry))
		{
			PendingEntry.Quantity += QuantityToAdd;
			return;
		}
	}

	FProtoInventoryEntry NewPendingEntry = InventoryEntry;
	NewPendingEntry.Quantity = QuantityToAdd;
	PendingEntries.Add(NewPendingEntry);
}

void UProtoVendorMenu::AddOrMergeDisplayEntry(TArray<FProtoInventoryEntry>& DisplayEntries, const FProtoInventoryEntry& InventoryEntry)
{
	if (!IsValid(InventoryEntry.ItemData) || InventoryEntry.Quantity <= 0)
	{
		return;
	}

	for (FProtoInventoryEntry& DisplayEntry : DisplayEntries)
	{
		if (VendorEntriesMatch(DisplayEntry, InventoryEntry))
		{
			DisplayEntry.Quantity += InventoryEntry.Quantity;
			return;
		}
	}

	DisplayEntries.Add(InventoryEntry);
}

void UProtoVendorMenu::RemoveDisplayQuantity(TArray<FProtoInventoryEntry>& DisplayEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity)
{
	if (!IsValid(InventoryEntry.ItemData) || Quantity <= 0)
	{
		return;
	}

	for (int32 Index = 0; Index < DisplayEntries.Num(); ++Index)
	{
		if (VendorEntriesMatch(DisplayEntries[Index], InventoryEntry))
		{
			DisplayEntries[Index].Quantity -= Quantity;
			if (DisplayEntries[Index].Quantity <= 0)
			{
				DisplayEntries.RemoveAt(Index);
			}
			return;
		}
	}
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

bool UProtoVendorMenu::TryStageBuyItem(const FProtoInventoryEntry& InventoryEntry, int32 Price)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !PlayerInventory->CanTransferInventoryEntry(InventoryEntry))
	{
		return false;
	}

	if (PlayerInventory->GetCurrency() - CalculatePendingBuyTotal() + CalculatePendingSellTotal() < Price)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "NotEnoughCurrency", "Not enough currency."));
		return false;
	}

	AddPendingItem(PendingBuyEntries, InventoryEntry);
	RefreshVendor();
	return true;
}

bool UProtoVendorMenu::TryStageSellItem(const FProtoInventoryEntry& InventoryEntry, int32 Price)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !PlayerInventory->CanTransferInventoryEntry(InventoryEntry))
	{
		return false;
	}

	if (VendorInventory->GetCurrency() + CalculatePendingBuyTotal() - CalculatePendingSellTotal() < Price)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "VendorCannotAfford", "Vendor cannot afford that."));
		return false;
	}

	AddPendingItem(PendingSellEntries, InventoryEntry);
	RefreshVendor();
	return true;
}

bool UProtoVendorMenu::TryStageBuyQuantity(const FProtoInventoryEntry& InventoryEntry, int32 Price, int32 Quantity)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	const int32 QuantityToStage = FMath::Clamp(Quantity, 1, InventoryEntry.Quantity);
	const int32 TotalPrice = Price * QuantityToStage;
	if (PlayerInventory->GetCurrency() - CalculatePendingBuyTotal() + CalculatePendingSellTotal() < TotalPrice)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "NotEnoughCurrencyForQuantity", "Not enough currency."));
		return false;
	}

	AddPendingQuantity(PendingBuyEntries, InventoryEntry, QuantityToStage);
	RefreshVendor();
	return true;
}

bool UProtoVendorMenu::TryStageSellQuantity(const FProtoInventoryEntry& InventoryEntry, int32 Price, int32 Quantity)
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory) || !IsValid(InventoryEntry.ItemData))
	{
		return false;
	}

	const int32 QuantityToStage = FMath::Clamp(Quantity, 1, InventoryEntry.Quantity);
	const int32 TotalPrice = Price * QuantityToStage;
	if (VendorInventory->GetCurrency() + CalculatePendingBuyTotal() - CalculatePendingSellTotal() < TotalPrice)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "VendorCannotAffordQuantity", "Vendor cannot afford that."));
		return false;
	}

	AddPendingQuantity(PendingSellEntries, InventoryEntry, QuantityToStage);
	RefreshVendor();
	return true;
}

bool UProtoVendorMenu::CommitTransaction()
{
	UProtoInventoryComponent* VendorInventory = GetVendorInventory();
	UProtoInventoryComponent* PlayerInventory = GetPlayerInventory();
	if (!IsValid(VendorInventory) || !IsValid(PlayerInventory))
	{
		return false;
	}

	const int32 BuyTotal = CalculatePendingBuyTotal();
	const int32 SellTotal = CalculatePendingSellTotal();
	const int32 PlayerOwes = FMath::Max(0, BuyTotal - SellTotal);
	const int32 VendorOwes = FMath::Max(0, SellTotal - BuyTotal);
	if (PendingBuyEntries.Num() <= 0 && PendingSellEntries.Num() <= 0)
	{
		return false;
	}

	if (PlayerInventory->GetCurrency() < PlayerOwes)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "NotEnoughCurrency", "Not enough currency."));
		return false;
	}

	if (VendorInventory->GetCurrency() < VendorOwes)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "VendorCannotAfford", "Vendor cannot afford that."));
		return false;
	}

	bCommittingTransaction = true;

	for (const FProtoInventoryEntry& PendingEntry : PendingBuyEntries)
	{
		if (!VendorInventory->TransferItemTo(PlayerInventory, PendingEntry, PendingEntry.Quantity))
		{
			bCommittingTransaction = false;
			QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "BuyFailed", "Could not buy item."));
			RefreshVendor();
			return false;
		}
	}

	for (const FProtoInventoryEntry& PendingEntry : PendingSellEntries)
	{
		if (!PlayerInventory->TransferItemTo(VendorInventory, PendingEntry, PendingEntry.Quantity))
		{
			bCommittingTransaction = false;
			QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "SellFailed", "Could not sell item."));
			RefreshVendor();
			return false;
		}
	}

	if (PlayerOwes > 0)
	{
		PlayerInventory->RemoveCurrency(PlayerOwes);
		VendorInventory->AddCurrency(PlayerOwes);
	}

	if (VendorOwes > 0)
	{
		VendorInventory->RemoveCurrency(VendorOwes);
		PlayerInventory->AddCurrency(VendorOwes);
	}

	PendingBuyEntries.Reset();
	PendingSellEntries.Reset();
	bCommittingTransaction = false;
	RefreshVendor();
	return true;
}

void UProtoVendorMenu::ShowAcceptConfirmationPopup()
{
	if (!ConfirmationPopupClass)
	{
		CommitTransaction();
		return;
	}

	if (IsValid(ActiveConfirmationPopup))
	{
		ActiveConfirmationPopup->RemoveFromParent();
	}

	ActiveConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), ConfirmationPopupClass);
	if (!IsValid(ActiveConfirmationPopup))
	{
		return;
	}

	ActiveConfirmationPopup->ConfigurePopup(AcceptTransactionMessage, ConfirmText, CancelText);
	ActiveConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleAcceptTransactionConfirmed);
	ActiveConfirmationPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleAcceptTransactionCanceled);
	ActiveConfirmationPopup->AddToViewport(100);
}

void UProtoVendorMenu::ShowVendorQuantityPopup(FProtoInventoryEntry InventoryEntry, bool bIsPlayerItem, int32 Price)
{
	if (!IsValid(InventoryEntry.ItemData))
	{
		return;
	}

	if (InventoryEntry.Quantity <= 1 || !QuantityPopupClass)
	{
		if (bIsPlayerItem)
		{
			if (!RemovePendingItem(PendingBuyEntries, InventoryEntry))
			{
				TryStageSellItem(InventoryEntry, Price);
			}
		}
		else
		{
			if (!RemovePendingItem(PendingSellEntries, InventoryEntry))
			{
				TryStageBuyItem(InventoryEntry, Price);
			}
		}

		RefreshVendor();
		return;
	}

	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
	}

	PendingQuantityVendorEntry = InventoryEntry;
	bPendingQuantityIsPlayerItem = bIsPlayerItem;
	PendingQuantityPrice = Price;
	ActiveQuantityPopup = CreateWidget<UProtoQuantityPopup>(GetOwningPlayer(), QuantityPopupClass);
	if (!IsValid(ActiveQuantityPopup))
	{
		return;
	}

	ActiveQuantityPopup->ConfigurePopup(
		FText::Format(
			bIsPlayerItem
				? NSLOCTEXT("ProtoVendorMenu", "SellQuantityTitle", "Sell how many {0}?")
				: NSLOCTEXT("ProtoVendorMenu", "BuyQuantityTitle", "Buy how many {0}?"),
			InventoryEntry.ItemData->DisplayName),
		1,
		InventoryEntry.Quantity,
		1);
	ActiveQuantityPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleVendorQuantityConfirmed);
	ActiveQuantityPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleVendorQuantityCanceled);
	ActiveQuantityPopup->AddToViewport(100);
}

void UProtoVendorMenu::HandleVendorInventoryChanged()
{
	if (!bCommittingTransaction)
	{
		RefreshVendor();
	}
}

void UProtoVendorMenu::HandlePlayerInventoryChanged()
{
	if (!bCommittingTransaction)
	{
		RefreshVendor();
	}
}

void UProtoVendorMenu::HandleVendorCurrencyChanged(int32 NewCurrency)
{
	(void)NewCurrency;
	if (!bCommittingTransaction)
	{
		RefreshVendor();
	}
}

void UProtoVendorMenu::HandlePlayerCurrencyChanged(int32 NewCurrency)
{
	(void)NewCurrency;
	if (!bCommittingTransaction)
	{
		RefreshVendor();
	}
}

void UProtoVendorMenu::HandleVendorEntryClicked(FProtoInventoryEntry InventoryEntry, bool bIsPlayerItem, int32 Price)
{
	ShowVendorQuantityPopup(InventoryEntry, bIsPlayerItem, Price);
}

void UProtoVendorMenu::HandleResetTransactionButtonClicked()
{
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}

	if (IsValid(ActiveConfirmationPopup))
	{
		ActiveConfirmationPopup->RemoveFromParent();
		ActiveConfirmationPopup = nullptr;
	}

	PendingQuantityVendorEntry = FProtoInventoryEntry();
	PendingQuantityPrice = 0;
	bPendingQuantityIsPlayerItem = false;
	PendingBuyEntries.Reset();
	PendingSellEntries.Reset();
	RefreshVendor();
}

void UProtoVendorMenu::HandleAcceptTransactionButtonClicked()
{
	if (PendingBuyEntries.Num() <= 0 && PendingSellEntries.Num() <= 0)
	{
		QueueVendorMessage(NSLOCTEXT("ProtoVendorMenu", "NoTransaction", "No transaction selected."));
		return;
	}

	ShowAcceptConfirmationPopup();
}

void UProtoVendorMenu::HandleAcceptTransactionConfirmed()
{
	ActiveConfirmationPopup = nullptr;
	CommitTransaction();
}

void UProtoVendorMenu::HandleAcceptTransactionCanceled()
{
	ActiveConfirmationPopup = nullptr;
}

void UProtoVendorMenu::HandleCloseButtonClicked()
{
	if (IsValid(ActiveQuantityPopup))
	{
		ActiveQuantityPopup->RemoveFromParent();
		ActiveQuantityPopup = nullptr;
	}

	if (IsValid(ActiveConfirmationPopup))
	{
		ActiveConfirmationPopup->RemoveFromParent();
		ActiveConfirmationPopup = nullptr;
	}

	PendingQuantityVendorEntry = FProtoInventoryEntry();
	PendingQuantityPrice = 0;
	bPendingQuantityIsPlayerItem = false;
	PendingBuyEntries.Reset();
	PendingSellEntries.Reset();
	OnCloseRequested.Broadcast();
}

void UProtoVendorMenu::HandleVendorQuantityConfirmed(int32 Quantity)
{
	ActiveQuantityPopup = nullptr;

	if (bPendingQuantityIsPlayerItem)
	{
		if (!RemovePendingQuantity(PendingBuyEntries, PendingQuantityVendorEntry, Quantity))
		{
			TryStageSellQuantity(PendingQuantityVendorEntry, PendingQuantityPrice, Quantity);
		}
	}
	else
	{
		if (!RemovePendingQuantity(PendingSellEntries, PendingQuantityVendorEntry, Quantity))
		{
			TryStageBuyQuantity(PendingQuantityVendorEntry, PendingQuantityPrice, Quantity);
		}
	}

	PendingQuantityVendorEntry = FProtoInventoryEntry();
	PendingQuantityPrice = 0;
	bPendingQuantityIsPlayerItem = false;
	RefreshVendor();
}

void UProtoVendorMenu::HandleVendorQuantityCanceled()
{
	PendingQuantityVendorEntry = FProtoInventoryEntry();
	PendingQuantityPrice = 0;
	bPendingQuantityIsPlayerItem = false;
	ActiveQuantityPopup = nullptr;
}
