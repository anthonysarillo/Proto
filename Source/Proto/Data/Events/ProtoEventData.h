// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Rewards/ProtoRewardTypes.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoEventData.generated.h"

class UProtoTribeData;

USTRUCT(BlueprintType)
struct FProtoEventHonorDelta
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Honor")
	TObjectPtr<UProtoTribeData> TribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Honor", meta=(ClampMin="-100", ClampMax="100"))
	int32 HonorDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoEventChallengeReport
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Challenge")
	FName Requirement = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Challenge", meta=(ClampMin="1"))
	int32 Amount = 1;
};

UCLASS(BlueprintType)
class PROTO_API UProtoEventData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Event|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FName EventId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FGameplayTag EventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Rules")
	bool bRecordOnlyOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Rules", meta=(EditCondition="bRecordOnlyOnce"))
	bool bRecordOncePerTarget = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Respect", meta=(ClampMin="-1000", ClampMax="1000"))
	int32 RespectDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Honor")
	TArray<FProtoEventHonorDelta> HonorDeltas;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Reward")
	FProtoRewardBundle Reward;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Challenge")
	TArray<FProtoEventChallengeReport> ChallengeReports;
};
