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
		QuestButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuestButtonClicked);
	}
}

void UProtoQuestEntry::SetQuest(const FProtoActiveQuest& NewQuest)
{
	Quest = NewQuest;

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
		QuestStatusImage->SetRenderOpacity(bCanSelectQuest ? 1.f : 0.35f);
	}

	SetRenderOpacity(bCanSelectQuest ? 1.f : 0.45f);
}

void UProtoQuestEntry::HandleQuestButtonClicked()
{
	OnQuestEntryClicked.Broadcast(Quest);
}
