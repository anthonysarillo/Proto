// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoTribeData.generated.h"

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
	int32 SortOrder = 0;
};
