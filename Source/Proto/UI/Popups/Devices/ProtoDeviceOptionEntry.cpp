// Sarillo Creative Co.

#include "UI/Popups/Devices/ProtoDeviceOptionEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UProtoDeviceOptionEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(OptionButton))
	{
		OptionButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleOptionClicked);
	}
}

void UProtoDeviceOptionEntry::SetDeviceOption(FName NewOptionId, const FText& NewOptionText, const FText& NewRequirementText, bool bNewCanUseOption, bool bNewUsed)
{
	OptionId = NewOptionId;

	if (IsValid(OptionText))
	{
		OptionText->SetText(NewOptionText);
	}

	if (IsValid(RequirementText))
	{
		RequirementText->SetText(NewRequirementText);
		RequirementText->SetVisibility(NewRequirementText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(OptionButton))
	{
		OptionButton->SetIsEnabled(bNewCanUseOption && !bNewUsed);
	}
}

void UProtoDeviceOptionEntry::HandleOptionClicked()
{
	if (!OptionId.IsNone())
	{
		OnOptionClicked.Broadcast(OptionId);
	}
}
