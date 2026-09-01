// Sarillo Creative Co.

#include "UI/Popups/ProtoUnpackSpecPopup.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoUnpackSpecPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(UnpackButton))
	{
		UnpackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleUnpackClicked);
		UnpackButton->IsFocusable = false;
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelClicked);
		CancelButton->IsFocusable = false;
	}

	if (IsValid(UnpackButtonText))
	{
		UnpackButtonText->SetText(UnpackButtonLabel);
	}

	if (IsValid(CancelButtonText))
	{
		CancelButtonText->SetText(CancelButtonLabel);
	}
}

void UProtoUnpackSpecPopup::ConfigurePopup(const FText& SpecName)
{
	if (IsValid(MessageText))
	{
		MessageText->SetText(FText::Format(
			NSLOCTEXT("ProtoUnpackSpecPopup", "UnpackSpecMessage", "Unpack {0}?"),
			SpecName));
	}

	if (IsValid(UnpackButtonText))
	{
		UnpackButtonText->SetText(UnpackButtonLabel);
	}

	if (IsValid(CancelButtonText))
	{
		CancelButtonText->SetText(CancelButtonLabel);
	}
}

void UProtoUnpackSpecPopup::HandleUnpackClicked()
{
	OnUnpackSelected.Broadcast();
	RemoveFromParent();
}

void UProtoUnpackSpecPopup::HandleCancelClicked()
{
	OnCanceledSelected.Broadcast();
	RemoveFromParent();
}
