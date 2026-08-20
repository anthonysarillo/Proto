// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoLocationEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/Locations/ProtoLocationData.h"

void UProtoLocationEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(LocationButton))
	{
		LocationButton->IsFocusable = false;
		LocationButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLocationButtonClicked);
	}
}

void UProtoLocationEntry::SetLocation(const FProtoDiscoveredLocation& NewLocation, bool bIsCurrentLocation)
{
	Location = NewLocation;
	bCurrentLocation = bIsCurrentLocation;

	if (IsValid(LocationNameText))
	{
		LocationNameText->SetText(IsValid(Location.LocationData)
			? Location.LocationData->DisplayName
			: NSLOCTEXT("ProtoLocationEntry", "MissingLocationName", "Missing Location"));
	}

	if (IsValid(LocationTypeText))
	{
		LocationTypeText->SetText(GetLocationTypeText());
	}

	SetRenderOpacity(bCurrentLocation ? 1.f : 0.75f);
}

void UProtoLocationEntry::HandleLocationButtonClicked()
{
	OnLocationEntryClicked.Broadcast(Location);
}

FText UProtoLocationEntry::GetLocationTypeText() const
{
	if (!IsValid(Location.LocationData))
	{
		return FText::GetEmpty();
	}

	switch (Location.LocationData->LocationType)
	{
	case EProtoLocationType::Tribe:
		return NSLOCTEXT("ProtoLocationEntry", "LocationTypeTribe", "Tribe");
	case EProtoLocationType::Town:
		return NSLOCTEXT("ProtoLocationEntry", "LocationTypeTown", "Town");
	case EProtoLocationType::Individual:
		return NSLOCTEXT("ProtoLocationEntry", "LocationTypeIndividual", "Individual");
	case EProtoLocationType::Unmarked:
		return NSLOCTEXT("ProtoLocationEntry", "LocationTypeUnmarked", "Unmarked");
	default:
		return FText::GetEmpty();
	}
}
