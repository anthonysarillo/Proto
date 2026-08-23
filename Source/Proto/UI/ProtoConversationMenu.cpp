// Sarillo Creative Co.

#include "UI/ProtoConversationMenu.h"

#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Contact/ProtoContactableComponent.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "TimerManager.h"

void UProtoConversationResponseEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(ResponseButton))
	{
		ResponseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResponseButtonClicked);
	}
}

void UProtoConversationResponseEntry::SetResponseTopic(const FProtoConversationTopic& NewResponseTopic, AProtoPlayerState* InteractingPlayerState)
{
	ResponseTopic = NewResponseTopic;

	if (IsValid(ResponseText))
	{
		ResponseText->SetText(ResponseTopic.TopicText);
	}

	const UProtoHumanComponent* HumanComponent = IsValid(InteractingPlayerState)
		? InteractingPlayerState->GetHumanComponent()
		: nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(InteractingPlayerState)
		? InteractingPlayerState->GetTalentComponent()
		: nullptr;

	SetCheckText(HumanCheckText, BuildHumanCheckText(ResponseTopic, HumanComponent));
	SetCheckText(TalentCheckText, BuildTalentCheckText(ResponseTopic, TalentComponent));
}

FText UProtoConversationResponseEntry::BuildHumanCheckText(const FProtoConversationTopic& Topic, const UProtoHumanComponent* HumanComponent) const
{
	if (!Topic.bRequiresHumanCheck)
	{
		return FText::GetEmpty();
	}

	const int32 CurrentValue = IsValid(HumanComponent)
		? HumanComponent->GetEffectiveValue(Topic.RequiredHumanAttribute)
		: 0;

	return FText::Format(
		NSLOCTEXT("ProtoConversation", "HumanCheckFormat", "[{0} {1}/{2}]"),
		GetHumanAttributeDisplayName(Topic.RequiredHumanAttribute),
		FText::AsNumber(CurrentValue),
		FText::AsNumber(Topic.RequiredHumanValue));
}

FText UProtoConversationResponseEntry::BuildTalentCheckText(const FProtoConversationTopic& Topic, const UProtoTalentComponent* TalentComponent) const
{
	if (!Topic.bRequiresTalentCheck || !IsValid(Topic.RequiredTalent))
	{
		return FText::GetEmpty();
	}

	const int32 CurrentValue = IsValid(TalentComponent)
		? TalentComponent->GetTalentValue(Topic.RequiredTalent)
		: 0;

	const FText TalentName = Topic.RequiredTalent->DisplayName.IsEmpty()
		? FText::FromName(Topic.RequiredTalent->TalentId)
		: Topic.RequiredTalent->DisplayName;

	return FText::Format(
		NSLOCTEXT("ProtoConversation", "TalentCheckFormat", "[{0} {1}/{2}]"),
		TalentName,
		FText::AsNumber(CurrentValue),
		FText::AsNumber(Topic.RequiredTalentValue));
}

FText UProtoConversationResponseEntry::GetHumanAttributeDisplayName(EProtoHumanAttribute HumanAttribute) const
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return NSLOCTEXT("ProtoHuman", "HeartName", "Heart");
	case EProtoHumanAttribute::Utility:
		return NSLOCTEXT("ProtoHuman", "UtilityName", "Utility");
	case EProtoHumanAttribute::Muscle:
		return NSLOCTEXT("ProtoHuman", "MuscleName", "Muscle");
	case EProtoHumanAttribute::Acumen:
		return NSLOCTEXT("ProtoHuman", "AcumenName", "Acumen");
	case EProtoHumanAttribute::Nerve:
		return NSLOCTEXT("ProtoHuman", "NerveName", "Nerve");
	default:
		return FText::GetEmpty();
	}
}

void UProtoConversationResponseEntry::SetCheckText(UTextBlock* CheckTextBlock, const FText& CheckText)
{
	if (!IsValid(CheckTextBlock))
	{
		return;
	}

	CheckTextBlock->SetText(CheckText);
	CheckTextBlock->SetVisibility(CheckText.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UProtoConversationResponseEntry::HandleResponseButtonClicked()
{
	OnResponseClicked.Broadcast(ResponseTopic);
}

void UProtoConversationMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseButtonClicked);
	}
}

void UProtoConversationMenu::StartConversation(AActor* NewSpeakerActor, UProtoConversationData* NewConversationData)
{
	SpeakerActor = NewSpeakerActor;
	ConversationData = NewConversationData;
	bPendingEndAfterSpeakerLine = false;
	bPendingOpenVendorAfterSpeakerLine = false;

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpeakerLineTimerHandle);
	}

	if (!IsValid(ConversationData))
	{
		EndConversation();
		return;
	}

	if (IsValid(SpeakerNameText))
	{
		SpeakerNameText->SetText(ResolveSpeakerName());
	}

	ShowTopic(ConversationData->GetStartingTopic());
}

void UProtoConversationMenu::EndConversation()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpeakerLineTimerHandle);
	}

	if (IsValid(ResponseScrollBox))
	{
		ResponseScrollBox->ClearChildren();
	}

	CurrentTopicId = NAME_None;
	bPendingEndAfterSpeakerLine = false;
	bPendingOpenVendorAfterSpeakerLine = false;
	SpeakerActor = nullptr;
	ConversationData = nullptr;
	OnConversationClosed.Broadcast();
}

