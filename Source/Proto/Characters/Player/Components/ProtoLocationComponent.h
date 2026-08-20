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
struct FProtoSavedLocationState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Location|Save")
	TArray<TSoftObjectPtr<UProtoLocationData>> DiscoveredLocations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Location|Save")
	TSoftObjectPtr<UProtoLocationData> CurrentLocation;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FProtoLocationsChanged);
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
	bool SetCurrentLocation(UProtoLocationData* LocationData);

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	bool IsLocationDiscovered(UProtoLocationData* LocationData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	TArray<FProtoDiscoveredLocation> GetDiscoveredLocations() const { return DiscoveredLocations; }

	UFUNCTION(BlueprintPure, Category="Proto|Location")
	UProtoLocationData* GetCurrentLocation() const { return CurrentLocation; }

	UFUNCTION(BlueprintPure, Category="Proto|Location|Save")
	FProtoSavedLocationState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Location|Save")
	void ApplySaveData(const FProtoSavedLocationState& SaveData);

	UPROPERTY(BlueprintAssignable, Category="Proto|Location")
	FProtoLocationsChanged OnLocationsChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Location")
	FProtoCurrentLocationChanged OnCurrentLocationChanged;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Location", meta=(AllowPrivateAccess="true"))
	TArray<FProtoDiscoveredLocation> DiscoveredLocations;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Location", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoLocationData> CurrentLocation = nullptr;

	UProtoLocationData* ResolveSavedLocationData(const TSoftObjectPtr<UProtoLocationData>& SavedLocationData) const;
	void QueueLocationDiscoveredPopup(UProtoLocationData* LocationData) const;
};
