// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoTalentEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoTalentData.h"

void UProtoTalentEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnHovered.AddUniqueDynamic(this, &ThisClass::HandleEntryHovered);
	}
	if (IsValid(PlusButton))
	{
		PlusButton->IsFocusable = false;
		PlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlusClicked);
	}
	if (IsValid(MinusButton))
	{
		MinusButton->IsFocusable = false;
		MinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMinusClicked);
	}
}

void UProtoTalentEntry::SetTalentEntry(UProtoTalentData* NewTalentData, int32 TalentValue, bool bShowPointButtons, bool bCanIncrease, bool bCanDecrease)
{
	TalentData = NewTalentData;

	if (IsValid(TalentNameText))
	{
		TalentNameText->SetText(IsValid(TalentData) ? TalentData->DisplayName : NSLOCTEXT("ProtoTalentEntry", "MissingTalentName", "Missing Talent"));
	}

	if (IsValid(TalentValueText))
	{
		TalentValueText->SetText(FText::AsNumber(FMath::Clamp(TalentValue, 5, 100)));
	}

	if (IsValid(PlusButton))
	{
		PlusButton->SetVisibility(bShowPointButtons ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		PlusButton->SetIsEnabled(bCanIncrease && TalentValue < 100);
	}

	if (IsValid(MinusButton))
	{
		MinusButton->SetVisibility(bShowPointButtons ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		MinusButton->SetIsEnabled(bCanDecrease);
	}
}

void UProtoTalentEntry::HandleEntryHovered()
{
	OnEntryHovered.Broadcast(TalentData);
}

void UProtoTalentEntry::HandlePlusClicked()
{
	OnPlusClicked.Broadcast(TalentData);
}

void UProtoTalentEntry::HandleMinusClicked()
{
	OnMinusClicked.Broadcast(TalentData);
}
