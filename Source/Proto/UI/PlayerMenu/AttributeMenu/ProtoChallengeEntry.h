// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoChallengeEntry.generated.h"

class UButton;
class UProgressBar;
class UProtoChallengeData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoChallengeEntryHovered, UProtoChallengeData*, ChallengeData);

UCLASS()
class PROTO_API UProtoChallengeEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Challenge")
	void SetChallengeEntry(UProtoChallengeData* NewChallengeData, int32 CurrentAmount, int32 CompletedRank);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Challenge")
	FOnProtoChallengeEntryHovered OnEntryHovered;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ChallengeNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ChallengeProgressText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ChallengeRankText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ChallengeProgressBar;

	UPROPERTY(Transient)
	TObjectPtr<UProtoChallengeData> ChallengeData;
};
