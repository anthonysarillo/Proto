// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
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
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Respect", meta=(ClampMin="-1000", ClampMax="1000"))
	int32 RespectDelta = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Event|Honor")
	TArray<FProtoEventHonorDelta> HonorDeltas;
};
