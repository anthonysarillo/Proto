// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoQuickSlotDisplay.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Items/ProtoProvisionData.h"
#include "Data/Items/ProtoWeaponData.h"

void UProtoQuickSlotDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::HitTestInvisible);
	RefreshQuickSlotDisplay();
}

void UProtoQuickSlotDisplay::NativeDestruct()
{
	UnbindInventoryDelegates();

	Super::NativeDestruct();
}

void UProtoQuickSlotDisplay::SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer)
{
	if (OwningProtoPlayer == NewOwningProtoPlayer)
	{
		RefreshQuickSlotDisplay();
		return;
	}

	UnbindInventoryDelegates();
	OwningProtoPlayer = NewOwningProtoPlayer;
	BindInventoryDelegates();
	RefreshQuickSlotDisplay();
}

void UProtoQuickSlotDisplay::RefreshQuickSlotDisplay()
{
	if (bHiddenForConversation)
	{
		SetSlotWidgetsVisibility(ESlateVisibility::Collapsed);
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);
	SetSlotWidgetsVisibility(ESlateVisibility::HitTestInvisible);

	RefreshSlotText(0, QuickSlot1Text);
	RefreshSlotText(1, QuickSlot2Text);
	RefreshSlotText(2, QuickSlot3Text);
	RefreshSlotText(3, QuickSlot4Text);
}

void UProtoQuickSlotDisplay::SetHiddenForConversation(bool bNewHiddenForConversation)
{
	bHiddenForConversation = bNewHiddenForConversation;
	RefreshQuickSlotDisplay();
}

void UProtoQuickSlotDisplay::HandleInventoryChanged()
{
	RefreshQuickSlotDisplay();
}

void UProtoQuickSlotDisplay::HandleQuickSlotsChanged()
{
	RefreshQuickSlotDisplay();
}

void UProtoQuickSlotDisplay::BindInventoryDelegates()
{
	BoundInventoryComponent = IsValid(OwningProtoPlayer) ? OwningProtoPlayer->GetInventoryComponent() : nullptr;
	if (!IsValid(BoundInventoryComponent))
	{
		return;
	}

	BoundInventoryComponent->OnInventoryChanged.AddUniqueDynamic(this, &ThisClass::HandleInventoryChanged);
	BoundInventoryComponent->OnQuickSlotsChanged.AddUniqueDynamic(this, &ThisClass::HandleQuickSlotsChanged);
}

void UProtoQuickSlotDisplay::UnbindInventoryDelegates()
{
	if (!IsValid(BoundInventoryComponent))
	{
		return;
	}

	BoundInventoryComponent->OnInventoryChanged.RemoveDynamic(this, &ThisClass::HandleInventoryChanged);
	BoundInventoryComponent->OnQuickSlotsChanged.RemoveDynamic(this, &ThisClass::HandleQuickSlotsChanged);
	BoundInventoryComponent = nullptr;
}

void UProtoQuickSlotDisplay::RefreshSlotText(int32 SlotIndex, UTextBlock* SlotText) const
{
	if (!IsValid(SlotText))
	{
		return;
	}

	if (!IsValid(BoundInventoryComponent))
	{
		SlotText->SetText(FText::GetEmpty());
		return;
	}

	UProtoItemData* SlotItemData = BoundInventoryComponent->GetQuickSlotItem(SlotIndex);
	if (!IsValid(SlotItemData))
	{
		SlotText->SetText(FText::GetEmpty());
		return;
	}

	FProtoInventoryEntry InventoryEntry;
	if (!BoundInventoryComponent->GetInventoryEntry(SlotItemData, InventoryEntry))
	{
		SlotText->SetText(FText::GetEmpty());
		return;
	}

	if (Cast<UProtoWeaponData>(SlotItemData))
	{
		SlotText->SetText(SlotItemData->DisplayName);
		return;
	}

	if (Cast<UProtoProvisionData>(SlotItemData))
	{
		SlotText->SetText(FText::Format(
			NSLOCTEXT("ProtoQuickSlotDisplay", "ProvisionQuickSlotFormat", "{0} x{1}"),
			SlotItemData->DisplayName,
			FText::AsNumber(InventoryEntry.Quantity)));
		return;
	}

	SlotText->SetText(FText::GetEmpty());
}

void UProtoQuickSlotDisplay::SetSlotWidgetsVisibility(ESlateVisibility NewVisibility)
{
	if (IsValid(QuickSlot1Border))
	{
		QuickSlot1Border->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot2Border))
	{
		QuickSlot2Border->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot3Border))
	{
		QuickSlot3Border->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot4Border))
	{
		QuickSlot4Border->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot1Text))
	{
		QuickSlot1Text->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot2Text))
	{
		QuickSlot2Text->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot3Text))
	{
		QuickSlot3Text->SetVisibility(NewVisibility);
	}

	if (IsValid(QuickSlot4Text))
	{
		QuickSlot4Text->SetVisibility(NewVisibility);
	}
}
