// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "ProtoLocationEntry.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoLocationEntryClicked, FProtoDiscoveredLocation, Location);

UCLASS()
class PROTO_API UProtoLocationEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Map")
	void SetLocation(const FProtoDiscoveredLocation& NewLocation, bool bIsCurrentLocation);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Map")
	FOnProtoLocationEntryClicked OnLocationEntryClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> LocationButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LocationTypeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LocationNameText;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map", meta=(AllowPrivateAccess="true"))
	FProtoDiscoveredLocation Location;

	UPROPERTY(BlueprintReadOnly, Category="Proto|UI|Map", meta=(AllowPrivateAccess="true"))
	bool bCurrentLocation = false;

	UFUNCTION()
	void HandleLocationButtonClicked();

	FText GetLocationTypeText() const;
};
