// Sarillo Creative Co.


#include "UI/PlayerMenu/InfoMenu/ProtoQuestsMenu.h"

#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Quests/ProtoQuestData.h"
#include "UI/PlayerMenu/InfoMenu/ProtoQuestEntry.h"
#include "UI/PlayerMenu/InfoMenu/ProtoQuestObjectiveEntry.h"

void UProtoQuestsMenu::NativeDestruct()
{
	if (IsValid(QuestComponent))
	{
		QuestComponent->OnQuestsChanged.RemoveDynamic(this, &ThisClass::HandleQuestsChanged);
	}

	Super::NativeDestruct();
}

void UProtoQuestsMenu::SetQuestComponent(UProtoQuestComponent* NewQuestComponent)
{
	if (QuestComponent == NewQuestComponent)
	{
		RefreshQuests();
		return;
	}

	if (IsValid(QuestComponent))
	{
		QuestComponent->OnQuestsChanged.RemoveDynamic(this, &ThisClass::HandleQuestsChanged);
	}

	QuestComponent = NewQuestComponent;

	if (IsValid(QuestComponent))
	{
		QuestComponent->OnQuestsChanged.AddUniqueDynamic(this, &ThisClass::HandleQuestsChanged);
	}

	RefreshQuests();
}

void UProtoQuestsMenu::RefreshQuests()
{
	if (!IsValid(QuestScrollBox))
	{
		return;
	}

	QuestScrollBox->ClearChildren();

	if (!IsValid(QuestComponent) || !QuestEntryClass)
	{
		ClearSelectedQuest();
		return;
	}

	bool bSelectedQuestStillVisible = false;
	FProtoActiveQuest FirstActiveQuest;

	for (const FProtoActiveQuest& Quest : QuestComponent->GetQuests())
	{
		if (!IsValid(Quest.QuestData))
		{
			continue;
		}

		UProtoQuestEntry* QuestEntry = CreateWidget<UProtoQuestEntry>(GetOwningPlayer(), QuestEntryClass);
		if (!IsValid(QuestEntry))
		{
			continue;
		}

		QuestEntry->SetQuest(Quest);
		QuestEntry->OnQuestEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleQuestEntryClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(QuestScrollBox->AddChild(QuestEntry)))
		{
			EntrySlot->SetPadding(QuestEntryPadding);
		}

		if (Quest.Status == EProtoQuestRuntimeStatus::Active && !IsValid(FirstActiveQuest.QuestData))
		{
			FirstActiveQuest = Quest;
		}

		if (IsValid(SelectedQuest.QuestData) && SelectedQuest.QuestData == Quest.QuestData)
		{
			SelectedQuest = Quest;
			bSelectedQuestStillVisible = true;
		}
	}

	if (bSelectedQuestStillVisible)
	{
		RefreshSelectedQuestInfo();
	}
	else if (IsValid(FirstActiveQuest.QuestData))
	{
		SetSelectedQuest(FirstActiveQuest);
	}
	else
	{
		ClearSelectedQuest();
	}
}

void UProtoQuestsMenu::HandleQuestsChanged()
{
	RefreshQuests();
}

void UProtoQuestsMenu::HandleQuestEntryClicked(FProtoActiveQuest Quest)
{
	SetSelectedQuest(Quest);
}

void UProtoQuestsMenu::SetSelectedQuest(const FProtoActiveQuest& Quest)
{
	SelectedQuest = Quest;
	RefreshSelectedQuestInfo();
}

void UProtoQuestsMenu::ClearSelectedQuest()
{
	SelectedQuest = FProtoActiveQuest();
	RefreshSelectedQuestInfo();
}

void UProtoQuestsMenu::RefreshSelectedQuestInfo()
{
	const UProtoQuestData* QuestData = SelectedQuest.QuestData;

	if (IsValid(SelectedQuestNameText))
	{
		SelectedQuestNameText->SetText(IsValid(QuestData) ? QuestData->QuestName : FText::GetEmpty());
	}

	if (IsValid(SelectedQuestTypeText))
	{
		SelectedQuestTypeText->SetText(IsValid(QuestData) ? GetQuestTypeText(QuestData->QuestType) : FText::GetEmpty());
	}

	if (!IsValid(QuestObjectiveScrollBox))
	{
		return;
	}

	QuestObjectiveScrollBox->ClearChildren();
	if (!IsValid(QuestData) || !QuestObjectiveEntryClass)
	{
		return;
	}

	const bool bQuestDisabled = SelectedQuest.Status == EProtoQuestRuntimeStatus::Completed
		|| SelectedQuest.Status == EProtoQuestRuntimeStatus::Failed;

	for (const FProtoQuestStage& Stage : QuestData->Stages)
	{
		if (Stage.StageNumber <= 0 || Stage.Description.IsEmpty())
		{
			continue;
		}

		UProtoQuestObjectiveEntry* ObjectiveEntry = CreateWidget<UProtoQuestObjectiveEntry>(GetOwningPlayer(), QuestObjectiveEntryClass);
		if (!IsValid(ObjectiveEntry))
		{
			continue;
		}

		const bool bCompletedStage = bQuestDisabled || Stage.StageNumber < SelectedQuest.CurrentStageNumber;
		const bool bShowStage = bQuestDisabled || Stage.StageNumber <= SelectedQuest.CurrentStageNumber;
		if (!bShowStage)
		{
			continue;
		}

		ObjectiveEntry->SetObjective(Stage.Description, bCompletedStage, bQuestDisabled);

		if (UScrollBoxSlot* ObjectiveSlot = Cast<UScrollBoxSlot>(QuestObjectiveScrollBox->AddChild(ObjectiveEntry)))
		{
			ObjectiveSlot->SetPadding(QuestObjectiveEntryPadding);
		}
	}
}

FText UProtoQuestsMenu::GetQuestTypeText(EProtoQuestType QuestType) const
{
	switch (QuestType)
	{
	case EProtoQuestType::Tutorial:
		return NSLOCTEXT("ProtoQuestsMenu", "QuestTypeTutorial", "Tutorial");
	case EProtoQuestType::Main:
		return NSLOCTEXT("ProtoQuestsMenu", "QuestTypeMain", "Main");
	case EProtoQuestType::Tribe:
		return NSLOCTEXT("ProtoQuestsMenu", "QuestTypeTribe", "Tribe");
	case EProtoQuestType::Side:
		return NSLOCTEXT("ProtoQuestsMenu", "QuestTypeSide", "Side");
	case EProtoQuestType::Unmarked:
		return NSLOCTEXT("ProtoQuestsMenu", "QuestTypeUnmarked", "Unmarked");
	default:
		return FText::GetEmpty();
	}
}
