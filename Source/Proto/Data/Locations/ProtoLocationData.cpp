// Sarillo Creative Co.


#include "Data/Locations/ProtoLocationData.h"

TArray<FText> UProtoLocationData::ValidateData() const
{
	TArray<FText> Warnings;

	if (LocationId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoLocationValidation", "MissingLocationId", "LocationId is None."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoLocationValidation", "MissingDisplayName", "DisplayName is empty."));
	}

	if (LocationType == EProtoLocationType::Unmarked && bCanFastTravel)
	{
		Warnings.Add(NSLOCTEXT("ProtoLocationValidation", "UnmarkedFastTravel", "Unmarked locations should usually have bCanFastTravel disabled."));
	}

	return Warnings;
}
