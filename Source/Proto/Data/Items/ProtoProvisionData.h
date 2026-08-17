// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Data/Items/ProtoItemData.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoProvisionData.generated.h"

UCLASS(BlueprintType)
class PROTO_API UProtoProvisionData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoProvisionData();

	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision")
	EProtoProvisionItemType ProvisionItemType = EProtoProvisionItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Provision|Dependency")
	bool bCanCauseDependency = false;
};
