// Sarillo Creative Co.


#include "UI/PlayerDisplay/ProtoQuestLocationPopup.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

void UProtoQuestLocationPopup::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(QuestAddedTitleText))
	{
		QuestAddedTitleText->SetText(QuestAddedTitle);
	}

	if (IsValid(LocationDiscoveredTitleText))
	{
		LocationDiscoveredTitleText->SetText(LocationDiscoveredTitle);
	}

	if (bHideWidgetWhenEmpty)
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoQuestLocationPopup::QueueQuestAdded(const FText& QuestName, float DisplayTimeOverride)
{
	QueueMessage(EProtoQuestLocationPopupType::QuestAdded, QuestName, FText::GetEmpty(), false, DisplayTimeOverride);
}

void UProtoQuestLocationPopup::QueueQuestCompleted(const FText& QuestName, float DisplayTimeOverride)
{
	QueueMessage(EProtoQuestLocationPopupType::QuestCompleted, QuestName, FText::GetEmpty(), false, DisplayTimeOverride);
}

void UProtoQuestLocationPopup::QueueQuestFailed(const FText& QuestName, float DisplayTimeOverride)
{
	QueueMessage(EProtoQuestLocationPopupType::QuestFailed, QuestName, FText::GetEmpty(), false, DisplayTimeOverride);
}

void UProtoQuestLocationPopup::QueueQuestObjective(const FText& ObjectiveTextToDisplay, bool bCompleted, float DisplayTimeOverride)
{
	QueueQuestObjectiveAdvanced(ObjectiveTextToDisplay, bCompleted, FText::GetEmpty(), DisplayTimeOverride);
}

void UProtoQuestLocationPopup::QueueQuestObjectiveAdvanced(const FText& ObjectiveTextToDisplay, bool bCompleted, const FText& NextObjectiveTextToDisplay, float DisplayTimeOverride)
{
	QueueMessage(EProtoQuestLocationPopupType::ObjectiveUpdated, ObjectiveTextToDisplay, NextObjectiveTextToDisplay, bCompleted, DisplayTimeOverride);
}

void UProtoQuestLocationPopup::QueueLocationDiscovered(const FText& LocationName, float DisplayTimeOverride)
{
	QueueMessage(EProtoQuestLocationPopupType::LocationDiscovered, LocationName, FText::GetEmpty(), false, DisplayTimeOverride);
}

void UProtoQuestLocationPopup::ClearQuestLocationMessages()
{
	MessageQueue.Reset();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CurrentMessageTimerHandle);
	}

	HideCurrentMessage();
}

void UProtoQuestLocationPopup::QueueMessage(EProtoQuestLocationPopupType PopupType, const FText& PrimaryText, const FText& SecondaryText, bool bObjectiveCompleted, float DisplayTimeOverride)
{
	if (PrimaryText.IsEmpty())
	{
		return;
	}

	FProtoQuestLocationPopupMessage QueuedMessage;
	QueuedMessage.PopupType = PopupType;
	QueuedMessage.PrimaryText = PrimaryText;
	QueuedMessage.SecondaryText = SecondaryText;
	QueuedMessage.bObjectiveCompleted = bObjectiveCompleted;
	QueuedMessage.DisplayTime = DisplayTimeOverride > 0.f ? DisplayTimeOverride : DefaultDisplayTime;
	MessageQueue.Add(QueuedMessage);

	if (!bShowingMessage)
	{
		ShowNextMessage();
	}
}

void UProtoQuestLocationPopup::ShowNextMessage()
{
	if (MessageQueue.IsEmpty())
	{
		HideCurrentMessage();
		return;
	}

	const FProtoQuestLocationPopupMessage QueuedMessage = MessageQueue[0];
	MessageQueue.RemoveAt(0);

	bShowingMessage = true;
	SetVisibility(ESlateVisibility::HitTestInvisible);

	ApplyMessageToWidgets(QueuedMessage);
	PlayPopupSound(QueuedMessage.PopupType);
	K2_OnQuestLocationPopupShown(QueuedMessage.PopupType, QueuedMessage.PrimaryText);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			CurrentMessageTimerHandle,
			this,
			&ThisClass::ShowNextMessage,
			QueuedMessage.DisplayTime,
			false);
	}
}

