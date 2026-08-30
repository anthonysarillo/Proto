// Sarillo Creative Co.

#include "UI/Popups/ProtoReadablePopup.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoReadablePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoReadablePopup::ConfigureReadable(const FText& NewTitleText, const FText& NewBodyText)
{
	if (IsValid(TitleText))
	{
		TitleText->SetText(NewTitleText);
	}

	if (IsValid(BodyText))
	{
		BodyText->SetText(NewBodyText);
	}
}

void UProtoReadablePopup::HandleCloseButtonClicked()
{
	OnReadableClosed.Broadcast();
	RemoveFromParent();
}
