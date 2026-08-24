// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Data/Rewards/ProtoRewardTypes.h"
#include "ProtoRewardFunctionLibrary.generated.h"

UCLASS()
class PROTO_API UProtoRewardFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Reward")
	static bool ApplyRewardBundle(AActor* RewardReceiver, const FProtoRewardBundle& RewardBundle, AActor* InstigatorActor = nullptr, AActor* TargetActor = nullptr);
};
