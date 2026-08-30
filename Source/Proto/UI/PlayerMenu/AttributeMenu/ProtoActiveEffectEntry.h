// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoActiveEffectEntry.generated.h"

class UProtoProvisionData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoActiveEffectDependencyRightClicked, UProtoProvisionData*, DependencyProvisionData);

UCLASS()
class PROTO_API UProtoActiveEffectEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetActiveEffectText(const FText& EffectName, const FText& DurationText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetDependencyProvisionData(UProtoProvisionData* NewDependencyProvisionData);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Condition")
	FOnProtoActiveEffectDependencyRightClicked OnDependencyRightClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EffectNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> EffectDurationText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProvisionData> DependencyProvisionData;
};
