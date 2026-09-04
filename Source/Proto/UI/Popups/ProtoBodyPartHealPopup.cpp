// Sarillo Creative Co.

#include "UI/Popups/ProtoBodyPartHealPopup.h"

#include "Components/Button.h"
#include "Components/SlateWrapperTypes.h"

void UProtoBodyPartHealPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(FirstAidKitButton))
	{
		FirstAidKitButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleFirstAidKitButtonClicked);
	}

	if (IsValid(MenderButton))
	{
		MenderButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMenderButtonClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelButtonClicked);
	}
}

void UProtoBodyPartHealPopup::ConfigurePopup(bool bCanUseFirstAidKit, bool bCanUseMender)
{
	if (IsValid(FirstAidKitButton))
	{
		FirstAidKitButton->SetVisibility(bCanUseFirstAidKit ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (IsValid(MenderButton))
	{
		MenderButton->SetVisibility(bCanUseMender ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UProtoBodyPartHealPopup::HandleFirstAidKitButtonClicked()
{
	OnFirstAidKitSelected.Broadcast();
	RemoveFromParent();
}

void UProtoBodyPartHealPopup::HandleMenderButtonClicked()
{
	OnMenderSelected.Broadcast();
	RemoveFromParent();
}

void UProtoBodyPartHealPopup::HandleCancelButtonClicked()
{
	OnCanceledSelected.Broadcast();
	RemoveFromParent();
}
