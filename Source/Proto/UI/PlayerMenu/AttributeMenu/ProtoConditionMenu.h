// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoConditionMenu.generated.h"

class UProgressBar;
class UScrollBox;
class UAbilitySystemComponent;
class AProtoCharacter;
class UButton;
class UProtoAddictionCurePopup;
class UProtoActiveEffectEntry;
class UProtoActiveEffectComponent;
class UProtoBodyConditionMenu;
class UProtoConditionComponent;
class UProtoInventoryComponent;
class UProtoProvisionData;
class UTextBlock;
class UWidgetSwitcher;

UCLASS()
class PROTO_API UProtoConditionMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetConditionComponent(UProtoConditionComponent* NewConditionComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetAbilitySystemComponent(UAbilitySystemComponent* NewAbilitySystemComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetActiveEffectComponent(UProtoActiveEffectComponent* NewActiveEffectComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetInventoryComponent(UProtoInventoryComponent* NewInventoryComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Condition")
	void SetObservedCharacter(AProtoCharacter* NewObservedCharacter);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ConditionMenuSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConditionOverviewButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> BodyButton;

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

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoBodyConditionMenu> BodyConditionMenu;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> ActiveEffectsScrollBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition|Effects", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoActiveEffectEntry> ActiveEffectEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition|Effects", meta=(AllowPrivateAccess="true"))
	FMargin ActiveEffectEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition|Effects", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EHorizontalAlignment> ActiveEffectEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition|Effects", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EVerticalAlignment> ActiveEffectEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition|Effects", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoAddictionCurePopup> AddictionCurePopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText HungerDescription = NSLOCTEXT("ProtoConditionMenu", "HungerDescription", "Hunger rises over time. Eat food to lower it.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText ThirstDescription = NSLOCTEXT("ProtoConditionMenu", "ThirstDescription", "Thirst rises over time. Drink to lower it.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Condition", meta=(AllowPrivateAccess="true"))
	FText ExhaustionDescription = NSLOCTEXT("ProtoConditionMenu", "ExhaustionDescription", "Exhaustion rises over time. Rest or sleep to lower it.");

	UPROPERTY(Transient)
	TObjectPtr<UProtoConditionComponent> ConditionComponent;

	UPROPERTY(Transient)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoActiveEffectComponent> ActiveEffectComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> ObservedCharacter;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProvisionData> PendingDependencyProvisionData;

	UFUNCTION()
	void HandleConditionChanged(float Hunger, float Thirst, float Exhaustion);

	UFUNCTION()
	void HandleActiveEffectsChanged();

	UFUNCTION()
	void HandleDependencyEntryRightClicked(UProtoProvisionData* DependencyProvisionData);

	UFUNCTION()
	void HandleAddictionCureMendSelected();

	UFUNCTION()
	void HandleAddictionCureCanceled();

	UFUNCTION()
	void HandleBodyButtonClicked();

	UFUNCTION()
	void HandleConditionOverviewButtonClicked();

	void RefreshConditionValues();
	void RefreshBodyPartValues();
	void RefreshActiveEffects();
	void ShowConditionOverviewPage();
	void ShowBodyConditionPage();
	void BindConditionComponent(UProtoConditionComponent* NewConditionComponent);
	void BindActiveEffectComponent(UProtoActiveEffectComponent* NewActiveEffectComponent);
	void SetConditionDisplay(UProgressBar* ProgressBar, UTextBlock* ValueText, float Value, float MaxValue) const;
	FText GetActiveEffectNameText(const struct FActiveGameplayEffect& ActiveEffect) const;
	FText GetActiveEffectDurationText(const struct FActiveGameplayEffect& ActiveEffect) const;
	FText GetRpgActiveEffectDurationText(const struct FProtoActiveEffect& ActiveEffect) const;
	FText GetDependencyEffectNameText(const struct FProtoDependencyEffect& DependencyEffect) const;
	FText GetDependencyEffectDurationText(const struct FProtoDependencyEffect& DependencyEffect) const;
};
