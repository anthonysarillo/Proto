// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoRewardTypes.generated.h"

class UProtoEventData;
class UProtoItemData;
class UProtoPerkData;
class UProtoTribeData;

USTRUCT(BlueprintType)
struct FProtoRewardItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward|Item")
	TObjectPtr<UProtoItemData> ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward|Item", meta=(ClampMin="1"))
	int32 Quantity = 1;
};

USTRUCT(BlueprintType)
struct FProtoRewardHonorDelta
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward|Honor")
	TObjectPtr<UProtoTribeData> TribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward|Honor", meta=(ClampMin="-100", ClampMax="100"))
	int32 HonorDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoRewardBundle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward", meta=(ClampMin="0"))
	int32 ExperienceGained = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward")
	int32 CurrencyDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward")
	TArray<FProtoRewardItem> ItemsGiven;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward", meta=(ClampMin="-1000", ClampMax="1000"))
	int32 RespectDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward")
	TArray<FProtoRewardHonorDelta> HonorDeltas;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward")
	TObjectPtr<UProtoPerkData> PerkGiven = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward")
	TObjectPtr<UProtoEventData> EventToRecord = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Reward|Player")
	bool bFullyHealPlayer = false;

	bool HasAnyReward() const
	{
		return ExperienceGained > 0
			|| CurrencyDelta != 0
			|| !ItemsGiven.IsEmpty()
			|| RespectDelta != 0
			|| !HonorDeltas.IsEmpty()
			|| PerkGiven != nullptr
			|| EventToRecord != nullptr
			|| bFullyHealPlayer;
	}
};
