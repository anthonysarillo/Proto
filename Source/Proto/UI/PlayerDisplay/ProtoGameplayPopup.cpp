// Sarillo Creative Co.


#include "UI/PlayerDisplay/ProtoGameplayPopup.h"

#include "Components/TextBlock.h"
#include "TimerManager.h"

void UProtoGameplayPopup::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(GameplayPopupText))
	{
		GameplayPopupText->SetText(FText::GetEmpty());
	}

	if (bHideWidgetWhenEmpty)
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoGameplayPopup::QueueGameplayMessage(const FText& Message, float DisplayTimeOverride)
{
	if (Message.IsEmpty())
	{
		return;
	}

	FProtoGameplayPopupMessage QueuedMessage;
	QueuedMessage.Message = Message;
	QueuedMessage.DisplayTime = DisplayTimeOverride > 0.f ? DisplayTimeOverride : DefaultDisplayTime;
	MessageQueue.Add(QueuedMessage);

	if (!bShowingMessage)
	{
		ShowNextMessage();
	}
}

void UProtoGameplayPopup::ClearGameplayMessages()
{
	MessageQueue.Reset();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CurrentMessageTimerHandle);
	}

	HideCurrentMessage();
}

void UProtoGameplayPopup::ShowNextMessage()
{
	if (MessageQueue.IsEmpty())
	{
		HideCurrentMessage();
		return;
	}

	const FProtoGameplayPopupMessage QueuedMessage = MessageQueue[0];
	MessageQueue.RemoveAt(0);

	bShowingMessage = true;
	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (IsValid(GameplayPopupText))
	{
		GameplayPopupText->SetText(QueuedMessage.Message);
	}

	K2_OnGameplayPopupShown(QueuedMessage.Message);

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

void UProtoGameplayPopup::HideCurrentMessage()
{
	bShowingMessage = false;

	if (IsValid(GameplayPopupText))
	{
		GameplayPopupText->SetText(FText::GetEmpty());
	}

	if (bHideWidgetWhenEmpty)
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}

	K2_OnGameplayPopupHidden();
}
