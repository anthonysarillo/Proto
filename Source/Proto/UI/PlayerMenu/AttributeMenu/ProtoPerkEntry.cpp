// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoPerkEntry.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoPerkData.h"

void UProtoPerkEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}
}

void UProtoPerkEntry::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	OnEntryHovered.Broadcast(PerkData);
}

void UProtoPerkEntry::SetPerkEntry(UProtoPerkData* NewPerkData, EProtoPerkEntryState NewEntryState, int32 PurchasedRank, bool bCanPurchase, const FText& RequirementText)
{
	PerkData = NewPerkData;

	if (IsValid(PerkNameText))
	{
		PerkNameText->SetText(IsValid(PerkData) ? PerkData->DisplayName : NSLOCTEXT("ProtoPerkEntry", "MissingPerkName", "Missing Perk"));
	}

	if (IsValid(PerkRankText))
	{
		const int32 MaxRanks = IsValid(PerkData) ? FMath::Max(1, PerkData->MaxRanks) : 1;
		if (MaxRanks > 1)
		{
			PerkRankText->SetText(FText::Format(
				NSLOCTEXT("ProtoPerkEntry", "RankFormat", "Rank {0}/{1}"),
				FText::AsNumber(FMath::Clamp(PurchasedRank, 0, MaxRanks)),
				FText::AsNumber(MaxRanks)));
			PerkRankText->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			PerkRankText->SetText(FText::GetEmpty());
			PerkRankText->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (IsValid(PerkRequirementText))
	{
		PerkRequirementText->SetText(RequirementText);
		PerkRequirementText->SetVisibility(RequirementText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(PurchasedStateImage))
	{
		FLinearColor ImageColor = LockedImageColor;
		FSlateBrush ImageBrush = LockedImageBrush;
		if (NewEntryState == EProtoPerkEntryState::Available)
		{
			ImageColor = AvailableImageColor;
			ImageBrush = AvailableImageBrush;
		}
		else if (NewEntryState == EProtoPerkEntryState::Purchased)
		{
			ImageColor = PurchasedImageColor;
			ImageBrush = PurchasedImageBrush;
		}

		PurchasedStateImage->SetBrush(ImageBrush);
		PurchasedStateImage->SetColorAndOpacity(ImageColor);
	}

	if (IsValid(EntryButton))
	{
		EntryButton->SetIsEnabled(NewEntryState == EProtoPerkEntryState::Purchased || bCanPurchase);
	}
}

void UProtoPerkEntry::HandleEntryButtonClicked()
{
	OnEntryClicked.Broadcast(PerkData);
}
