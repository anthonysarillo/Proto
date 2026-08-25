// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoTalentData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoTalentData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Talent|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent")
	FName TalentId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent", meta=(ClampMin="5", ClampMax="100"))
	int32 StartingValue = 5;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Talent")
	int32 SortOrder = 0;
};
