// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoCraftingSpecEntry.generated.h"

class UButton;
class UProtoCraftingSpecData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoCraftingSpecEntrySelected, UProtoCraftingSpecData*, SpecData);

UCLASS()
class PROTO_API UProtoCraftingSpecEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Crafting")
	void SetCraftingSpec(UProtoCraftingSpecData* NewSpecData, bool bCanCraft, const FText& RequirementText);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Crafting")
	FOnProtoCraftingSpecEntrySelected OnSpecSelected;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SpecNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RequirementTextBlock;

	UPROPERTY(Transient)
	TObjectPtr<UProtoCraftingSpecData> SpecData = nullptr;

	UFUNCTION()
	void HandleEntryClicked();
};
