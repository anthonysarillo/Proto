// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoTalentEntry.generated.h"

class UButton;
class UProtoTalentData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoTalentEntryTalentEvent, UProtoTalentData*, TalentData);

UCLASS()
class PROTO_API UProtoTalentEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Talent")
	void SetTalentEntry(UProtoTalentData* NewTalentData, int32 TalentValue, int32 Modifier, bool bShowPointButtons, bool bCanIncrease, bool bCanDecrease);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Talent")
	FOnProtoTalentEntryTalentEvent OnEntryHovered;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Talent")
	FOnProtoTalentEntryTalentEvent OnPlusClicked;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Talent")
	FOnProtoTalentEntryTalentEvent OnMinusClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentModifierText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> PlusButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MinusButton;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentData> TalentData;

	UFUNCTION()
	void HandleEntryHovered();

	UFUNCTION()
	void HandlePlusClicked();

	UFUNCTION()
	void HandleMinusClicked();
};
