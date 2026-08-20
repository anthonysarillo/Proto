// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoQuestEntry.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Data/Quests/ProtoQuestData.h"

void UProtoQuestEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(QuestButton))
	{
		QuestButton->IsFocusable = false;
		QuestButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuestButtonClicked);
	}
}

void UProtoQuestEntry::SetQuest(const FProtoActiveQuest& NewQuest, bool bIsCurrentQuest)
{
	Quest = NewQuest;
	bCurrentQuest = bIsCurrentQuest;

	if (IsValid(QuestNameText))
	{
		QuestNameText->SetText(IsValid(Quest.QuestData)
			? Quest.QuestData->QuestName
			: NSLOCTEXT("ProtoQuestEntry", "MissingQuestName", "Missing Quest"));
	}

	const bool bCanSelectQuest = Quest.Status == EProtoQuestRuntimeStatus::Active;
	if (IsValid(QuestButton))
	{
		QuestButton->SetIsEnabled(bCanSelectQuest);
	}

	if (IsValid(QuestStatusImage))
	{
		QuestStatusImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		QuestStatusImage->SetRenderOpacity(bCurrentQuest ? 1.f : 0.25f);
	}

	SetRenderOpacity(bCanSelectQuest ? 1.f : 0.45f);
}

void UProtoQuestEntry::HandleQuestButtonClicked()
{
	OnQuestEntryClicked.Broadcast(Quest);
}
