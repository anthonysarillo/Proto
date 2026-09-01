// Sarillo Creative Co.

#include "UI/Popups/Crafting/ProtoCraftingSpecEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/Crafting/ProtoCraftingSpecData.h"

void UProtoCraftingSpecEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryClicked);
	}
}

void UProtoCraftingSpecEntry::SetCraftingSpec(UProtoCraftingSpecData* NewSpecData, bool bCanCraft, const FText& RequirementText)
{
	SpecData = NewSpecData;

	if (IsValid(SpecNameText))
	{
		SpecNameText->SetText(IsValid(SpecData) && !SpecData->DisplayName.IsEmpty()
			? SpecData->DisplayName
			: NSLOCTEXT("ProtoCraftingSpecEntry", "MissingSpecName", "Spec"));
	}

	if (IsValid(RequirementTextBlock))
	{
		RequirementTextBlock->SetText(bCanCraft ? FText::GetEmpty() : RequirementText);
		RequirementTextBlock->SetVisibility(bCanCraft || RequirementText.IsEmpty()
			? ESlateVisibility::Collapsed
			: ESlateVisibility::HitTestInvisible);
	}
}

void UProtoCraftingSpecEntry::HandleEntryClicked()
{
	if (IsValid(SpecData))
	{
		OnSpecSelected.Broadcast(SpecData);
	}
}
