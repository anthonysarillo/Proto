// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Data/Rewards/ProtoRewardTypes.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ProtoDeviceData.generated.h"

class UProtoEventData;
class UProtoQuestData;
class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoDeviceOption
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FName OptionId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FText OptionText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FText ResultText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	bool bClosesDevice = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	bool bOneTimeUse = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks")
	bool bRequiresHumanCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks", meta=(EditCondition="bRequiresHumanCheck"))
	EProtoHumanAttribute RequiredHumanAttribute = EProtoHumanAttribute::Acumen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks", meta=(EditCondition="bRequiresHumanCheck", ClampMin="1", ClampMax="10"))
	int32 RequiredHumanValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks")
	bool bRequiresTalentCheck = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks", meta=(EditCondition="bRequiresTalentCheck"))
	TObjectPtr<UProtoTalentData> RequiredTalent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks", meta=(EditCondition="bRequiresTalentCheck", ClampMin="1", ClampMax="100"))
	int32 RequiredTalentValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Checks")
	FText FailureText = NSLOCTEXT("ProtoDevice", "DefaultRequirementFailure", "You do not meet the requirements.");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Events")
	TObjectPtr<UProtoEventData> EventToRecord = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Quest")
	TObjectPtr<UProtoQuestData> QuestToStart = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Quest")
	TObjectPtr<UProtoQuestData> QuestToAdvance = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Quest")
	FGameplayTag QuestEventTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device|Rewards")
	FProtoRewardBundle RewardBundle;
};

UCLASS(BlueprintType)
class PROTO_API UProtoDeviceData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Device|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FName DeviceId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FText DisplayName = NSLOCTEXT("ProtoDevice", "DefaultDeviceName", "Device");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	FText OpeningText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Device")
	TArray<FProtoDeviceOption> Options;
};
