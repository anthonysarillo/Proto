// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoCraftingMenu.generated.h"

class AProtoCraftingStation;
class AProtoPlayer;
class UButton;
class UImage;
class UProtoCraftingComponent;
class UProtoCraftingSpecData;
class UProtoCraftingSpecEntry;
class UProtoInventoryComponent;
class UProtoQuantityPopup;
class UScrollBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoCraftingMenuCloseRequested);

UCLASS()
class PROTO_API UProtoCraftingMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Crafting")
	void OpenCraftingMenu(AProtoCraftingStation* NewCraftingStation, AProtoPlayer* NewPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Crafting")
	void CloseCraftingMenu();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Crafting")
	FOnProtoCraftingMenuCloseRequested OnCloseRequested;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> SpecScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> SelectedSpecImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedSpecNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedSpecDescriptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> IngredientText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CraftButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CraftButtonText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CloseButtonText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoCraftingSpecEntry> CraftingSpecEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoQuantityPopup> QuantityPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	FMargin SpecEntryPadding = FMargin(0.f, 0.f, 0.f, 4.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EHorizontalAlignment> SpecEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Crafting", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EVerticalAlignment> SpecEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCraftingStation> CraftingStation = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> Player = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoCraftingSpecData> SelectedSpecData = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoCraftingSpecData> PendingCraftQuantitySpecData = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoQuantityPopup> ActiveQuantityPopup = nullptr;

	UFUNCTION()
	void HandleCraftClicked();

	UFUNCTION()
	void HandleCloseClicked();

	UFUNCTION()
	void HandleSpecSelected(UProtoCraftingSpecData* SpecData);

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleCraftingSpecsChanged();

	UFUNCTION()
	void HandleCraftQuantityConfirmed(int32 Quantity);

	UFUNCTION()
	void HandleCraftQuantityCanceled();

	void RebuildSpecList();
	void RefreshSelectedSpec();
	bool CraftSelectedSpecQuantity(int32 Quantity);
	void ShowCraftQuantityPopup(UProtoCraftingSpecData* SpecData, int32 MaxCraftQuantity);
	UProtoCraftingComponent* GetCraftingComponent() const;
	UProtoInventoryComponent* GetPlayerInventoryComponent() const;
	FText MakeRequirementText(UProtoCraftingSpecData* SpecData) const;
	FText MakeIngredientText(UProtoCraftingSpecData* SpecData, bool& bOutHasAllIngredients) const;
	void QueueCraftingMessage(const FText& Message) const;
};
