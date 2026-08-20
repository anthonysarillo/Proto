// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "ProtoMapMenu.generated.h"

class UProtoLocationComponent;
class UProtoLocationEntry;
class UScrollBox;
class UTextBlock;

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
	void HandleCurrentLocationChanged(UProtoLocationData* CurrentLocation);

	UFUNCTION()
	void HandleLocationEntryClicked(FProtoDiscoveredLocation Location);

	void SetSelectedLocation(const FProtoDiscoveredLocation& Location);
	void ClearSelectedLocation();
	void RefreshSelectedLocationInfo();
	FText GetLocationTypeText(EProtoLocationType LocationType) const;
};
