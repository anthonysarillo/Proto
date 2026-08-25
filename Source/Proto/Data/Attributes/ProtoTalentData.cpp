// Sarillo Creative Co.

#include "Data/Attributes/ProtoTalentData.h"

TArray<FText> UProtoTalentData::ValidateData() const
{
	TArray<FText> Warnings;

	if (TalentId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoTalentValidation", "MissingTalentId", "TalentId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoTalentValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (StartingValue < 5 || StartingValue > 100)
	{
		Warnings.Add(NSLOCTEXT("ProtoTalentValidation", "InvalidStartingValue", "StartingValue must be between 5 and 100."));
	}

	return Warnings;
}
