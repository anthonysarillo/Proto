// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "ProtoLootMenu.generated.h"

class AProtoCharacter;
class AActor;
class UProtoEnemyData;
class UButton;
class UProtoQuantityPopup;
class UScrollBox;
class UTextBlock;

UENUM(BlueprintType)
enum class EProtoLootEntryType : uint8
{
	Item,
	Currency
};

USTRUCT(BlueprintType)
struct FProtoLootEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Loot")
	EProtoLootEntryType EntryType = EProtoLootEntryType::Item;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Loot")
	FProtoInventoryEntry InventoryEntry;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Loot", meta=(ClampMin="0"))
	int32 CurrencyAmount = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoLootEntryClicked, FProtoLootEntry, LootEntry);

UCLASS()
class PROTO_API UProtoLootEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Loot")
	void SetLootEntry(const FProtoLootEntry& NewLootEntry);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Loot")
	FOnProtoLootEntryClicked OnLootEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EntryNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuantityText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Loot", meta=(AllowPrivateAccess="true"))
	FProtoLootEntry LootEntry;

	UFUNCTION()
	void HandleEntryButtonClicked();
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoLootMenuCloseRequested);

UCLASS()
class PROTO_API UProtoLootMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Loot")
	void SetLootContext(AActor* NewLootSource, AProtoCharacter* NewLootingCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Loot")
	void RefreshLoot();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Loot")
	FOnProtoLootMenuCloseRequested OnCloseRequested;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot")
	TSubclassOf<UProtoLootEntryWidget> LootEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Entries")
	FMargin LootEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Entries")
	TEnumAsByte<EHorizontalAlignment> LootEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Entries")
	TEnumAsByte<EVerticalAlignment> LootEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot")
	TSubclassOf<UProtoQuantityPopup> QuantityPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Stealing")
	FName StealthTalentId = TEXT("Stealth");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Stealing", meta=(ClampMin="0", ClampMax="1"))
	float MinimumStealSuccessChance = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Loot|Stealing", meta=(ClampMin="0", ClampMax="1"))
	float MaximumStealSuccessChance = 0.95f;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LootTitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> LootScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> TakeAllButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(Transient)
	TObjectPtr<AActor> LootSource;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> LootingCharacter;

	UPROPERTY(Transient)
	FProtoLootEntry PendingLootEntry;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuantityPopup> ActiveQuantityPopup;

	UProtoInventoryComponent* GetLootSourceInventory() const;
	UProtoInventoryComponent* GetLootingInventory() const;
	bool IsStealingFromLivingCharacter() const;
	bool CanTakeLootFromCurrentSource();
	float CalculateStealSuccessChance() const;
	void ReportLivingTheftIfNeeded() const;
	void NotifyLivingTheftTargetCaughtPlayer() const;
	void ShowLootQuantityPopup(FProtoLootEntry LootEntry, int32 MaximumQuantity);
	void TakeLootEntryQuantity(const FProtoLootEntry& LootEntry, int32 Quantity);
	void ReportLootTheftIfNeeded() const;
	void ReportCorpseLootTheftIfNeeded(const UProtoEnemyData* EnemyData) const;
	void CloseIfEmpty();
	void DisableLootSourceContactIfEmpty() const;

	UFUNCTION()
	void HandleTakeAllButtonClicked();

	UFUNCTION()
	void HandleCloseButtonClicked();

	UFUNCTION()
	void HandleLootEntryClicked(FProtoLootEntry LootEntry);

	UFUNCTION()
	void HandleLootSourceInventoryChanged();

	UFUNCTION()
	void HandleLootQuantityConfirmed(int32 Quantity);

	UFUNCTION()
	void HandleLootQuantityCanceled();
};
