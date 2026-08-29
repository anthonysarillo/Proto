// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoEnemyTypes.h"
#include "ProtoEnemyData.generated.h"

class UProtoAppearanceData;
class UProtoEventData;

UCLASS(BlueprintType)
class PROTO_API UProtoEnemyData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Enemy|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FName EnemyId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	EProtoEnemyType EnemyType = EProtoEnemyType::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FGameplayTag TribeTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Appearance")
	TObjectPtr<UProtoAppearanceData> AppearanceData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards")
	bool bAwardExperienceOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards", meta=(ClampMin="0", EditCondition="bAwardExperienceOnDeath"))
	int32 ExperienceReward = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards")
	bool bAwardCurrencyOnDeath = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards", meta=(ClampMin="0", EditCondition="bAwardCurrencyOnDeath"))
	int32 CurrencyReward = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Events")
	TObjectPtr<UProtoEventData> EventToRecordWhenDamagedByPlayer = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Events")
	TObjectPtr<UProtoEventData> EventToRecordWhenKilledByPlayer = nullptr;
};
