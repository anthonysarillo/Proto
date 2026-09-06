// Sarillo Creative Co.

#include "UI/ProtoConversationMenu.h"

#include "AbilitySystemComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Contact/ProtoContactableComponent.h"
#include "Conversation/ProtoConversationComponent.h"
#include "Conversation/ProtoConversationData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Quests/ProtoQuestData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoRewardFunctionLibrary.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "Combat/ProtoDamageTypes.h"
#include "TimerManager.h"

namespace
{
bool AreQuestDataEquivalent(const UProtoQuestData* LeftQuestData, const UProtoQuestData* RightQuestData)
{
	if (LeftQuestData == RightQuestData)
	{
		return true;
	}

	return IsValid(LeftQuestData)
		&& IsValid(RightQuestData)
		&& LeftQuestData->QuestId != NAME_None
		&& LeftQuestData->QuestId == RightQuestData->QuestId;
}

FText GetTalentDisplayName(const UProtoTalentData* TalentData)
{
	if (!IsValid(TalentData))
	{
		return NSLOCTEXT("ProtoConversation", "TalentFallbackName", "Talent");
	}

	return TalentData->DisplayName.IsEmpty()
		? FText::FromName(TalentData->TalentId)
		: TalentData->DisplayName;
}

bool DoesPlayerNeedConversationFullHeal(AProtoPlayer* ProtoPlayer)
{
	if (!IsValid(ProtoPlayer) || ProtoPlayer->IsDead())
	{
		return false;
	}

	const UProtoAttributeSet* AttributeSet = ProtoPlayer->GetAttributeSet();
	if (IsValid(AttributeSet))
	{
		const float MaxHealth = FMath::Max(0.f, AttributeSet->GetMaxHealth());
		const float CurrentHealth = FMath::Clamp(AttributeSet->GetHealth(), 0.f, MaxHealth);
		if (!FMath::IsNearlyEqual(CurrentHealth, MaxHealth))
		{
			return true;
		}
	}

	static constexpr EProtoBodyPart BodyParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};

	for (const EProtoBodyPart BodyPart : BodyParts)
	{
		if (ProtoPlayer->IsBodyPartCrippled(BodyPart) || ProtoPlayer->GetBodyPartConditionPercent(BodyPart) < 1.f)
		{
			return true;
		}
	}

	return false;
}
}

void UProtoConversationResponseEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(ResponseButton))
	{
		ResponseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResponseButtonClicked);
	}
}

void UProtoConversationResponseEntry::SetResponseTopic(const FProtoConversationTopic& NewResponseTopic, AProtoPlayerState* InteractingPlayerState, bool bAlreadySelected)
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

	if (IsValid(ResponseButton))
	{
		ResponseButton->SetIsEnabled(CanSelectResponse(ResponseTopic, HumanComponent, TalentComponent, bAlreadySelected));
	}
}

FText UProtoConversationResponseEntry::BuildHumanCheckText(const FProtoConversationTopic& Topic, const UProtoHumanComponent* HumanComponent) const
{
	TArray<FText> CheckParts;
	for (const FProtoHumanCheck& HumanCheck : Topic.HumanChecks)
	{
		const int32 CurrentValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(HumanCheck.HumanAttribute)
			: 0;

		CheckParts.Add(FText::Format(
			NSLOCTEXT("ProtoConversation", "HumanCheckFormat", "[{0} {1}/{2}]"),
			UProtoHumanComponent::GetHumanAttributeDisplayName(HumanCheck.HumanAttribute),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(HumanCheck.RequiredValue)));
	}

	if (Topic.bRequiresHumanCheck)
	{
		const int32 CurrentValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(Topic.RequiredHumanAttribute)
			: 0;

		CheckParts.Add(FText::Format(
			NSLOCTEXT("ProtoConversation", "LegacyHumanCheckFormat", "[{0} {1}/{2}]"),
			UProtoHumanComponent::GetHumanAttributeDisplayName(Topic.RequiredHumanAttribute),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(Topic.RequiredHumanValue)));
	}

	return FText::Join(NSLOCTEXT("ProtoConversation", "CheckTextSeparator", " "), CheckParts);
}

