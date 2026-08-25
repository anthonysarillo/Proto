// Sarillo Creative Co.

#include "UI/CharacterCreation/ProtoCharacterCreationTalentEntry.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoTalentData.h"

void UProtoCharacterCreationTalentEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(EntryButton))
	{
		EntryButton->IsFocusable = false;
		EntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEntryButtonClicked);
	}
}

void UProtoCharacterCreationTalentEntry::SetTalentEntry(UProtoTalentData* NewTalentData, bool bSelected)
{
	TalentData = NewTalentData;

	if (IsValid(TalentNameText))
	{
		TalentNameText->SetText(IsValid(TalentData) ? TalentData->DisplayName : NSLOCTEXT("ProtoCharacterCreationTalentEntry", "MissingTalent", "Missing Talent"));
	}

	if (IsValid(SelectedImage))
	{
		SelectedImage->SetVisibility(bSelected ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}
}

void UProtoCharacterCreationTalentEntry::HandleEntryButtonClicked()
{
	OnTalentEntryClicked.Broadcast(TalentData);
}
