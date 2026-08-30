// Sarillo Creative Co.

#include "UI/Popups/ProtoDropOrMendPopup.h"

#include "Components/Button.h"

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

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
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

void UProtoDropOrMendPopup::HandleCancelButtonClicked()
{
	OnCanceledSelected.Broadcast();
	RemoveFromParent();
}
