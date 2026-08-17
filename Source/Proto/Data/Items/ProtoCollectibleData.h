// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoCollectibleData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoCollectibleData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoCollectibleData();

	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Collectible")
	EProtoCollectibleItemType CollectibleItemType = EProtoCollectibleItemType::None;
};
