// Sarillo Creative Co.

#include "UI/Popups/ProtoQuickSlotPopup.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoItemData.h"

void UProtoQuickSlotPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(QuickSlot1Button))
	{
		QuickSlot1Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuickSlot1ButtonClicked);
	}

	if (IsValid(QuickSlot2Button))
	{
		QuickSlot2Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuickSlot2ButtonClicked);
	}

	if (IsValid(QuickSlot3Button))
	{
		QuickSlot3Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuickSlot3ButtonClicked);
	}

	if (IsValid(QuickSlot4Button))
	{
		QuickSlot4Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuickSlot4ButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoQuickSlotPopup::ConfigureQuickSlots(UProtoInventoryComponent* InventoryComponent)
{
	ConfigureSlotText(0, QuickSlot1Text, InventoryComponent);
	ConfigureSlotText(1, QuickSlot2Text, InventoryComponent);
	ConfigureSlotText(2, QuickSlot3Text, InventoryComponent);
	ConfigureSlotText(3, QuickSlot4Text, InventoryComponent);
}

void UProtoQuickSlotPopup::ConfigureSlotText(int32 SlotIndex, UTextBlock* SlotText, UProtoInventoryComponent* InventoryComponent) const
{
	if (!IsValid(SlotText))
	{
		return;
	}

	const UProtoItemData* SlotItemData = IsValid(InventoryComponent)
		? InventoryComponent->GetQuickSlotItem(SlotIndex)
		: nullptr;
	if (IsValid(SlotItemData))
	{
		SlotText->SetText(SlotItemData->DisplayName);
		return;
	}

	SlotText->SetText(FText::AsNumber(SlotIndex + 1));
}

void UProtoQuickSlotPopup::SelectSlot(int32 SlotIndex)
{
	OnSlotSelected.Broadcast(SlotIndex);
	RemoveFromParent();
}

void UProtoQuickSlotPopup::HandleQuickSlot1ButtonClicked()
{
	SelectSlot(0);
}

void UProtoQuickSlotPopup::HandleQuickSlot2ButtonClicked()
{
	SelectSlot(1);
}

void UProtoQuickSlotPopup::HandleQuickSlot3ButtonClicked()
{
	SelectSlot(2);
}

void UProtoQuickSlotPopup::HandleQuickSlot4ButtonClicked()
{
	SelectSlot(3);
}

void UProtoQuickSlotPopup::HandleCancelButtonClicked()
{
	OnCanceled.Broadcast();
	RemoveFromParent();
}
