// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoVendorMenu.generated.h"

class AActor;
class AProtoCharacter;
class UButton;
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
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(Transient)
	TObjectPtr<AActor> VendorActor;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> BuyingCharacter;

	UProtoInventoryComponent* GetVendorInventory() const;
	UProtoInventoryComponent* GetPlayerInventory() const;
	int32 CalculateBuyPrice(const FProtoInventoryEntry& InventoryEntry) const;
	int32 CalculateSellPrice(const FProtoInventoryEntry& InventoryEntry) const;
	void AddEntryToScrollBox(UScrollBox* ScrollBox, const FProtoInventoryEntry& InventoryEntry, bool bIsPlayerItem, int32 Price);
	void QueueVendorMessage(const FText& Message) const;
	bool TryBuyItem(const FProtoInventoryEntry& InventoryEntry, int32 Price);
	bool TrySellItem(const FProtoInventoryEntry& InventoryEntry, int32 Price);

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
	void HandleCloseButtonClicked();
};
