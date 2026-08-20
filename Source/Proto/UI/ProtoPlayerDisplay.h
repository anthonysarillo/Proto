// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoPlayerDisplay.generated.h"

class UTextBlock;
class UWidget;
class UWidgetSwitcher;
class AProtoPlayer;
class UProtoEquippedWeaponDisplay;
class UProtoGameplayPopup;
class UProtoQuestLocationPopup;

UCLASS()
class PROTO_API UProtoPlayerDisplay : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowContactPrompt(const FText& ActionText, const FText& DisplayName, const FText& DetailText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactPrompt();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowCombatPrompt(const FText& CombatText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactSwitcher();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestAddedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestCompletedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestFailedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectivePopup(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectiveAdvancedPopup(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueLocationDiscoveredPopup(const FText& LocationName, float DisplayTimeOverride = -1.f);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ContactSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ContactPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactActionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDisplayNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDetailText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> CombatPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CombatPromptText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoEquippedWeaponDisplay> EquippedWeaponDisplay;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoGameplayPopup> GameplayPopup;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoQuestLocationPopup> QuestLocationPopup;
};
