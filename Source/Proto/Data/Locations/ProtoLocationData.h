// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoLocationData.generated.h"

UENUM(BlueprintType)
enum class EProtoLocationType : uint8
{
	Tribe,
	Town,
	Individual,
	Unmarked
};

UCLASS(BlueprintType)
class PROTO_API UProtoLocationData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Location|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location")
	FName LocationId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location")
	EProtoLocationType LocationType = EProtoLocationType::Unmarked;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location")
	bool bCanFastTravel = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location|Travel")
	bool bIsInterior = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location|Travel")
	FName FastTravelMapName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location|Travel")
	FGameplayTag FastTravelArrivalTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Location|Rewards", meta=(ClampMin="0"))
	int32 ExperienceReward = 0;
};
