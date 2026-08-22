// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoChallengeEntry.h"

#include "Components/Button.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoChallengeData.h"

void UProtoChallengeEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

}

void UProtoChallengeEntry::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	OnEntryHovered.Broadcast(ChallengeData);
}

void UProtoChallengeEntry::SetChallengeEntry(UProtoChallengeData* NewChallengeData, int32 CurrentAmount, int32 CompletedRank)
{
	ChallengeData = NewChallengeData;
	const int32 TargetAmount = IsValid(ChallengeData) ? ChallengeData->GetTargetAmount() : 1;

	if (IsValid(ChallengeNameText))
	{
		ChallengeNameText->SetText(IsValid(ChallengeData) ? ChallengeData->DisplayName : NSLOCTEXT("ProtoChallengeEntry", "MissingChallengeName", "Missing Challenge"));
	}

	if (IsValid(ChallengeProgressText))
	{
		ChallengeProgressText->SetText(FText::Format(
			NSLOCTEXT("ProtoChallengeEntry", "ProgressFormat", "{0}/{1}"),
			FText::AsNumber(FMath::Clamp(CurrentAmount, 0, TargetAmount)),
			FText::AsNumber(TargetAmount)));
	}

	if (IsValid(ChallengeProgressBar))
	{
		ChallengeProgressBar->SetPercent(TargetAmount > 0 ? FMath::Clamp(static_cast<float>(CurrentAmount) / static_cast<float>(TargetAmount), 0.f, 1.f) : 0.f);
	}
}
