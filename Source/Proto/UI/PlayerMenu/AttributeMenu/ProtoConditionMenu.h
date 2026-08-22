// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoConditionMenu.generated.h"

class UProgressBar;
class UProtoConditionComponent;
class UTextBlock;

UCLASS()
class PROTO_API UProtoConditionMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetConditionComponent(UProtoConditionComponent* NewConditionComponent);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> HungerBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HungerValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HungerDescriptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ThirstBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ThirstValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ThirstDescriptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ExhaustionBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ExhaustionValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ExhaustionDescriptionText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText HungerDescription = NSLOCTEXT("ProtoConditionMenu", "HungerDescription", "Hunger rises over time. Eat food to lower it.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText ThirstDescription = NSLOCTEXT("ProtoConditionMenu", "ThirstDescription", "Thirst rises over time. Drink to lower it.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText ExhaustionDescription = NSLOCTEXT("ProtoConditionMenu", "ExhaustionDescription", "Exhaustion rises over time. Rest or sleep to lower it.");

	UPROPERTY(Transient)
	TObjectPtr<UProtoConditionComponent> ConditionComponent;

	UFUNCTION()
	void HandleConditionChanged(float Hunger, float Thirst, float Exhaustion);

	void RefreshConditionValues();
	void BindConditionComponent(UProtoConditionComponent* NewConditionComponent);
	void SetConditionDisplay(UProgressBar* ProgressBar, UTextBlock* ValueText, float Value, float MaxValue) const;
};
