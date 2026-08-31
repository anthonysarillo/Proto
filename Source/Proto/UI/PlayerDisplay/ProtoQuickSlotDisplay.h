// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoQuickSlotDisplay.generated.h"

class AProtoPlayer;
class UBorder;
class UProtoInventoryComponent;
class UTextBlock;

UCLASS()
class PROTO_API UProtoQuickSlotDisplay : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuickSlots")
	void SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuickSlots")
	void RefreshQuickSlotDisplay();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuickSlots")
	void SetHiddenForConversation(bool bNewHiddenForConversation);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> QuickSlot1Border;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> QuickSlot2Border;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> QuickSlot3Border;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> QuickSlot4Border;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot1Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot2Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot3Text;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> QuickSlot4Text;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> OwningProtoPlayer = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> BoundInventoryComponent = nullptr;

	bool bHiddenForConversation = false;

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleQuickSlotsChanged();

	void BindInventoryDelegates();
	void UnbindInventoryDelegates();
	void RefreshSlotText(int32 SlotIndex, UTextBlock* SlotText) const;
	void SetSlotWidgetsVisibility(ESlateVisibility NewVisibility);
};
