// Sarillo Creative Co.

#include "Contact/ProtoContactableData.h"

TArray<FText> UProtoContactableData::ValidateData() const
{
	TArray<FText> Warnings;

	if (ContactableId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoContactValidation", "MissingContactableId", "ContactableId is None."));
	}

	if (ContactableType == EProtoContactableType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoContactValidation", "MissingContactableType", "ContactableType is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoContactValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (bCanContact && ActionText.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoContactValidation", "MissingActionText", "bCanContact is true but ActionText is empty."));
	}

	return Warnings;
}