void UProtoConversationMenu::ShowTopic(const FProtoConversationTopic& Topic)
{
	CurrentTopicId = Topic.TopicId;
	bPendingEndAfterSpeakerLine = Topic.bEndsConversation;
	bPendingOpenVendorAfterSpeakerLine = Topic.bOpensVendor;

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpeakerLineTimerHandle);
	}

	if (IsValid(SpeakerLineText))
	{
		SpeakerLineText->SetText(Topic.SpeakerResponseText);
	}

	if (IsValid(ResponseScrollBox))
	{
		ResponseScrollBox->ClearChildren();
	}

	if (IsValid(ConversationSwitcher) && IsValid(SpeakerLineWidget))
	{
		ConversationSwitcher->SetActiveWidget(SpeakerLineWidget);
	}

	const float SpeakerLineDisplayTime = CalculateSpeakerLineDisplayTime(Topic.SpeakerResponseText);
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			SpeakerLineTimerHandle,
			this,
			&ThisClass::ShowResponsesForCurrentTopic,
			SpeakerLineDisplayTime,
			false);
	}
	else
	{
		ShowResponsesForCurrentTopic();
	}
}

void UProtoConversationMenu::RebuildResponses()
{
	if (!IsValid(ResponseScrollBox))
	{
		return;
	}

	ResponseScrollBox->ClearChildren();
	if (!IsValid(ConversationData) || !ResponseEntryClass)
	{
		return;
	}

	for (const FProtoConversationTopic& ResponseTopic : ConversationData->GetResponsesForTopic(CurrentTopicId))
	{
		UProtoConversationResponseEntry* ResponseEntry = CreateWidget<UProtoConversationResponseEntry>(GetOwningPlayer(), ResponseEntryClass);
		if (!IsValid(ResponseEntry))
		{
			continue;
		}

		ResponseEntry->SetResponseTopic(ResponseTopic, GetProtoPlayerState());
		ResponseEntry->OnResponseClicked.AddUniqueDynamic(this, &ThisClass::HandleResponseClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(ResponseScrollBox->AddChild(ResponseEntry)))
		{
			EntrySlot->SetPadding(ResponseEntryPadding);
			EntrySlot->SetHorizontalAlignment(ResponseEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(ResponseEntryVerticalAlignment);
		}
	}
}

void UProtoConversationMenu::ShowResponsesForCurrentTopic()
{
	if (bPendingOpenVendorAfterSpeakerLine)
	{
		AActor* VendorActor = SpeakerActor;
		if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
		{
			EndConversation();
			ProtoPlayerController->ShowVendorMenu(VendorActor);
			return;
		}

		EndConversation();
		return;
	}

	if (bPendingEndAfterSpeakerLine)
	{
		EndConversation();
		return;
	}

	RebuildResponses();

	if (IsValid(ConversationSwitcher) && IsValid(ResponseListWidget))
	{
		ConversationSwitcher->SetActiveWidget(ResponseListWidget);
	}
}

float UProtoConversationMenu::CalculateSpeakerLineDisplayTime(const FText& SpeakerLine) const
{
	const int32 SpeakerLineLength = SpeakerLine.ToString().Len();
	const float RawDisplayTime = static_cast<float>(SpeakerLineLength) * SpeakerLineSecondsPerCharacter;
	return FMath::Clamp(RawDisplayTime, MinimumSpeakerLineDisplayTime, MaximumSpeakerLineDisplayTime);
}

FText UProtoConversationMenu::ResolveSpeakerName() const
{
	if (IsValid(ConversationData) && !ConversationData->SpeakerDisplayName.IsEmpty())
	{
		return ConversationData->SpeakerDisplayName;
	}

	if (IsValid(SpeakerActor))
	{
		if (const UProtoContactableComponent* ContactableComponent = SpeakerActor->FindComponentByClass<UProtoContactableComponent>())
		{
			if (!ContactableComponent->GetDisplayName().IsEmpty())
			{
				return ContactableComponent->GetDisplayName();
			}
		}

		return FText::FromString(SpeakerActor->GetName());
	}

	return FText::GetEmpty();
}

AProtoPlayerController* UProtoConversationMenu::GetProtoPlayerController() const
{
	return Cast<AProtoPlayerController>(GetOwningPlayer());
}

AProtoPlayerState* UProtoConversationMenu::GetProtoPlayerState() const
{
	const AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	return IsValid(ProtoPlayerController) ? ProtoPlayerController->GetPlayerState<AProtoPlayerState>() : nullptr;
}

void UProtoConversationMenu::HandleResponseClicked(FProtoConversationTopic ResponseTopic)
{
	if (!IsValid(ConversationData))
	{
		EndConversation();
		return;
	}

	if (ResponseTopic.NextTopicId != NAME_None)
	{
		FProtoConversationTopic NextTopic;
		if (ConversationData->FindTopic(ResponseTopic.NextTopicId, NextTopic))
		{
			ShowTopic(NextTopic);
			return;
		}
	}

	ShowTopic(ResponseTopic);
}

void UProtoConversationMenu::HandleCloseButtonClicked()
{
	EndConversation();
}
