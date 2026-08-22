// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoExperiencePopup.generated.h"

class UProgressBar;
class UTextBlock;
class UBorder;
class UWidget;
class UWidgetSwitcher;

UCLASS()
class PROTO_API UProtoExperiencePopup : public UUserWidget
{
	GENERATED_BODY()

public:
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

	UFUNCTION(BlueprintCallable, Category="Proto|UI|ExperiencePopup")
	void HideExperiencePopup();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|ExperiencePopup")
	void K2_OnExperiencePopupShown(int32 ExperienceGained, int32 PreviousPlayerLevel, int32 PreviousExperience, int32 CurrentPlayerLevel, int32 CurrentExperience, bool bLeveledUp);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|ExperiencePopup")
	void K2_OnExperiencePopupHidden();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidgetSwitcher> ExperiencePopupSwitcher;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> ExperienceProgressWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWidget> LevelUpWidget;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> CurrentLevelBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CurrentLevelText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ExperienceProgressBar;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> NextLevelBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NextLevelText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LevelUpText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|ExperiencePopup", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
	float DefaultDisplayTime = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|ExperiencePopup", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float FillDuration = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|ExperiencePopup", meta=(AllowPrivateAccess="true"))
	FText CurrentLevelFormat = NSLOCTEXT("ProtoExperiencePopup", "CurrentLevelFormat", "{0}");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|ExperiencePopup", meta=(AllowPrivateAccess="true"))
	FText NextLevelFormat = NSLOCTEXT("ProtoExperiencePopup", "NextLevelFormat", "{0}");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|ExperiencePopup", meta=(AllowPrivateAccess="true"))
	FText LevelUpMessage = NSLOCTEXT("ProtoExperiencePopup", "LevelUpMessage", "LEVEL UP");

	FTimerHandle HideTimerHandle;
	float FillStartPercent = 0.f;
	float FillTargetPercent = 0.f;
	float FillElapsedTime = 0.f;
	bool bAnimatingExperienceFill = false;

	void SetLevelBorderVisibility(ESlateVisibility NewVisibility) const;
	static float CalculateExperiencePercent(int32 Experience, int32 ExperienceRequiredForCurrentLevel, int32 ExperienceRequiredForNextLevel);
};
