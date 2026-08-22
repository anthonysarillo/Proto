// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoHumanAttributeEntry.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoHumanAttributeEntryHovered, EProtoHumanAttribute, HumanAttribute);

UCLASS()
class PROTO_API UProtoHumanAttributeEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Human")
	void SetHumanAttribute(EProtoHumanAttribute NewHumanAttribute, const FText& DisplayName, int32 EffectiveValue, int32 Modifier);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Human")
	FOnProtoHumanAttributeEntryHovered OnEntryHovered;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AttributeNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AttributeValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AttributeModifierText;

	UPROPERTY(Transient)
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Heart;

	UFUNCTION()
	void HandleEntryHovered();
};
