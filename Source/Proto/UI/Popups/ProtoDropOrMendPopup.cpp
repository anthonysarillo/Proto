// Sarillo Creative Co.

#include "UI/Popups/ProtoDropOrMendPopup.h"

#include "Components/Button.h"
#include "Components/SlateWrapperTypes.h"

void UProtoDropOrMendPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(DropButton))
	{
		DropButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDropButtonClicked);
	}

	if (IsValid(MendButton))
	{
		MendButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMendButtonClicked);
	}

	if (IsValid(AddToSlotButton))
	{
		AddToSlotButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAddToSlotButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoDropOrMendPopup::ConfigurePopup(bool bNewCanMend, bool bNewCanAddToSlot)
{
	if (IsValid(MendButton))
	{
		MendButton->SetVisibility(bNewCanMend ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (IsValid(AddToSlotButton))
	{
		AddToSlotButton->SetVisibility(bNewCanAddToSlot ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UProtoDropOrMendPopup::HandleDropButtonClicked()
{
	OnDropSelected.Broadcast();
	RemoveFromParent();
}

void UProtoDropOrMendPopup::HandleMendButtonClicked()
{
	OnMendSelected.Broadcast();
	RemoveFromParent();
}

void UProtoDropOrMendPopup::HandleAddToSlotButtonClicked()
{
	OnAddToSlotSelected.Broadcast();
	RemoveFromParent();
}

void UProtoDropOrMendPopup::HandleCancelButtonClicked()
{
	OnCanceledSelected.Broadcast();
	RemoveFromParent();
}
