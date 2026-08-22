// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ProtoPlayerState.generated.h"

class UProtoProgressionComponent;
class UProtoConditionComponent;

UCLASS()
class PROTO_API AProtoPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AProtoPlayerState();

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoProgressionComponent* GetProgressionComponent() const { return ProgressionComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|PlayerState|Components")
	UProtoConditionComponent* GetConditionComponent() const { return ConditionComponent; }

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|PlayerState|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoConditionComponent> ConditionComponent;
};
