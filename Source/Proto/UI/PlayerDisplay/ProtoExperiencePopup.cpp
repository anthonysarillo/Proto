// Sarillo Creative Co.

#include "UI/PlayerDisplay/ProtoExperiencePopup.h"

#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "TimerManager.h"

void UProtoExperiencePopup::NativeConstruct()
{
	Super::NativeConstruct();
	HideExperiencePopup();
}

void UProtoExperiencePopup::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!bAnimatingExperienceFill || !IsValid(ExperienceProgressBar))
	{
		return;
	}

	FillElapsedTime += InDeltaTime;
	const float Alpha = FillDuration > 0.f ? FMath::Clamp(FillElapsedTime / FillDuration, 0.f, 1.f) : 1.f;
	ExperienceProgressBar->SetPercent(FMath::Lerp(FillStartPercent, FillTargetPercent, Alpha));

	if (Alpha >= 1.f)
	{
		bAnimatingExperienceFill = false;
	}
}

void UProtoExperiencePopup::ShowExperiencePopup(
	int32 ExperienceGained,
	int32 PreviousPlayerLevel,
	int32 PreviousExperience,
	int32 PreviousExperienceRequiredForCurrentLevel,
	int32 PreviousExperienceRequiredForNextLevel,
	int32 CurrentPlayerLevel,
	int32 CurrentExperience,
	int32 ExperienceRequiredForCurrentLevel,
	int32 ExperienceRequiredForNextLevel,
	float DisplayTimeOverride)
{
	const int32 SafeCurrentLevel = FMath::Max(1, CurrentPlayerLevel);
	const int32 SafeNextLevel = SafeCurrentLevel + 1;
	const bool bLeveledUp = SafeCurrentLevel > FMath::Max(1, PreviousPlayerLevel);

	if (IsValid(CurrentLevelText))
	{
		CurrentLevelText->SetText(FText::Format(CurrentLevelFormat, FText::AsNumber(SafeCurrentLevel)));
	}

	if (IsValid(NextLevelText))
	{
		NextLevelText->SetText(FText::Format(NextLevelFormat, FText::AsNumber(SafeNextLevel)));
	}

	if (IsValid(LevelUpText))
	{
		LevelUpText->SetText(LevelUpMessage);
	}

	if (IsValid(ExperiencePopupSwitcher))
	{
		ExperiencePopupSwitcher->SetActiveWidget(bLeveledUp ? LevelUpWidget.Get() : ExperienceProgressWidget.Get());
	}

	if (bLeveledUp)
	{
		bAnimatingExperienceFill = false;
	}
	else if (IsValid(ExperienceProgressBar))
	{
		FillStartPercent = CalculateExperiencePercent(PreviousExperience, PreviousExperienceRequiredForCurrentLevel, PreviousExperienceRequiredForNextLevel);
		FillTargetPercent = CalculateExperiencePercent(CurrentExperience, ExperienceRequiredForCurrentLevel, ExperienceRequiredForNextLevel);
		FillElapsedTime = 0.f;
		bAnimatingExperienceFill = true;
		ExperienceProgressBar->SetPercent(FillStartPercent);
	}

	SetLevelBorderVisibility(ESlateVisibility::HitTestInvisible);
	SetVisibility(ESlateVisibility::HitTestInvisible);
	K2_OnExperiencePopupShown(ExperienceGained, PreviousPlayerLevel, PreviousExperience, SafeCurrentLevel, CurrentExperience, bLeveledUp);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			HideTimerHandle,
			this,
			&ThisClass::HideExperiencePopup,
			DisplayTimeOverride > 0.f ? DisplayTimeOverride : DefaultDisplayTime,
			false);
	}
}

void UProtoExperiencePopup::HideExperiencePopup()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HideTimerHandle);
	}

	SetVisibility(ESlateVisibility::Collapsed);
	SetLevelBorderVisibility(ESlateVisibility::Collapsed);
	bAnimatingExperienceFill = false;
	K2_OnExperiencePopupHidden();
}

void UProtoExperiencePopup::SetLevelBorderVisibility(ESlateVisibility NewVisibility) const
{
	if (IsValid(CurrentLevelBorder))
	{
		CurrentLevelBorder->SetVisibility(NewVisibility);
	}

	if (IsValid(NextLevelBorder))
	{
		NextLevelBorder->SetVisibility(NewVisibility);
	}
}

float UProtoExperiencePopup::CalculateExperiencePercent(int32 Experience, int32 ExperienceRequiredForCurrentLevel, int32 ExperienceRequiredForNextLevel)
{
	const int32 LevelExperienceRange = FMath::Max(1, ExperienceRequiredForNextLevel - ExperienceRequiredForCurrentLevel);
	const int32 CurrentLevelExperience = FMath::Clamp(Experience - ExperienceRequiredForCurrentLevel, 0, LevelExperienceRange);
	return static_cast<float>(CurrentLevelExperience) / static_cast<float>(LevelExperienceRange);
}
