// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoVendorMenu.generated.h"

class AActor;
class AProtoCharacter;
class UButton;
class UProtoConfirmationPopup;
class UProtoQuantityPopup;
class UProtoTalentData;
class UProtoVendorData;
class UScrollBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnProtoVendorEntryClicked, FProtoInventoryEntry, InventoryEntry, bool, bIsPlayerItem, int32, Price);

UCLASS()
class PROTO_API UProtoVendorEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Vendor")
	void SetVendorEntry(const FProtoInventoryEntry& NewInventoryEntry, bool bNewIsPlayerItem, int32 NewPrice);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Vendor")
	FOnProtoVendorEntryClicked OnVendorEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuantityText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PriceText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Vendor", meta=(AllowPrivateAccess="true"))
	FProtoInventoryEntry InventoryEntry;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Vendor", meta=(AllowPrivateAccess="true"))
	bool bIsPlayerItem = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Vendor", meta=(AllowPrivateAccess="true"))
	int32 Price = 0;

	UFUNCTION()
	void HandleEntryButtonClicked();
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoVendorMenuCloseRequested);

UCLASS()
class PROTO_API UProtoVendorMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Vendor")
	void SetVendorContext(AActor* NewVendorActor, AProtoCharacter* NewBuyingCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Vendor")
	void RefreshVendor();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Vendor")
	FOnProtoVendorMenuCloseRequested OnCloseRequested;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor")
	TSubclassOf<UProtoVendorEntryWidget> VendorEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor")
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor")
	TSubclassOf<UProtoQuantityPopup> QuantityPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Pricing", meta=(ClampMin="0"))
	float BuyPriceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Pricing", meta=(ClampMin="0"))
	float SellPriceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	FMargin VendorEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	TEnumAsByte<EHorizontalAlignment> VendorEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	TEnumAsByte<EVerticalAlignment> VendorEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	FMargin PlayerEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	TEnumAsByte<EHorizontalAlignment> PlayerEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Entries")
	TEnumAsByte<EVerticalAlignment> PlayerEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Confirmation")
	FText AcceptTransactionMessage = NSLOCTEXT("ProtoVendorMenu", "AcceptTransactionMessage", "Accept this transaction?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Confirmation")
	FText ConfirmText = NSLOCTEXT("ProtoVendorMenu", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Vendor|Confirmation")
	FText CancelText = NSLOCTEXT("ProtoVendorMenu", "CancelText", "No");

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> VendorTitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> VendorCurrencyText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PlayerCurrencyText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> VendorItemScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> PlayerItemScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ResetTransactionButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AcceptTransactionButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(Transient)
	TObjectPtr<AActor> VendorActor;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> BuyingCharacter;

	UPROPERTY(Transient)
	TArray<FProtoInventoryEntry> PendingBuyEntries;

	UPROPERTY(Transient)
	TArray<FProtoInventoryEntry> PendingSellEntries;

	UPROPERTY(Transient)
	FProtoInventoryEntry PendingQuantityVendorEntry;

	UPROPERTY(Transient)
	bool bPendingQuantityIsPlayerItem = false;

	UPROPERTY(Transient)
	int32 PendingQuantityPrice = 0;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuantityPopup> ActiveQuantityPopup;

	UPROPERTY(Transient)
	TObjectPtr<UProtoConfirmationPopup> ActiveConfirmationPopup;

	bool bCommittingTransaction = false;

	UProtoInventoryComponent* GetVendorInventory() const;
	UProtoInventoryComponent* GetPlayerInventory() const;
	UProtoVendorData* GetVendorData() const;
	int32 GetPlayerTradeValue(const UProtoTalentData* TradeTalent) const;
	float GetTradeBuyPriceMultiplier() const;
	float GetTradeSellPriceMultiplier() const;
	float GetVendorTribeBuyPriceMultiplier() const;
	float GetVendorTribeSellPriceMultiplier() const;
	float GetRespectBuyPriceMultiplier() const;
	float GetRespectSellPriceMultiplier() const;
	int32 CalculateBuyPrice(const FProtoInventoryEntry& InventoryEntry) const;
	int32 CalculateSellPrice(const FProtoInventoryEntry& InventoryEntry) const;
	int32 CalculatePendingBuyTotal() const;
	int32 CalculatePendingSellTotal() const;
	int32 GetPendingQuantityForItem(const TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry) const;
	bool RemovePendingItem(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry);
	bool RemovePendingQuantity(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity);
	void AddPendingItem(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry);
	void AddPendingQuantity(TArray<FProtoInventoryEntry>& PendingEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity);
	static void AddOrMergeDisplayEntry(TArray<FProtoInventoryEntry>& DisplayEntries, const FProtoInventoryEntry& InventoryEntry);
	static void RemoveDisplayQuantity(TArray<FProtoInventoryEntry>& DisplayEntries, const FProtoInventoryEntry& InventoryEntry, int32 Quantity);
	void AddEntryToScrollBox(UScrollBox* ScrollBox, const FProtoInventoryEntry& InventoryEntry, bool bIsPlayerItem, int32 Price);
	void QueueVendorMessage(const FText& Message) const;
	bool TryStageBuyItem(const FProtoInventoryEntry& InventoryEntry, int32 Price);
	bool TryStageSellItem(const FProtoInventoryEntry& InventoryEntry, int32 Price);
	bool TryStageBuyQuantity(const FProtoInventoryEntry& InventoryEntry, int32 Price, int32 Quantity);
	bool TryStageSellQuantity(const FProtoInventoryEntry& InventoryEntry, int32 Price, int32 Quantity);
	bool CommitTransaction();
	void ShowAcceptConfirmationPopup();
	void ShowVendorQuantityPopup(FProtoInventoryEntry InventoryEntry, bool bIsPlayerItem, int32 Price);

	UFUNCTION()
	void HandleVendorInventoryChanged();

	UFUNCTION()
	void HandlePlayerInventoryChanged();

	UFUNCTION()
	void HandleVendorCurrencyChanged(int32 NewCurrency);

	UFUNCTION()
	void HandlePlayerCurrencyChanged(int32 NewCurrency);

	UFUNCTION()
	void HandleVendorEntryClicked(FProtoInventoryEntry InventoryEntry, bool bIsPlayerItem, int32 Price);

	UFUNCTION()
	void HandleResetTransactionButtonClicked();

	UFUNCTION()
	void HandleAcceptTransactionButtonClicked();

	UFUNCTION()
	void HandleAcceptTransactionConfirmed();

	UFUNCTION()
	void HandleAcceptTransactionCanceled();

	UFUNCTION()
	void HandleCloseButtonClicked();

	UFUNCTION()
	void HandleVendorQuantityConfirmed(int32 Quantity);

	UFUNCTION()
	void HandleVendorQuantityCanceled();
};
