// Sarillo Creative Co.


#include "Characters/Player/Components/ProtoLocationComponent.h"

#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"

UProtoLocationComponent::UProtoLocationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UProtoLocationComponent::DiscoverLocation(UProtoLocationData* LocationData)
{
	if (!IsValid(LocationData) || LocationData->LocationId.IsNone())
	{
		return false;
	}

	if (IsLocationDiscovered(LocationData))
	{
		SetCurrentLocation(LocationData);
		return false;
	}

	FProtoDiscoveredLocation DiscoveredLocation;
	DiscoveredLocation.LocationData = LocationData;
	DiscoveredLocations.Add(DiscoveredLocation);

	SetCurrentLocation(LocationData);
	QueueLocationDiscoveredPopup(LocationData);

	if (LocationData->ExperienceReward > 0)
	{
		if (AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
		{
			AProtoPlayerState* ProtoPlayerState = OwningPlayer->GetPlayerState<AProtoPlayerState>();
			UProtoProgressionComponent* ProgressionComponent = IsValid(ProtoPlayerState)
				? ProtoPlayerState->GetProgressionComponent()
				: nullptr;

			if (IsValid(ProgressionComponent))
			{
				const int32 PreviousPlayerLevel = ProgressionComponent->GetPlayerLevel();
				const int32 PreviousExperience = ProgressionComponent->GetCurrentExperience();
				const int32 PreviousExperienceRequiredForCurrentLevel = ProgressionComponent->GetExperienceRequiredForCurrentLevel();
				const int32 PreviousExperienceRequiredForNextLevel = ProgressionComponent->GetExperienceToNextLevel();
				const int32 ModifiedExperienceReward = ProgressionComponent->CalculateExperienceGain(LocationData->ExperienceReward);

				ProgressionComponent->AddExperience(LocationData->ExperienceReward);

				if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
				{
					PlayerController->ShowExperiencePopup(
						ModifiedExperienceReward,
						PreviousPlayerLevel,
						PreviousExperience,
						PreviousExperienceRequiredForCurrentLevel,
						PreviousExperienceRequiredForNextLevel,
						ProgressionComponent->GetPlayerLevel(),
						ProgressionComponent->GetCurrentExperience(),
						ProgressionComponent->GetExperienceRequiredForCurrentLevel(),
						ProgressionComponent->GetExperienceToNextLevel());
				}
			}
		}
	}

	OnLocationsChanged.Broadcast();
	return true;
}

bool UProtoLocationComponent::MarkLocationDiscovered(UProtoLocationData* LocationData, bool bSetAsCurrentLocation)
{
	if (!IsValid(LocationData) || LocationData->LocationId.IsNone())
	{
		return false;
	}

	if (IsLocationDiscovered(LocationData))
	{
		if (bSetAsCurrentLocation)
		{
			SetCurrentLocation(LocationData);
		}
		return false;
	}

	FProtoDiscoveredLocation DiscoveredLocation;
	DiscoveredLocation.LocationData = LocationData;
	DiscoveredLocations.Add(DiscoveredLocation);

	if (bSetAsCurrentLocation)
	{
		SetCurrentLocation(LocationData);
	}

	OnLocationsChanged.Broadcast();
	return true;
}

bool UProtoLocationComponent::SetCurrentLocation(UProtoLocationData* LocationData)
{
	if (CurrentLocation == LocationData)
	{
		return false;
	}

	CurrentLocation = LocationData;
	OnCurrentLocationChanged.Broadcast(CurrentLocation);
	return true;
}

bool UProtoLocationComponent::IsLocationDiscovered(UProtoLocationData* LocationData) const
{
	if (!IsValid(LocationData))
	{
		return false;
	}

	for (const FProtoDiscoveredLocation& DiscoveredLocation : DiscoveredLocations)
	{
		if (DiscoveredLocation.LocationData == LocationData)
		{
			return true;
		}
	}

	return false;
}

bool UProtoLocationComponent::AddOrUpdateMapMarker(FName MarkerId, FVector WorldLocation, FText DisplayName)
{
	if (MarkerId.IsNone())
	{
		return false;
	}

	for (FProtoMapMarker& MapMarker : MapMarkers)
	{
		if (MapMarker.MarkerId == MarkerId)
		{
			MapMarker.WorldLocation = WorldLocation;
			MapMarker.DisplayName = DisplayName;
			MapMarker.bEnabled = true;
			OnMapMarkersChanged.Broadcast();
			return true;
		}
	}

	FProtoMapMarker NewMapMarker;
	NewMapMarker.MarkerId = MarkerId;
	NewMapMarker.WorldLocation = WorldLocation;
	NewMapMarker.DisplayName = DisplayName;
	NewMapMarker.bEnabled = true;
	MapMarkers.Add(NewMapMarker);

	OnMapMarkersChanged.Broadcast();
	return true;
}

bool UProtoLocationComponent::RemoveMapMarker(FName MarkerId)
{
	if (MarkerId.IsNone())
	{
		return false;
	}

	const int32 RemovedCount = MapMarkers.RemoveAll([MarkerId](const FProtoMapMarker& MapMarker)
	{
		return MapMarker.MarkerId == MarkerId;
	});

	if (RemovedCount > 0)
	{
		OnMapMarkersChanged.Broadcast();
		return true;
	}

	return false;
}

void UProtoLocationComponent::ClearMapMarkers()
{
	if (MapMarkers.IsEmpty())
	{
		return;
	}

	MapMarkers.Reset();
	OnMapMarkersChanged.Broadcast();
}

FProtoSavedLocationState UProtoLocationComponent::MakeSaveData() const
{
	FProtoSavedLocationState SaveData;
	SaveData.CurrentLocation = CurrentLocation.Get();
	SaveData.MapMarkers = MapMarkers;

	for (const FProtoDiscoveredLocation& DiscoveredLocation : DiscoveredLocations)
	{
		if (IsValid(DiscoveredLocation.LocationData))
		{
			SaveData.DiscoveredLocations.Add(DiscoveredLocation.LocationData.Get());
		}
	}

	return SaveData;
}

void UProtoLocationComponent::ApplySaveData(const FProtoSavedLocationState& SaveData)
{
	DiscoveredLocations.Reset();
	MapMarkers = SaveData.MapMarkers;
	CurrentLocation = nullptr;

	for (const TSoftObjectPtr<UProtoLocationData>& SavedLocationData : SaveData.DiscoveredLocations)
	{
		UProtoLocationData* LocationData = ResolveSavedLocationData(SavedLocationData);
		if (!IsValid(LocationData))
		{
			continue;
		}

		FProtoDiscoveredLocation DiscoveredLocation;
		DiscoveredLocation.LocationData = LocationData;
		DiscoveredLocations.Add(DiscoveredLocation);
	}

	UProtoLocationData* SavedCurrentLocation = ResolveSavedLocationData(SaveData.CurrentLocation);
	CurrentLocation = IsLocationDiscovered(SavedCurrentLocation) ? SavedCurrentLocation : nullptr;

	OnCurrentLocationChanged.Broadcast(CurrentLocation);
	OnLocationsChanged.Broadcast();
	OnMapMarkersChanged.Broadcast();
}

UProtoLocationData* UProtoLocationComponent::ResolveSavedLocationData(const TSoftObjectPtr<UProtoLocationData>& SavedLocationData) const
{
	if (SavedLocationData.IsNull())
	{
		return nullptr;
	}

	UProtoLocationData* LocationData = SavedLocationData.Get();
	if (IsValid(LocationData))
	{
		return LocationData;
	}

	TSoftObjectPtr<UProtoLocationData> LocationDataToLoad = SavedLocationData;
	return LocationDataToLoad.LoadSynchronous();
}

void UProtoLocationComponent::QueueLocationDiscoveredPopup(UProtoLocationData* LocationData) const
{
	if (!IsValid(LocationData))
	{
		return;
	}

	if (const AProtoPlayer* OwningPlayer = Cast<AProtoPlayer>(GetOwner()))
	{
		if (AProtoPlayerController* PlayerController = OwningPlayer->GetProtoPlayerController())
		{
			PlayerController->QueueLocationDiscoveredPopup(LocationData->DisplayName);
		}
	}
}
