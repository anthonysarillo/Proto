// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoMapMenu.h"

#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Locations/ProtoLocationData.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"
#include "UI/PlayerMenu/InfoMenu/ProtoLocationEntry.h"
#include "World/Locations/ProtoLocationTrigger.h"

void UProtoMapMenu::NativeDestruct()
{
	if (IsValid(LocationComponent))
	{
		LocationComponent->OnLocationsChanged.RemoveDynamic(this, &ThisClass::HandleLocationsChanged);
		LocationComponent->OnMapMarkersChanged.RemoveDynamic(this, &ThisClass::HandleMapMarkersChanged);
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
		LocationComponent->OnMapMarkersChanged.RemoveDynamic(this, &ThisClass::HandleMapMarkersChanged);
		LocationComponent->OnCurrentLocationChanged.RemoveDynamic(this, &ThisClass::HandleCurrentLocationChanged);
	}

	LocationComponent = NewLocationComponent;

	if (IsValid(LocationComponent))
	{
		LocationComponent->OnLocationsChanged.AddUniqueDynamic(this, &ThisClass::HandleLocationsChanged);
		LocationComponent->OnMapMarkersChanged.AddUniqueDynamic(this, &ThisClass::HandleMapMarkersChanged);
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
		K2_OnMapMarkersRefreshed(GetMapMarkers());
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

	K2_OnMapMarkersRefreshed(GetMapMarkers());
}

bool UProtoMapMenu::FastTravelToLocation(UProtoLocationData* LocationData)
{
	FText FailureReason;
	if (!CanFastTravelToLocation(LocationData, FailureReason))
	{
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
		{
			ProtoPlayerController->QueueGameplayPopupMessage(FailureReason);
		}
		return false;
	}

	AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer());
	if (IsValid(ProtoPlayerController))
	{
		ProtoPlayerController->PrepareTravelSnapshot();
		ProtoPlayerController->TryAutoSave(EProtoAutoSaveReason::Travel);
		ProtoPlayerController->HidePlayerMenu();
	}

	const FString Options = !LocationData->FastTravelArrivalTag.IsValid()
		? FString()
		: FString::Printf(TEXT("Portal=%s"), *LocationData->FastTravelArrivalTag.ToString());
	UGameplayStatics::OpenLevel(this, LocationData->FastTravelMapName, true, Options);
	return true;
}

bool UProtoMapMenu::FastTravelToSelectedLocation()
{
	return FastTravelToLocation(SelectedLocation.LocationData);
}

bool UProtoMapMenu::CanFastTravelToLocation(UProtoLocationData* LocationData, FText& OutFailureReason) const
{
	if (!IsValid(LocationData))
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "MissingFastTravelLocation", "No location selected.");
		return false;
	}

	if (!IsValid(LocationComponent))
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "MissingLocationComponent", "You cannot fast travel right now.");
		return false;
	}

	if (!LocationComponent->IsLocationDiscovered(LocationData))
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelUndiscovered", "You have not discovered that location.");
		return false;
	}

	if (!LocationData->bCanFastTravel)
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelDisabled", "You cannot fast travel to that location.");
		return false;
	}

	if (LocationData->bIsInterior)
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelToInterior", "You cannot fast travel to an interior.");
		return false;
	}

	const UProtoLocationData* CurrentLocation = LocationComponent->GetCurrentLocation();
	if (CurrentLocation == LocationData)
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelAlreadyHere", "You are already here.");
		return false;
	}

	if (IsValid(CurrentLocation) && CurrentLocation->bIsInterior)
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelFromInterior", "You cannot fast travel from an interior.");
		return false;
	}

	if (LocationData->FastTravelMapName.IsNone())
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelMissingMap", "That location has no fast travel destination.");
		return false;
	}

	const AProtoCharacter* OwningCharacter = Cast<AProtoCharacter>(GetOwningPlayerPawn());
	const UProtoInventoryComponent* InventoryComponent = IsValid(OwningCharacter)
		? OwningCharacter->GetInventoryComponent()
		: nullptr;
	const AProtoPlayerState* ProtoPlayerState = IsValid(OwningCharacter)
		? OwningCharacter->GetPlayerState<AProtoPlayerState>()
		: nullptr;
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetPerkComponent()
		: nullptr;
	if (IsValid(InventoryComponent)
		&& InventoryComponent->IsBackpackFullOrOver()
		&& (!IsValid(PerkComponent) || !PerkComponent->CanFastTravelWhenOverBackpack()))
	{
		OutFailureReason = NSLOCTEXT("ProtoMapMenu", "FastTravelOverBackpack", "You are carrying too much to fast travel.");
		return false;
	}

	OutFailureReason = FText::GetEmpty();
	return true;
}