FText UProtoConversationResponseEntry::BuildTalentCheckText(const FProtoConversationTopic& Topic, const UProtoTalentComponent* TalentComponent) const
{
	TArray<FText> CheckParts;
	for (const FProtoTalentCheck& TalentCheck : Topic.TalentChecks)
	{
		if (!IsValid(TalentCheck.TalentData))
		{
			continue;
		}

		const int32 CurrentValue = IsValid(TalentComponent)
			? TalentComponent->GetTalentValue(TalentCheck.TalentData)
			: 0;

		CheckParts.Add(FText::Format(
			NSLOCTEXT("ProtoConversation", "TalentCheckFormat", "[{0} {1}/{2}]"),
			GetTalentDisplayName(TalentCheck.TalentData),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(TalentCheck.RequiredValue)));
	}

	if (Topic.bRequiresTalentCheck && IsValid(Topic.RequiredTalent))
	{
		const int32 CurrentValue = IsValid(TalentComponent)
			? TalentComponent->GetTalentValue(Topic.RequiredTalent)
			: 0;

		CheckParts.Add(FText::Format(
			NSLOCTEXT("ProtoConversation", "LegacyTalentCheckFormat", "[{0} {1}/{2}]"),
			GetTalentDisplayName(Topic.RequiredTalent),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(Topic.RequiredTalentValue)));
	}

	return FText::Join(NSLOCTEXT("ProtoConversation", "CheckTextSeparator", " "), CheckParts);
}

bool UProtoConversationResponseEntry::CanSelectResponse(const FProtoConversationTopic& Topic, const UProtoHumanComponent* HumanComponent, const UProtoTalentComponent* TalentComponent, bool bAlreadySelected) const
{
	if (Topic.bSelectOnce && bAlreadySelected)
	{
		return false;
	}

	if (!Topic.bDisableWhenChecksFail)
	{
		return true;
	}

	for (const FProtoHumanCheck& HumanCheck : Topic.HumanChecks)
	{
		const int32 CurrentHumanValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(HumanCheck.HumanAttribute)
			: 0;
		if (CurrentHumanValue < HumanCheck.RequiredValue)
		{
			return false;
		}
	}

	if (Topic.bRequiresHumanCheck)
	{
		const int32 CurrentHumanValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(Topic.RequiredHumanAttribute)
			: 0;
		if (CurrentHumanValue < Topic.RequiredHumanValue)
		{
			return false;
		}
	}

	for (const FProtoTalentCheck& TalentCheck : Topic.TalentChecks)
	{
		const int32 CurrentTalentValue = IsValid(TalentComponent) && IsValid(TalentCheck.TalentData)
			? TalentComponent->GetTalentValue(TalentCheck.TalentData)
			: 0;
		if (CurrentTalentValue < TalentCheck.RequiredValue)
		{
			return false;
		}
	}

	if (Topic.bRequiresTalentCheck)
	{
		const int32 CurrentTalentValue = IsValid(TalentComponent) && IsValid(Topic.RequiredTalent)
			? TalentComponent->GetTalentValue(Topic.RequiredTalent)
			: 0;
		if (CurrentTalentValue < Topic.RequiredTalentValue)
		{
			return false;
		}
	}

	return true;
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
	bPendingIntimidateSpeakerOnClose = false;
	PendingIntimidationFleeSeconds = 0.f;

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
	ApplyPendingConversationIntimidation();

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpeakerLineTimerHandle);
	}

	if (IsValid(ResponseScrollBox))
	{
		ResponseScrollBox->ClearChildren();
	}

	CurrentTopicId = NAME_None;
	ReturnToParentTopicIdAfterSpeakerLine = NAME_None;
	bPendingEndAfterSpeakerLine = false;
	bPendingOpenVendorAfterSpeakerLine = false;
	bPendingIntimidateSpeakerOnClose = false;
	PendingIntimidationFleeSeconds = 0.f;
	SpeakerActor = nullptr;
	ConversationData = nullptr;
	OnConversationClosed.Broadcast();
}

