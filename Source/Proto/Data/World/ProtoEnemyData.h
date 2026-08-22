// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Types/ProtoEnemyTypes.h"
#include "ProtoEnemyData.generated.h"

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
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Progression", meta=(ClampMin="0"))
	int32 ExperienceReward = 0;
};
