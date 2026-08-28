// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerStart.h"
#include "GameplayTagContainer.h"
#include "ProtoTravelArrivalPoint.generated.h"

UCLASS()
class PROTO_API AProtoTravelArrivalPoint : public APlayerStart
{
	GENERATED_BODY()

public:
	explicit AProtoTravelArrivalPoint(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintPure, Category="Proto|Travel")
	FGameplayTag GetArrivalTag() const { return ArrivalTag; }

	virtual void OnConstruction(const FTransform& Transform) override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Travel", meta=(AllowPrivateAccess="true"))
	FGameplayTag ArrivalTag;
};
