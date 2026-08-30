// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "ProtoMapMenu.generated.h"

class UProtoLocationComponent;
class UProtoLocationEntry;
class AProtoLocationTrigger;
class UScrollBox;
class UTextBlock;

USTRUCT(BlueprintType)
struct FProtoMapLocationViewData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	TObjectPtr<UProtoLocationData> LocationData = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	TObjectPtr<AProtoLocationTrigger> LocationTrigger = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	EProtoLocationType LocationType = EProtoLocationType::Unmarked;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	bool bDiscovered = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	bool bCurrentLocation = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	bool bCanFastTravel = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map")
	FText FastTravelFailureReason;
};

UCLASS()
class PROTO_API UProtoMapMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	void SetLocationComponent(UProtoLocationComponent* NewLocationComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	void RefreshLocations();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map|Travel")
	bool FastTravelToLocation(UProtoLocationData* LocationData);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map|Travel")
	bool FastTravelToSelectedLocation();

	UFUNCTION(BlueprintPure, Category="Proto|UI|Map|Travel")
	bool CanFastTravelToLocation(UProtoLocationData* LocationData, FText& OutFailureReason) const;

	UFUNCTION(BlueprintPure, Category="Proto|UI|Map|Travel")
	bool CanFastTravelToSelectedLocation(FText& OutFailureReason) const;

	UFUNCTION(BlueprintPure, Category="Proto|UI|Map")
	TArray<FProtoMapMarker> GetMapMarkers() const;

	UFUNCTION(BlueprintPure, Category="Proto|UI|Map")
	TArray<FProtoMapLocationViewData> BuildMapLocationViewData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	bool AddOrUpdatePlayerMapMarker(FName MarkerId, FVector WorldLocation, FText DisplayName);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	bool RemovePlayerMapMarker(FName MarkerId);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	void ClearPlayerMapMarkers();

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|Map", meta=(DisplayName="On Map Markers Refreshed"))
	void K2_OnMapMarkersRefreshed(const TArray<FProtoMapMarker>& MapMarkers);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Map")
	TSubclassOf<UProtoLocationEntry> LocationEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Map|Entries")
	FMargin LocationEntryPadding = FMargin(0.f);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> LocationScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedLocationNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedLocationTypeText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoLocationComponent> LocationComponent;

	UPROPERTY(Transient)
	FProtoDiscoveredLocation SelectedLocation;

	UFUNCTION()
	void HandleLocationsChanged();

	UFUNCTION()
	void HandleMapMarkersChanged();

	UFUNCTION()
	void HandleCurrentLocationChanged(UProtoLocationData* CurrentLocation);

	UFUNCTION()
	void HandleLocationEntryClicked(FProtoDiscoveredLocation Location);

	void SetSelectedLocation(const FProtoDiscoveredLocation& Location);
	void ClearSelectedLocation();
	void RefreshSelectedLocationInfo();
	FText GetLocationTypeText(EProtoLocationType LocationType) const;
};
