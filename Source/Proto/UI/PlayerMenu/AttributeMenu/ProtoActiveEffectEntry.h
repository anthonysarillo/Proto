// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoActiveEffectEntry.generated.h"

class UTextBlock;

UCLASS()
class PROTO_API UProtoActiveEffectEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetActiveEffectText(const FText& EffectName, const FText& DurationText);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EffectNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EffectDurationText;
};
