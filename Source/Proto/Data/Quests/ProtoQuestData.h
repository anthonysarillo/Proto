// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Rewards/ProtoRewardTypes.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoQuestData.generated.h"

UENUM(BlueprintType)
enum class EProtoQuestType : uint8
{
	Tutorial,
	Main,
	Tribe,
	Side,
	Unmarked
};

UENUM(BlueprintType)
enum class EProtoQuestStageResult : uint8
{
	None,
	QuestFinished,
	QuestFailed
};

USTRUCT(BlueprintType)
struct FProtoQuestStage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest", meta=(ClampMin="0"))
	int32 StageNumber = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	FGameplayTag CompletionEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	EProtoQuestStageResult StageResult = EProtoQuestStageResult::None;
};

UCLASS(BlueprintType)
class PROTO_API UProtoQuestData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Quest|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	FName QuestId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	FText QuestName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	EProtoQuestType QuestType = EProtoQuestType::Side;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest")
	TArray<FProtoQuestStage> Stages;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest|Rewards", meta=(ClampMin="0"))
	int32 ExperienceReward = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Quest|Rewards")
	FProtoRewardBundle RewardBundle;

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	FProtoQuestStage GetFirstStage() const;

	UFUNCTION(BlueprintPure, Category="Proto|Quest")
	bool HasValidFirstStage() const;

	const FProtoQuestStage* FindStageByNumber(int32 StageNumber) const;
	const FProtoQuestStage* FindNextStageAfter(int32 StageNumber) const;
	int32 GetFirstStageNumber() const;
};
