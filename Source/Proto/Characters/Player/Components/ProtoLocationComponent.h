// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Locations/ProtoLocationData.h"
#include "ProtoLocationComponent.generated.h"

class UProtoLocationData;

USTRUCT(BlueprintType)
struct FProtoDiscoveredLocation
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location")
	TObjectPtr<UProtoLocationData> LocationData = nullptr;
};

USTRUCT(BlueprintType)
struct FProtoMapMarker
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Map")
	FName MarkerId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Map")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Map")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Map")
	bool bEnabled = true;
};

USTRUCT(BlueprintType)
struct FProtoSavedLocationState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Location|Save")
	TArray<TSoftObjectPtr<UProtoLocationData>> DiscoveredLocations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Location|Save")
	TSoftObjectPtr<UProtoLocationData> CurrentLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Location|Save")
	TArray<FProtoMapMarker> MapMarkers;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FProtoLocationsChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FProtoMapMarkersChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FProtoCurrentLocationChanged, UProtoLocationData*, CurrentLocation);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoLocationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoLocationComponent();

	UFUNCTION(BlueprintCallable, Category="Proto|Location")
	bool DiscoverLocation(UProtoLocationData* LocationData);

	UFUNCTION(BlueprintCallable, Category="Proto|Location")
	bool MarkLocationDiscovered(UProtoLocationData* LocationData, bool bSetAsCurrentLocation = false);

	UFUNCTION(BlueprintCallable, Category="Proto|Location")
	bool SetCurrentLocation(UProtoLocationData* LocationData);

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	bool IsLocationDiscovered(UProtoLocationData* LocationData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	TArray<FProtoDiscoveredLocation> GetDiscoveredLocations() const { return DiscoveredLocations; }

	UFUNCTION(BlueprintPure, Category="Proto|Map")
	TArray<FProtoMapMarker> GetMapMarkers() const { return MapMarkers; }

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	UProtoLocationData* GetCurrentLocation() const { return CurrentLocation; }

	UFUNCTION(BlueprintCallable, Category="Proto|Map")
	bool AddOrUpdateMapMarker(FName MarkerId, FVector WorldLocation, FText DisplayName);

	UFUNCTION(BlueprintCallable, Category="Proto|Map")
	bool RemoveMapMarker(FName MarkerId);

	UFUNCTION(BlueprintCallable, Category="Proto|Map")
	void ClearMapMarkers();

	UFUNCTION(BlueprintPure, Category="Proto|Location|Save")
	FProtoSavedLocationState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Location|Save")
	void ApplySaveData(const FProtoSavedLocationState& SaveData);

	UPROPERTY(BlueprintAssignable, Category="Proto|Location")
	FProtoLocationsChanged OnLocationsChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Map")
	FProtoMapMarkersChanged OnMapMarkersChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Location")
	FProtoCurrentLocationChanged OnCurrentLocationChanged;

private:
	UPROPERTY(Transient)
	TArray<FProtoDiscoveredLocation> DiscoveredLocations;

	UPROPERTY(Transient)
	TArray<FProtoMapMarker> MapMarkers;

	UPROPERTY(Transient)
	TObjectPtr<UProtoLocationData> CurrentLocation = nullptr;

	UProtoLocationData* ResolveSavedLocationData(const TSoftObjectPtr<UProtoLocationData>& SavedLocationData) const;
	void QueueLocationDiscoveredPopup(UProtoLocationData* LocationData) const;
};