void UProtoQuestLocationPopup::HideCurrentMessage()
{
	bShowingMessage = false;

	if (bHideWidgetWhenEmpty)
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}

	K2_OnQuestLocationPopupHidden();
}

void UProtoQuestLocationPopup::ApplyMessageToWidgets(const FProtoQuestLocationPopupMessage& QueuedMessage)
{
	if (!IsValid(QuestLocationSwitcher))
	{
		return;
	}

	switch (QueuedMessage.PopupType)
	{
	case EProtoQuestLocationPopupType::QuestAdded:
	case EProtoQuestLocationPopupType::QuestCompleted:
	case EProtoQuestLocationPopupType::QuestFailed:
		if (IsValid(QuestAddedWidget))
		{
			QuestLocationSwitcher->SetActiveWidget(QuestAddedWidget);
		}
		if (IsValid(QuestAddedTitleText))
		{
			switch (QueuedMessage.PopupType)
			{
			case EProtoQuestLocationPopupType::QuestCompleted:
				QuestAddedTitleText->SetText(QuestCompletedTitle);
				break;
			case EProtoQuestLocationPopupType::QuestFailed:
				QuestAddedTitleText->SetText(QuestFailedTitle);
				break;
			default:
				QuestAddedTitleText->SetText(QuestAddedTitle);
				break;
			}
		}
		if (IsValid(QuestAddedNameText))
		{
			QuestAddedNameText->SetText(QueuedMessage.PrimaryText);
		}
		break;

	case EProtoQuestLocationPopupType::ObjectiveUpdated:
		if (IsValid(ObjectiveUpdatedWidget))
		{
			QuestLocationSwitcher->SetActiveWidget(ObjectiveUpdatedWidget);
		}
		if (IsValid(ObjectiveStatusImage))
		{
			ObjectiveStatusImage->SetBrush(QueuedMessage.bObjectiveCompleted ? ObjectiveCompletedBrush : ObjectiveIncompleteBrush);
		}
		if (IsValid(ObjectiveText))
		{
			const FText DisplayText = QueuedMessage.bObjectiveCompleted
				? FText::Format(CompletedObjectiveFormat, QueuedMessage.PrimaryText)
				: QueuedMessage.PrimaryText;
			ObjectiveText->SetText(DisplayText);
		}
		if (IsValid(NextObjectiveText))
		{
			NextObjectiveText->SetText(QueuedMessage.SecondaryText);
			NextObjectiveText->SetVisibility(QueuedMessage.SecondaryText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
		}
		if (IsValid(NextObjectiveStatusImage))
		{
			NextObjectiveStatusImage->SetBrush(ObjectiveIncompleteBrush);
			NextObjectiveStatusImage->SetVisibility(QueuedMessage.SecondaryText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
		}
		break;

	case EProtoQuestLocationPopupType::LocationDiscovered:
		if (IsValid(LocationDiscoveredWidget))
		{
			QuestLocationSwitcher->SetActiveWidget(LocationDiscoveredWidget);
		}
		if (IsValid(LocationDiscoveredTitleText))
		{
			LocationDiscoveredTitleText->SetText(LocationDiscoveredTitle);
		}
		if (IsValid(LocationDiscoveredNameText))
		{
			LocationDiscoveredNameText->SetText(QueuedMessage.PrimaryText);
		}
		break;

	default:
		break;
	}
}

void UProtoQuestLocationPopup::PlayPopupSound(EProtoQuestLocationPopupType PopupType) const
{
	USoundBase* SoundToPlay = nullptr;

	switch (PopupType)
	{
	case EProtoQuestLocationPopupType::QuestAdded:
	case EProtoQuestLocationPopupType::QuestCompleted:
	case EProtoQuestLocationPopupType::QuestFailed:
		SoundToPlay = QuestAddedSound;
		break;
	case EProtoQuestLocationPopupType::ObjectiveUpdated:
		SoundToPlay = ObjectiveUpdatedSound;
		break;
	case EProtoQuestLocationPopupType::LocationDiscovered:
		SoundToPlay = LocationDiscoveredSound;
		break;
	default:
		break;
	}

	if (IsValid(SoundToPlay))
	{
		UGameplayStatics::PlaySound2D(this, SoundToPlay);
	}
}
