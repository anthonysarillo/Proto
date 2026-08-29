// Sarillo Creative Co.

#include "UI/Popups/ProtoQuantityPopup.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoQuantityPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(MinusButton))
	{
		MinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMinusButtonClicked);
	}

	if (IsValid(PlusButton))
	{
		PlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlusButtonClicked);
	}

	if (IsValid(ConfirmButton))
	{
		ConfirmButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoQuantityPopup::ConfigurePopup(const FText& NewTitleText, int32 NewMinimumQuantity, int32 NewMaximumQuantity, int32 NewStartingQuantity)
{
	MinimumQuantity = FMath::Max(1, NewMinimumQuantity);
	MaximumQuantity = FMath::Max(MinimumQuantity, NewMaximumQuantity);

	if (IsValid(TitleText))
	{
		TitleText->SetText(NewTitleText);
	}

	SetCurrentQuantity(NewStartingQuantity);
}

void UProtoQuantityPopup::SetCurrentQuantity(int32 NewQuantity)
{
	CurrentQuantity = FMath::Clamp(NewQuantity, MinimumQuantity, MaximumQuantity);
	RefreshQuantityText();
}

void UProtoQuantityPopup::RefreshQuantityText()
{
	if (IsValid(QuantityText))
	{
		QuantityText->SetText(FText::AsNumber(CurrentQuantity));
	}

	if (IsValid(MinusButton))
	{
		MinusButton->SetIsEnabled(CurrentQuantity > MinimumQuantity);
	}

	if (IsValid(PlusButton))
	{
		PlusButton->SetIsEnabled(CurrentQuantity < MaximumQuantity);
	}
}

void UProtoQuantityPopup::HandleMinusButtonClicked()
{
	SetCurrentQuantity(CurrentQuantity - 1);
}

void UProtoQuantityPopup::HandlePlusButtonClicked()
{
	SetCurrentQuantity(CurrentQuantity + 1);
}

void UProtoQuantityPopup::HandleConfirmButtonClicked()
{
	OnConfirmed.Broadcast(CurrentQuantity);
	RemoveFromParent();
}

void UProtoQuantityPopup::HandleCancelButtonClicked()
{
	OnCanceled.Broadcast();
	RemoveFromParent();
}
