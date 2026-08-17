// Sarillo Creative Co.

#include "UI/Popups/ProtoConfirmationPopup.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoConfirmationPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(ConfirmButton))
	{
		ConfirmButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoConfirmationPopup::ConfigurePopup(const FText& NewMessageText, const FText& NewConfirmText, const FText& NewCancelText)
{
	if (IsValid(MessageText))
	{
		MessageText->SetText(NewMessageText);
	}

	if (IsValid(ConfirmButtonText))
	{
		ConfirmButtonText->SetText(NewConfirmText);
	}

	if (IsValid(CancelButtonText))
	{
		CancelButtonText->SetText(NewCancelText);
	}
}

void UProtoConfirmationPopup::HandleConfirmButtonClicked()
{
	OnConfirmed.Broadcast();
	RemoveFromParent();
}

void UProtoConfirmationPopup::HandleCancelButtonClicked()
{
	OnCanceled.Broadcast();
	RemoveFromParent();
}
