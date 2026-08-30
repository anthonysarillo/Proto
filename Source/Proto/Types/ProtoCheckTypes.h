// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoCheckTypes.generated.h"

class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoHumanCheck
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks")
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks", meta=(ClampMin="1", ClampMax="10"))
	int32 RequiredValue = 1;
};

USTRUCT(BlueprintType)
struct FProtoTalentCheck
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks", meta=(ClampMin="1", ClampMax="100"))
	int32 RequiredValue = 1;
};

USTRUCT(BlueprintType)
struct FProtoCheckRoute
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks")
	FText RouteName = FText::GetEmpty();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks")
	TArray<FProtoHumanCheck> HumanChecks;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Checks")
	TArray<FProtoTalentCheck> TalentChecks;
};
