// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoResourceData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoResourceData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoResourceData();

	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Resource")
	EProtoResourceItemType ResourceItemType = EProtoResourceItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Resource|Ammo")
	EProtoAmmoItemType AmmoItemType = EProtoAmmoItemType::None;
};