void UProtoConversationMenu::ResumeConversationAfterVendor()
{
	bPendingOpenVendorAfterSpeakerLine = false;
	ShowResponsesForCurrentTopic();
}

void UProtoConversationMenu::ShowTopic(const FProtoConversationTopic& Topic)
{
	CurrentTopicId = Topic.TopicId;
	ReturnToParentTopicIdAfterSpeakerLine = Topic.ParentTopicId;
	bPendingEndAfterSpeakerLine = Topic.bEndsConversation
		|| (Topic.ServiceAction != EProtoConversationServiceAction::None && Topic.bEndConversationOnServiceSuccess);
	bPendingOpenVendorAfterSpeakerLine = Topic.bOpensVendor;
	ApplyTopicActions(Topic);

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

int32 UProtoConversationMenu::RebuildResponses()
{
	if (!IsValid(ResponseScrollBox))
	{
		return 0;
	}

	ResponseScrollBox->ClearChildren();
	if (!IsValid(ConversationData) || !ResponseEntryClass)
	{
		return 0;
	}

	int32 AddedResponseCount = 0;
	for (const FProtoConversationTopic& ResponseTopic : ConversationData->GetResponsesForTopic(CurrentTopicId))
	{
		if (!DoesTopicPassConditions(ResponseTopic))
		{
			continue;
		}

		const UProtoConversationComponent* SpeakerConversationComponent = GetSpeakerConversationComponent();
		const bool bAlreadySelected = IsValid(SpeakerConversationComponent)
			&& SpeakerConversationComponent->HasSelectedOneTimeTopic(ResponseTopic.TopicId);
		if (ResponseTopic.bSelectOnce && ResponseTopic.bHideAfterSelected && bAlreadySelected)
		{
			continue;
		}

		UProtoConversationResponseEntry* ResponseEntry = CreateWidget<UProtoConversationResponseEntry>(GetOwningPlayer(), ResponseEntryClass);
		if (!IsValid(ResponseEntry))
		{
			continue;
		}

		ResponseEntry->SetResponseTopic(ResponseTopic, GetProtoPlayerState(), bAlreadySelected);
		ResponseEntry->OnResponseClicked.AddUniqueDynamic(this, &ThisClass::HandleResponseClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(ResponseScrollBox->AddChild(ResponseEntry)))
		{
			EntrySlot->SetPadding(ResponseEntryPadding);
			EntrySlot->SetHorizontalAlignment(ResponseEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(ResponseEntryVerticalAlignment);
		}

		++AddedResponseCount;
	}

	return AddedResponseCount;
}

void UProtoConversationMenu::ShowResponsesForCurrentTopic()
{
	if (bPendingOpenVendorAfterSpeakerLine)
	{
		AActor* VendorActor = SpeakerActor;
		if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
		{
			bPendingOpenVendorAfterSpeakerLine = false;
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

	int32 AddedResponseCount = RebuildResponses();
	if (AddedResponseCount <= 0 && ReturnToParentTopicIdAfterSpeakerLine != NAME_None)
	{
		CurrentTopicId = ReturnToParentTopicIdAfterSpeakerLine;
		ReturnToParentTopicIdAfterSpeakerLine = NAME_None;
		AddedResponseCount = RebuildResponses();
	}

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

UProtoConversationComponent* UProtoConversationMenu::GetSpeakerConversationComponent() const
{
	return IsValid(SpeakerActor)
		? SpeakerActor->FindComponentByClass<UProtoConversationComponent>()
		: nullptr;
}

bool UProtoConversationMenu::CanSelectResponse(const FProtoConversationTopic& ResponseTopic) const
{
	if (!DoesTopicPassConditions(ResponseTopic))
	{
		return false;
	}

	const UProtoConversationComponent* SpeakerConversationComponent = GetSpeakerConversationComponent();
	if (ResponseTopic.bSelectOnce
		&& IsValid(SpeakerConversationComponent)
		&& SpeakerConversationComponent->HasSelectedOneTimeTopic(ResponseTopic.TopicId))
	{
		return false;
	}

	if (!ResponseTopic.bDisableWhenChecksFail)
	{
		return true;
	}

	const AProtoPlayerState* ProtoPlayerState = GetProtoPlayerState();
	const UProtoHumanComponent* HumanComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetHumanComponent()
		: nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetTalentComponent()
		: nullptr;

	for (const FProtoHumanCheck& HumanCheck : ResponseTopic.HumanChecks)
	{
		const int32 CurrentHumanValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(HumanCheck.HumanAttribute)
			: 0;
		if (CurrentHumanValue < HumanCheck.RequiredValue)
		{
			return false;
		}
	}

	if (ResponseTopic.bRequiresHumanCheck)
	{
		const int32 CurrentHumanValue = IsValid(HumanComponent)
			? HumanComponent->GetEffectiveValue(ResponseTopic.RequiredHumanAttribute)
			: 0;
		if (CurrentHumanValue < ResponseTopic.RequiredHumanValue)
		{
			return false;
		}
	}

	for (const FProtoTalentCheck& TalentCheck : ResponseTopic.TalentChecks)
	{
		const int32 CurrentTalentValue = IsValid(TalentComponent) && IsValid(TalentCheck.TalentData)
			? TalentComponent->GetTalentValue(TalentCheck.TalentData)
			: 0;
		if (CurrentTalentValue < TalentCheck.RequiredValue)
		{
			return false;
		}
	}

	if (ResponseTopic.bRequiresTalentCheck)
	{
		const int32 CurrentTalentValue = IsValid(TalentComponent) && IsValid(ResponseTopic.RequiredTalent)
			? TalentComponent->GetTalentValue(ResponseTopic.RequiredTalent)
			: 0;
		if (CurrentTalentValue < ResponseTopic.RequiredTalentValue)
		{
			return false;
		}
	}

	return true;
}

bool UProtoConversationMenu::DoesTopicPassConditions(const FProtoConversationTopic& Topic) const
{
	const FProtoConversationConditions& Conditions = Topic.Conditions;
	const AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	const AProtoPlayer* ProtoPlayer = IsValid(ProtoPlayerController)
		? Cast<AProtoPlayer>(ProtoPlayerController->GetPawn())
		: nullptr;
	const AProtoPlayerState* ProtoPlayerState = GetProtoPlayerState();

	if (Conditions.bRequiresQuestStatus)
	{
		const UProtoQuestComponent* QuestComponent = IsValid(ProtoPlayer)
			? ProtoPlayer->GetQuestComponent()
			: nullptr;

		bool bFoundMatchingQuest = false;
		FProtoActiveQuest MatchingQuest;
		if (IsValid(QuestComponent) && IsValid(Conditions.RequiredQuest))
		{
			for (const FProtoActiveQuest& Quest : QuestComponent->GetQuests())
			{
				if (AreQuestDataEquivalent(Quest.QuestData, Conditions.RequiredQuest))
				{
					MatchingQuest = Quest;
					bFoundMatchingQuest = true;
					break;
				}
			}
		}

		if (!DoesQuestMatchStatus(bFoundMatchingQuest, MatchingQuest, Conditions.RequiredQuestStatus, Conditions.RequiredQuestStageNumber))
		{
			return false;
		}
	}

	if (Conditions.bRequiresRecordedEvent && !HasRecordedEvent(Conditions.RequiredRecordedEvent))
	{
		return false;
	}

	if (Conditions.bRequiresEventNotRecorded && HasRecordedEvent(Conditions.RequiredUnrecordedEvent))
	{
		return false;
	}

	if (Conditions.bRequiresRespectRange)
	{
		const UProtoRespectComponent* RespectComponent = IsValid(ProtoPlayerState)
			? ProtoPlayerState->GetRespectComponent()
			: nullptr;
		const int32 Respect = IsValid(RespectComponent) ? RespectComponent->GetRespect() : 0;
		if (Respect < Conditions.MinimumRespect || Respect > Conditions.MaximumRespect)
		{
			return false;
		}
	}

	if (Conditions.bRequiresHonorRange)
	{
		const UProtoHonorComponent* HonorComponent = IsValid(ProtoPlayerState)
			? ProtoPlayerState->GetHonorComponent()
			: nullptr;
		const int32 Honor = IsValid(HonorComponent)
			? HonorComponent->GetHonorForTribe(Conditions.RequiredHonorTribe)
			: 0;
		if (!IsValid(Conditions.RequiredHonorTribe) || Honor < Conditions.MinimumHonor || Honor > Conditions.MaximumHonor)
		{
			return false;
		}
	}

	if (Conditions.bRequiresPlayerLevel)
	{
		const UProtoProgressionComponent* ProgressionComponent = IsValid(ProtoPlayerState)
			? ProtoPlayerState->GetProgressionComponent()
			: nullptr;
		const int32 PlayerLevel = IsValid(ProgressionComponent) ? ProgressionComponent->GetPlayerLevel() : 1;
		if (PlayerLevel < Conditions.MinimumPlayerLevel)
		{
			return false;
		}
	}

	if (Conditions.bRequiresItem && !HasInventoryItem(Conditions.RequiredItem, Conditions.RequiredItemQuantity))
	{
		return false;
	}

	if (Conditions.bRequiresCurrency)
	{
		const UProtoInventoryComponent* InventoryComponent = IsValid(ProtoPlayer)
			? ProtoPlayer->GetInventoryComponent()
			: nullptr;
		const int32 Currency = IsValid(InventoryComponent) ? InventoryComponent->GetCurrency() : 0;
		if (Currency < Conditions.RequiredCurrency)
		{
			return false;
		}
	}

	return true;
}

bool UProtoConversationMenu::HasRecordedEvent(const UProtoEventData* EventData) const
{
	if (!IsValid(EventData))
	{
		return false;
	}

	const AProtoPlayerState* ProtoPlayerState = GetProtoPlayerState();
	const UProtoEventComponent* EventComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetEventComponent()
		: nullptr;
	if (!IsValid(EventComponent))
	{
		return false;
	}

	for (const FProtoRecordedEvent& RecordedEvent : EventComponent->GetRecordedEvents())
	{
		if (RecordedEvent.EventData == EventData)
		{
			return true;
		}
	}

	return false;
}

bool UProtoConversationMenu::HasInventoryItem(const UProtoItemData* ItemData, int32 RequiredQuantity) const
{
	if (!IsValid(ItemData))
	{
		return false;
	}

	const AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	const AProtoPlayer* ProtoPlayer = IsValid(ProtoPlayerController)
		? Cast<AProtoPlayer>(ProtoPlayerController->GetPawn())
		: nullptr;
	const UProtoInventoryComponent* InventoryComponent = IsValid(ProtoPlayer)
		? ProtoPlayer->GetInventoryComponent()
		: nullptr;
	if (!IsValid(InventoryComponent))
	{
		return false;
	}

	int32 FoundQuantity = 0;
	for (const FProtoInventoryEntry& InventoryEntry : InventoryComponent->GetItems())
	{
		if (InventoryEntry.ItemData == ItemData)
		{
			FoundQuantity += InventoryEntry.Quantity;
		}
	}

	return FoundQuantity >= FMath::Max(1, RequiredQuantity);
}

bool UProtoConversationMenu::DoesQuestMatchStatus(bool bFoundQuest, const FProtoActiveQuest& Quest, EProtoConversationQuestStatusCondition RequiredStatus, int32 RequiredStageNumber) const
{
	if (RequiredStatus == EProtoConversationQuestStatusCondition::Inactive)
	{
		return !bFoundQuest || Quest.Status == EProtoQuestRuntimeStatus::Inactive;
	}

	if (!bFoundQuest)
	{
		return false;
	}

	switch (RequiredStatus)
	{
	case EProtoConversationQuestStatusCondition::Any:
		break;
	case EProtoConversationQuestStatusCondition::Active:
		if (Quest.Status != EProtoQuestRuntimeStatus::Active)
		{
			return false;
		}
		break;
	case EProtoConversationQuestStatusCondition::Completed:
		if (Quest.Status != EProtoQuestRuntimeStatus::Completed)
		{
			return false;
		}
		break;
	case EProtoConversationQuestStatusCondition::Failed:
		if (Quest.Status != EProtoQuestRuntimeStatus::Failed)
		{
			return false;
		}
		break;
	case EProtoConversationQuestStatusCondition::Inactive:
	default:
		break;
	}

	return RequiredStageNumber <= 0 || Quest.CurrentStageNumber == RequiredStageNumber;
}

bool UProtoConversationMenu::TryApplyConversationServiceAction(const FProtoConversationTopic& Topic)
{
	if (Topic.ServiceAction == EProtoConversationServiceAction::None)
	{
		return true;
	}

	AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	AProtoPlayer* ProtoPlayer = IsValid(ProtoPlayerController)
		? Cast<AProtoPlayer>(ProtoPlayerController->GetPawn())
		: nullptr;
	if (!IsValid(ProtoPlayer))
	{
		return false;
	}

	switch (Topic.ServiceAction)
	{
	case EProtoConversationServiceAction::FullyHealPlayer:
		{
			UProtoInventoryComponent* InventoryComponent = ProtoPlayer->GetInventoryComponent();
			const int32 ServiceCost = FMath::Max(0, Topic.ServiceCost);

			if (ServiceCost > 0 && (!IsValid(InventoryComponent) || InventoryComponent->GetCurrency() < ServiceCost))
			{
				if (IsValid(ProtoPlayerController))
				{
					ProtoPlayerController->QueueGameplayPopupMessage(FText::Format(
						NSLOCTEXT("ProtoConversation", "ServiceMissingCurrency", "You need ${0}."),
						FText::AsNumber(ServiceCost)));
				}
				return false;
			}

			if (!DoesPlayerNeedConversationFullHeal(ProtoPlayer))
			{
				if (IsValid(ProtoPlayerController))
				{
					ProtoPlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoConversation", "AlreadyFullyHealed", "You are already fully healed."));
				}
				return false;
			}

			if (ServiceCost > 0 && !InventoryComponent->RemoveCurrency(ServiceCost))
			{
				return false;
			}

			if (UAbilitySystemComponent* AbilitySystemComponent = ProtoPlayer->GetAbilitySystemComponent())
			{
				if (const UProtoAttributeSet* AttributeSet = ProtoPlayer->GetAttributeSet())
				{
					AbilitySystemComponent->SetNumericAttributeBase(
						UProtoAttributeSet::GetHealthAttribute(),
						FMath::Max(0.f, AttributeSet->GetMaxHealth()));
				}
			}

			ProtoPlayer->RestoreAllBodyPartConditionsToFull();

			if (IsValid(ProtoPlayerController))
			{
				ProtoPlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoConversation", "ServiceFullyHealed", "You were fully healed."));
			}
			return true;
		}
	default:
		break;
	}

	return false;
}

void UProtoConversationMenu::ApplyTopicActions(const FProtoConversationTopic& Topic)
{
	AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	AProtoPlayer* ProtoPlayer = IsValid(ProtoPlayerController)
		? Cast<AProtoPlayer>(ProtoPlayerController->GetPawn())
		: nullptr;
	AProtoPlayerState* ProtoPlayerState = GetProtoPlayerState();

	if (Topic.bSelectOnce)
	{
		if (UProtoConversationComponent* SpeakerConversationComponent = GetSpeakerConversationComponent())
		{
			SpeakerConversationComponent->MarkOneTimeTopicSelected(Topic.TopicId);
		}
	}

	if (IsValid(Topic.EventToRecord) && IsValid(ProtoPlayerState) && IsValid(ProtoPlayerState->GetEventComponent()))
	{
		ProtoPlayerState->GetEventComponent()->RecordEvent(Topic.EventToRecord, ProtoPlayer, SpeakerActor);
	}

	if (Topic.RewardBundle.HasAnyReward())
	{
		UProtoRewardFunctionLibrary::ApplyRewardBundle(ProtoPlayer, Topic.RewardBundle, ProtoPlayer, SpeakerActor);
	}

	if (Topic.bIntimidatesSpeaker && IsValid(ProtoPlayerState))
	{
		const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent();
		if (IsValid(PerkComponent) && PerkComponent->CanUseConversationIntimidation())
		{
			bPendingIntimidateSpeakerOnClose = true;
			PendingIntimidationFleeSeconds = PerkComponent->GetConversationIntimidationFleeSeconds();
		}
	}

	UProtoQuestComponent* QuestComponent = IsValid(ProtoPlayer)
		? ProtoPlayer->GetQuestComponent()
		: nullptr;
	if (!IsValid(QuestComponent))
	{
		return;
	}

	switch (Topic.QuestAction)
	{
	case EProtoConversationQuestAction::StartQuest:
		QuestComponent->StartQuest(Topic.QuestData);
		break;
	case EProtoConversationQuestAction::AdvanceByEvent:
		if (IsValid(Topic.QuestData))
		{
			QuestComponent->AdvanceSpecificQuestByEvent(Topic.QuestData, Topic.QuestEventTag);
		}
		else
		{
			QuestComponent->AdvanceQuestByEvent(Topic.QuestEventTag);
		}
		break;
	case EProtoConversationQuestAction::CompleteQuest:
		QuestComponent->CompleteQuest(Topic.QuestData);
		break;
	case EProtoConversationQuestAction::FailQuest:
		QuestComponent->FailQuest(Topic.QuestData);
		break;
	default:
		break;
	}
}

void UProtoConversationMenu::ApplyPendingConversationIntimidation()
{
	if (!bPendingIntimidateSpeakerOnClose)
	{
		return;
	}

	AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController();
	AActor* IntimidatingActor = IsValid(ProtoPlayerController) ? ProtoPlayerController->GetPawn() : nullptr;
	APawn* SpeakerPawn = Cast<APawn>(SpeakerActor.Get());
	AProtoNonPlayerController* NonPlayerController = IsValid(SpeakerPawn)
		? Cast<AProtoNonPlayerController>(SpeakerPawn->GetController())
		: nullptr;
	if (IsValid(NonPlayerController))
	{
		NonPlayerController->NotifyIntimidationFleeTarget(IntimidatingActor, PendingIntimidationFleeSeconds);
	}
}

void UProtoConversationMenu::HandleResponseClicked(FProtoConversationTopic ResponseTopic)
{
	if (!IsValid(ConversationData))
	{
		EndConversation();
		return;
	}

	if (!CanSelectResponse(ResponseTopic))
	{
		return;
	}

	if (!TryApplyConversationServiceAction(ResponseTopic))
	{
		return;
	}

	if (ResponseTopic.ServiceAction != EProtoConversationServiceAction::None && ResponseTopic.bEndConversationOnServiceSuccess)
	{
		ShowTopic(ResponseTopic);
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
