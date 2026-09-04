// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Combat/ProtoDamageTypes.h"
#include "ProtoBodyConditionEntry.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoBodyConditionEntryRightClicked, EProtoBodyPart, BodyPart);

UCLASS()
class PROTO_API UProtoBodyConditionEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Body")
	void SetBodyPart(EProtoBodyPart NewBodyPart, const FText& DisplayText);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Body")
	FOnProtoBodyConditionEntryRightClicked OnBodyPartRightClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> BodyPartButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> BodyPartText;

	UPROPERTY(Transient)
	EProtoBodyPart BodyPart = EProtoBodyPart::None;
};
