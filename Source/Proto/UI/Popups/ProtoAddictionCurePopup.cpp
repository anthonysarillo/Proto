// Sarillo Creative Co.

#include "UI/Popups/ProtoAddictionCurePopup.h"

#include "Components/Button.h"

void UProtoAddictionCurePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(MendButton))
	{
		MendButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMendButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoAddictionCurePopup::HandleMendButtonClicked()
{
	OnMendSelected.Broadcast();
	RemoveFromParent();
}

void UProtoAddictionCurePopup::HandleCancelButtonClicked()
{
	OnCanceledSelected.Broadcast();
	RemoveFromParent();
}
