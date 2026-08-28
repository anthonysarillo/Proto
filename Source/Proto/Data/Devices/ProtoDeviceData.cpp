// Sarillo Creative Co.

#include "Data/Devices/ProtoDeviceData.h"

#include "Data/Attributes/ProtoTalentData.h"

TArray<FText> UProtoDeviceData::ValidateData() const
{
	TArray<FText> Warnings;

	if (DeviceId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoDeviceValidation", "MissingDeviceId", "DeviceId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoDeviceValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (Options.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoDeviceValidation", "MissingOptions", "Device has no options."));
	}

	TSet<FName> UsedOptionIds;
	for (const FProtoDeviceOption& Option : Options)
	{
		if (Option.OptionId.IsNone())
		{
			Warnings.Add(NSLOCTEXT("ProtoDeviceValidation", "MissingOptionId", "An option has no OptionId."));
		}
		else if (UsedOptionIds.Contains(Option.OptionId))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoDeviceValidation", "DuplicateOptionId", "Duplicate OptionId: {0}."),
				FText::FromName(Option.OptionId)));
		}
		else
		{
			UsedOptionIds.Add(Option.OptionId);
		}

		if (Option.OptionText.IsEmpty())
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoDeviceValidation", "MissingOptionText", "Option {0} has empty OptionText."),
				FText::FromName(Option.OptionId)));
		}

		if (Option.bRequiresTalentCheck && !IsValid(Option.RequiredTalent))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoDeviceValidation", "MissingTalent", "Option {0} requires a talent check but RequiredTalent is not set."),
				FText::FromName(Option.OptionId)));
		}

		if (Option.bRequiresHumanCheck && Option.RequiredHumanValue < 1)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoDeviceValidation", "BadHumanRequirement", "Option {0} has an invalid RequiredHumanValue."),
				FText::FromName(Option.OptionId)));
		}
	}

	return Warnings;
}
