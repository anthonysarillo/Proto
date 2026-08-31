// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoQuickSlotPopup.generated.h"

class UButton;
class UProtoInventoryComponent;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoQuickSlotPopupSlotSelected, int32, SlotIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoQuickSlotPopupCanceled);

UCLASS()
class PROTO_API UProtoQuickSlotPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigureQuickSlots(UProtoInventoryComponent* InventoryComponent);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoQuickSlotPopupSlotSelected OnSlotSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoQuickSlotPopupCanceled OnCanceled;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuickSlot1Button;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuickSlot2Button;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuickSlot3Button;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> QuickSlot4Button;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot1Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot2Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot3Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot4Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	void ConfigureSlotText(int32 SlotIndex, UTextBlock* SlotText, UProtoInventoryComponent* InventoryComponent) const;
	void SelectSlot(int32 SlotIndex);

	UFUNCTION()
	void HandleQuickSlot1ButtonClicked();

	UFUNCTION()
	void HandleQuickSlot2ButtonClicked();

	UFUNCTION()
	void HandleQuickSlot3ButtonClicked();

	UFUNCTION()
	void HandleQuickSlot4ButtonClicked();

	UFUNCTION()
	void HandleCancelButtonClicked();
};
