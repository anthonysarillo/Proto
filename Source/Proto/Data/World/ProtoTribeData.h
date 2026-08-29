// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoTribeData.generated.h"

UENUM(BlueprintType)
enum class EProtoTribeDefaultAttitude : uint8
{
	Neutral,
	Friendly,
	Hostile
};

UCLASS(BlueprintType)
class PROTO_API UProtoTribeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Tribe|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe")
	FName TribeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe")
	FGameplayTag TribeTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe")
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Relations")
	EProtoTribeDefaultAttitude DefaultPlayerAttitude = EProtoTribeDefaultAttitude::Neutral;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Relations")
	TArray<TObjectPtr<UProtoTribeData>> AlliedTribes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Relations")
	TArray<TObjectPtr<UProtoTribeData>> HostileTribes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Crime")
	bool bMembersReportCrimes = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Crime")
	bool bMembersAnswerCrimes = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Vendors", meta=(ClampMin="0.01"))
	float LovedVendorPriceMultiplier = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Vendors", meta=(ClampMin="0.01"))
	float LikedVendorPriceMultiplier = 0.95f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Vendors", meta=(ClampMin="0.01"))
	float NeutralVendorPriceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Vendors", meta=(ClampMin="0.01"))
	float DislikedVendorPriceMultiplier = 1.15f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe|Vendors", meta=(ClampMin="0.01"))
	float HatedVendorPriceMultiplier = 1.35f;
};
