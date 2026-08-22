// Sarillo Creative Co.

#include "Data/World/ProtoTribeData.h"

TArray<FText> UProtoTribeData::ValidateData() const
{
	TArray<FText> Warnings;

	if (TribeId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "MissingTribeId", "TribeId is not set."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoTribeData", "MissingDisplayName", "DisplayName is empty."));
	}

	return Warnings;
}
