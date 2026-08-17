// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoStatHeader.generated.h"

class UTextBlock;

UCLASS()
class PROTO_API UProtoStatHeader : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetBackpackStats(float Backpack, float BackpackMax);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetCurrency(int32 Currency);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> BackpackText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CurrencyText;
};
