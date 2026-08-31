// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Settings/ProtoSettingsTypes.h"
#include "Types/ProtoWorldStatusTypes.h"
#include "ProtoPlayerDisplay.generated.h"

class UTextBlock;
class UWidget;
class UWidgetSwitcher;
class UBorder;
class AProtoCharacter;
class AProtoPlayer;
class UProtoEnemyHealth;
class UProtoEquippedWeaponDisplay;
class UProtoExperiencePopup;
class UProtoGameplayPopup;
class UProtoPlayerHealth;
class UProtoQuestLocationPopup;
class UProtoQuickSlotDisplay;
class UProtoWorldCompass;
class UProtoWorldStatusWidget;

UCLASS()
class PROTO_API UProtoPlayerDisplay : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowContactPrompt(const FText& ActionText, const FText& DisplayName, const FText& DetailText);

	void ShowContactPromptWithActionColor(
		const FText& ActionText,
		const FText& DisplayName,
		const FText& DetailText,
		FLinearColor ActionTextColor);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactPrompt();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowCombatPrompt(const FText& CombatText);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void ShowEnemyHealth(AProtoCharacter* EnemyCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Contact")
	void HideContactSwitcher();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|ExperiencePopup")
	void ShowExperiencePopup(
		int32 ExperienceGained,
		int32 PreviousPlayerLevel,
		int32 PreviousExperience,
		int32 PreviousExperienceRequiredForCurrentLevel,
		int32 PreviousExperienceRequiredForNextLevel,
		int32 CurrentPlayerLevel,
		int32 CurrentExperience,
		int32 ExperienceRequiredForCurrentLevel,
		int32 ExperienceRequiredForNextLevel,
		float DisplayTimeOverride = -1.f);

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

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void SetCoreGameplayWidgetsHiddenForConversation(bool bHiddenForConversation);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void SetWorldStatus(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor);

	void SetWorldStatusWithStyle(
		const FText& StatusText,
		EProtoWorldStatusType StatusType,
		FLinearColor StatusColor,
		const FProtoWorldStatusTextStyle& TextStyle);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void ClearWorldStatus();

protected:
	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|PlayerDisplay")
	void K2_OnDisplaySettingsApplied(const FProtoDisplaySettings& DisplaySettings, FLinearColor HudColor);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> CrosshairWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ContactSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ContactPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactActionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDisplayNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> ContactQuantityBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactQuantityText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> ContactDetailLeftBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDetailLeftText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> ContactDetailRightBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ContactDetailRightText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> CombatPromptWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoEnemyHealth> EnemyHealthWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoEquippedWeaponDisplay> EquippedWeaponDisplay;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoQuickSlotDisplay> QuickSlotDisplay;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoGameplayPopup> GameplayPopup;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoExperiencePopup> ExperiencePopup;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoPlayerHealth> PlayerHealth;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoQuestLocationPopup> QuestLocationPopup;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoWorldCompass> WorldCompass;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProtoWorldStatusWidget> WorldStatusWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 SmallTextSize = 14;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 MediumTextSize = 18;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 LargeTextSize = 22;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Combat", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float EnemyHealthDisplayTime = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Performance", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
	float HudRefreshRate = 0.25f;

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> OwningProtoPlayer = nullptr;

	UFUNCTION()
	void HandleSettingsChanged();

	void ApplyDisplaySettings();
	FLinearColor GetHudColor(EProtoUIColor HudColorSetting) const;
	FLinearColor GetCurrentHudColor() const;
	int32 GetTextSize(EProtoTextSize TextSizeSetting) const;
	void ApplyTextBlockStyle(UTextBlock* TextBlock, FLinearColor HudColor, int32 TextSize) const;
	void SetContactDetailTexts(const FText& DetailText);
	static void SplitContactDetailText(const FText& DetailText, FText& OutQuantityText, FText& OutLeftText, FText& OutRightText);
	static void SetContactDetailVisibility(UBorder* DetailBorder, UTextBlock* DetailTextBlock, const FText& DetailText);
	void RefreshGameplayHud();
	void RefreshTimedGameplayHud();
	void ClearEnemyHealthDisplay();
	void ApplyCoreGameplayWidgetVisibility();

	bool bShowingEnemyHealth = false;
	bool bCoreGameplayWidgetsHiddenForConversation = false;
	float LastEnemyHealthDisplayTime = -1000.f;
	FTimerHandle HudRefreshTimerHandle;
	FTimerHandle EnemyHealthTimerHandle;
};
