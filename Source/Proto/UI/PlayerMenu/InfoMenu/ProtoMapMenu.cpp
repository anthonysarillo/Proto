// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoMapMenu.h"

#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Locations/ProtoLocationData.h"
#include "UI/PlayerMenu/InfoMenu/ProtoLocationEntry.h"

void UProtoMapMenu::NativeDestruct()
{
	if (IsValid(LocationComponent))
	{
		LocationComponent->OnLocationsChanged.RemoveDynamic(this, &ThisClass::HandleLocationsChanged);
		LocationComponent->OnCurrentLocationChanged.RemoveDynamic(this, &ThisClass::HandleCurrentLocationChanged);
	}

	Super::NativeDestruct();
}

void UProtoMapMenu::SetLocationComponent(UProtoLocationComponent* NewLocationComponent)
{
	if (LocationComponent == NewLocationComponent)
	{
		RefreshLocations();
		return;
	}

	if (IsValid(LocationComponent))
	{
		LocationComponent->OnLocationsChanged.RemoveDynamic(this, &ThisClass::HandleLocationsChanged);
		LocationComponent->OnCurrentLocationChanged.RemoveDynamic(this, &ThisClass::HandleCurrentLocationChanged);
	}

	LocationComponent = NewLocationComponent;

	if (IsValid(LocationComponent))
	{
		LocationComponent->OnLocationsChanged.AddUniqueDynamic(this, &ThisClass::HandleLocationsChanged);
		LocationComponent->OnCurrentLocationChanged.AddUniqueDynamic(this, &ThisClass::HandleCurrentLocationChanged);
	}

	RefreshLocations();
}

void UProtoMapMenu::RefreshLocations()
{
	if (!IsValid(LocationScrollBox))
	{
		return;
	}

	LocationScrollBox->ClearChildren();
	SelectedLocation = FProtoDiscoveredLocation();

	if (!IsValid(LocationComponent) || !LocationEntryClass)
	{
		ClearSelectedLocation();
		return;
	}

	UProtoLocationData* CurrentLocation = LocationComponent->GetCurrentLocation();
	const TArray<FProtoDiscoveredLocation> DiscoveredLocations = LocationComponent->GetDiscoveredLocations();

	for (const FProtoDiscoveredLocation& Location : DiscoveredLocations)
	{
		if (!IsValid(Location.LocationData))
		{
			continue;
		}

		UProtoLocationEntry* LocationEntry = CreateWidget<UProtoLocationEntry>(GetOwningPlayer(), LocationEntryClass);
		if (!IsValid(LocationEntry))
		{
			continue;
		}

		const bool bIsCurrentLocation = CurrentLocation == Location.LocationData;
		LocationEntry->SetLocation(Location, bIsCurrentLocation);
		LocationEntry->OnLocationEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleLocationEntryClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(LocationScrollBox->AddChild(LocationEntry)))
		{
			EntrySlot->SetPadding(LocationEntryPadding);
		}

		if (bIsCurrentLocation)
		{
			SelectedLocation = Location;
		}
	}

	if (IsValid(SelectedLocation.LocationData))
	{
		RefreshSelectedLocationInfo();
	}
	else if (DiscoveredLocations.Num() > 0)
	{
		SetSelectedLocation(DiscoveredLocations[0]);
	}
	else
	{
		ClearSelectedLocation();
	}
}

void UProtoMapMenu::HandleLocationsChanged()
{
	RefreshLocations();
}

void UProtoMapMenu::HandleCurrentLocationChanged(UProtoLocationData* CurrentLocation)
{
	RefreshLocations();
}

void UProtoMapMenu::HandleLocationEntryClicked(FProtoDiscoveredLocation Location)
{
	SetSelectedLocation(Location);
}

void UProtoMapMenu::SetSelectedLocation(const FProtoDiscoveredLocation& Location)
{
	SelectedLocation = Location;
	RefreshSelectedLocationInfo();
}

void UProtoMapMenu::ClearSelectedLocation()
{
	SelectedLocation = FProtoDiscoveredLocation();
	RefreshSelectedLocationInfo();
}

void UProtoMapMenu::RefreshSelectedLocationInfo()
{
	const UProtoLocationData* LocationData = SelectedLocation.LocationData;

	if (IsValid(SelectedLocationNameText))
	{
		SelectedLocationNameText->SetText(IsValid(LocationData) ? LocationData->DisplayName : FText::GetEmpty());
	}

	if (IsValid(SelectedLocationTypeText))
	{
		SelectedLocationTypeText->SetText(IsValid(LocationData) ? GetLocationTypeText(LocationData->LocationType) : FText::GetEmpty());
	}
}

FText UProtoMapMenu::GetLocationTypeText(EProtoLocationType LocationType) const
{
	switch (LocationType)
	{
	case EProtoLocationType::Tribe:
		return NSLOCTEXT("ProtoMapMenu", "LocationTypeTribe", "Tribe");
	case EProtoLocationType::Town:
		return NSLOCTEXT("ProtoMapMenu", "LocationTypeTown", "Town");
	case EProtoLocationType::Individual:
		return NSLOCTEXT("ProtoMapMenu", "LocationTypeIndividual", "Individual");
	case EProtoLocationType::Unmarked:
		return NSLOCTEXT("ProtoMapMenu", "LocationTypeUnmarked", "Unmarked");
	default:
		return FText::GetEmpty();
	}
}
