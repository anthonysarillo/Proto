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

	if (bIsInterior && bCanFastTravel)
	{
		Warnings.Add(NSLOCTEXT("ProtoLocationValidation", "InteriorFastTravel", "Interior locations should have bCanFastTravel disabled."));
	}

	if (bCanFastTravel && FastTravelMapName.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoLocationValidation", "MissingFastTravelMap", "Fast travel locations need a FastTravelMapName."));
	}

	return Warnings;
}
