// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPerkEntry.generated.h"

class UButton;
class UImage;
class UProtoPerkData;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoPerkEntryEvent, UProtoPerkData*, PerkData);

UENUM(BlueprintType)
enum class EProtoPerkEntryState : uint8
{
	Locked,
	Available,
	Purchased
};

UCLASS()
class PROTO_API UProtoPerkEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Perk")
	void SetPerkEntry(UProtoPerkData* NewPerkData, EProtoPerkEntryState NewEntryState, int32 PurchasedRank, bool bCanPurchase, const FText& RequirementText);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Perk")
	FOnProtoPerkEntryEvent OnEntryClicked;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Perk")
	FOnProtoPerkEntryEvent OnEntryHovered;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FSlateBrush LockedImageBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FSlateBrush AvailableImageBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FSlateBrush PurchasedImageBrush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FLinearColor LockedImageColor = FLinearColor(0.35f, 0.35f, 0.35f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FLinearColor AvailableImageColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Perk|Style")
	FLinearColor PurchasedImageColor = FLinearColor::White;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> EntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> PurchasedStateImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PerkNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PerkRankText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PerkRequirementText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoPerkData> PerkData;

	UFUNCTION()
	void HandleEntryButtonClicked();
};