bool UProtoMapMenu::CanFastTravelToSelectedLocation(FText& OutFailureReason) const
{
	return CanFastTravelToLocation(SelectedLocation.LocationData, OutFailureReason);
}

TArray<FProtoMapMarker> UProtoMapMenu::GetMapMarkers() const
{
	return IsValid(LocationComponent)
		? LocationComponent->GetMapMarkers()
		: TArray<FProtoMapMarker>();
}

TArray<FProtoMapLocationViewData> UProtoMapMenu::BuildMapLocationViewData() const
{
	TArray<FProtoMapLocationViewData> LocationViewData;

	UWorld* World = GetWorld();
	UProtoWorldRegistrySubsystem* RegistrySubsystem = IsValid(World)
		? World->GetSubsystem<UProtoWorldRegistrySubsystem>()
		: nullptr;
	if (!IsValid(LocationComponent) || !IsValid(RegistrySubsystem))
	{
		return LocationViewData;
	}

	UProtoLocationData* CurrentLocation = LocationComponent->GetCurrentLocation();
	for (AProtoLocationTrigger* LocationTrigger : RegistrySubsystem->GetRegisteredLocationTriggers())
	{
		if (!IsValid(LocationTrigger))
		{
			continue;
		}

		UProtoLocationData* LocationData = LocationTrigger->GetLocationData();
		if (!IsValid(LocationData))
		{
			continue;
		}

		FProtoMapLocationViewData ViewData;
		ViewData.LocationData = LocationData;
		ViewData.LocationTrigger = LocationTrigger;
		ViewData.WorldLocation = LocationTrigger->GetActorLocation();
		ViewData.DisplayName = LocationData->DisplayName;
		ViewData.LocationType = LocationData->LocationType;
		ViewData.bDiscovered = LocationComponent->IsLocationDiscovered(LocationData);
		ViewData.bCurrentLocation = CurrentLocation == LocationData;
		ViewData.bCanFastTravel = CanFastTravelToLocation(LocationData, ViewData.FastTravelFailureReason);
		LocationViewData.Add(ViewData);
	}

	return LocationViewData;
}

bool UProtoMapMenu::AddOrUpdatePlayerMapMarker(FName MarkerId, FVector WorldLocation, FText DisplayName)
{
	return IsValid(LocationComponent)
		? LocationComponent->AddOrUpdateMapMarker(MarkerId, WorldLocation, DisplayName)
		: false;
}

bool UProtoMapMenu::RemovePlayerMapMarker(FName MarkerId)
{
	return IsValid(LocationComponent)
		? LocationComponent->RemoveMapMarker(MarkerId)
		: false;
}

void UProtoMapMenu::ClearPlayerMapMarkers()
{
	if (IsValid(LocationComponent))
	{
		LocationComponent->ClearMapMarkers();
	}
}

void UProtoMapMenu::HandleLocationsChanged()
{
	RefreshLocations();
}

void UProtoMapMenu::HandleMapMarkersChanged()
{
	K2_OnMapMarkersRefreshed(GetMapMarkers());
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
