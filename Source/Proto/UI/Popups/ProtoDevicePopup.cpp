// Sarillo Creative Co.

#include "UI/Popups/ProtoDevicePopup.h"

#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoQuestComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Devices/ProtoDeviceData.h"
#include "Data/Events/ProtoEventData.h"
#include "FunctionLibraries/ProtoRewardFunctionLibrary.h"
#include "UI/Popups/Devices/ProtoDeviceOptionEntry.h"
#include "World/Devices/ProtoDeviceActor.h"

void UProtoDevicePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(CloseButton))
	{
		CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseClicked);
	}
}

void UProtoDevicePopup::OpenDevicePopup(AProtoDeviceActor* NewDeviceActor, UProtoDeviceData* NewDeviceData, AProtoPlayer* NewPlayer)
{
	DeviceActor = NewDeviceActor;
	DeviceData = NewDeviceData;
	Player = NewPlayer;

	if (IsValid(DeviceNameText))
	{
		DeviceNameText->SetText(IsValid(DeviceData) ? DeviceData->DisplayName : NSLOCTEXT("ProtoDevicePopup", "MissingDeviceName", "Device"));
	}

	if (IsValid(ScreenText))
	{
		ScreenText->SetText(IsValid(DeviceData) ? DeviceData->OpeningText : FText::GetEmpty());
	}

	RebuildOptions();
	SetVisibility(ESlateVisibility::Visible);
}

void UProtoDevicePopup::CloseDevicePopup()
{
	SetVisibility(ESlateVisibility::Collapsed);
	DeviceActor = nullptr;
	DeviceData = nullptr;
	Player = nullptr;
	OnDevicePopupClosed.Broadcast();
}

void UProtoDevicePopup::HandleCloseClicked()
{
	CloseDevicePopup();
}

void UProtoDevicePopup::HandleOptionClicked(FName OptionId)
{
	if (!IsValid(DeviceData))
	{
		return;
	}

	for (const FProtoDeviceOption& Option : DeviceData->Options)
	{
		if (Option.OptionId != OptionId)
		{
			continue;
		}

		FText RequirementText;
		FText FailureText;
		if (!MeetsOptionRequirements(Option, RequirementText, FailureText))
		{
			if (AProtoPlayerController* PlayerController = IsValid(Player) ? Player->GetProtoPlayerController() : nullptr)
			{
				PlayerController->QueueGameplayPopupMessage(FailureText);
			}
			return;
		}

		ApplyOption(Option);
		return;
	}
}

void UProtoDevicePopup::RebuildOptions()
{
	if (!IsValid(OptionScrollBox))
	{
		return;
	}

	OptionScrollBox->ClearChildren();
	if (!IsValid(DeviceData) || !OptionEntryClass)
	{
		return;
	}

	for (const FProtoDeviceOption& Option : DeviceData->Options)
	{
		UProtoDeviceOptionEntry* Entry = CreateWidget<UProtoDeviceOptionEntry>(GetOwningPlayer(), OptionEntryClass);
		if (!IsValid(Entry))
		{
			continue;
		}

		FText RequirementText;
		FText FailureText;
		const bool bMeetsRequirements = MeetsOptionRequirements(Option, RequirementText, FailureText);
		const bool bUsed = IsValid(DeviceActor) && DeviceActor->IsOptionUsed(Option.OptionId);
		Entry->SetDeviceOption(Option.OptionId, Option.OptionText, RequirementText, bMeetsRequirements, bUsed);
		Entry->OnOptionClicked.AddUniqueDynamic(this, &ThisClass::HandleOptionClicked);
		OptionScrollBox->AddChild(Entry);
	}
}

bool UProtoDevicePopup::MeetsOptionRequirements(const FProtoDeviceOption& Option, FText& OutRequirementText, FText& OutFailureText) const
{
	AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	bool bMeetsRequirements = true;
	TArray<FText> RequirementParts;

	if (Option.bRequiresHumanCheck)
	{
		const UProtoHumanComponent* HumanComponent = IsValid(PlayerState) ? PlayerState->GetHumanComponent() : nullptr;
		const int32 CurrentValue = IsValid(HumanComponent) ? HumanComponent->GetEffectiveValue(Option.RequiredHumanAttribute) : 0;
		RequirementParts.Add(FText::Format(
			NSLOCTEXT("ProtoDevicePopup", "HumanRequirementFormat", "[{0} {1}/{2}]"),
			GetHumanAttributeText(Option.RequiredHumanAttribute),
			FText::AsNumber(CurrentValue),
			FText::AsNumber(Option.RequiredHumanValue)));
		bMeetsRequirements = bMeetsRequirements && CurrentValue >= Option.RequiredHumanValue;
	}

	if (Option.bRequiresTalentCheck)
	{
		const UProtoTalentComponent* TalentComponent = IsValid(PlayerState) ? PlayerState->GetTalentComponent() : nullptr;
		const int32 CurrentValue = IsValid(TalentComponent) ? TalentComponent->GetTalentValue(Option.RequiredTalent) : 0;
		const FText TalentName = IsValid(Option.RequiredTalent) && !Option.RequiredTalent->DisplayName.IsEmpty()
			? Option.RequiredTalent->DisplayName
			: NSLOCTEXT("ProtoDevicePopup", "TalentFallback", "Talent");
		RequirementParts.Add(FText::Format(
			NSLOCTEXT("ProtoDevicePopup", "TalentRequirementFormat", "[{0} {1}/{2}]"),
			TalentName,
			FText::AsNumber(CurrentValue),
			FText::AsNumber(Option.RequiredTalentValue)));
		bMeetsRequirements = bMeetsRequirements && CurrentValue >= Option.RequiredTalentValue;
	}

	OutRequirementText = FText::Join(NSLOCTEXT("ProtoDevicePopup", "RequirementSeparator", " "), RequirementParts);
	OutFailureText = Option.FailureText.IsEmpty()
		? NSLOCTEXT("ProtoDevicePopup", "DefaultRequirementFailure", "You do not meet the requirements.")
		: Option.FailureText;
	return bMeetsRequirements;
}

void UProtoDevicePopup::ApplyOption(const FProtoDeviceOption& Option)
{
	if (IsValid(ScreenText) && !Option.ResultText.IsEmpty())
	{
		ScreenText->SetText(Option.ResultText);
	}

	AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	if (IsValid(PlayerState))
	{
		if (IsValid(Option.EventToRecord))
		{
			if (UProtoEventComponent* EventComponent = PlayerState->GetEventComponent())
			{
				EventComponent->RecordEvent(Option.EventToRecord, Player, DeviceActor);
			}
		}

		if (UProtoQuestComponent* QuestComponent = IsValid(Player) ? Player->GetQuestComponent() : nullptr)
		{
			if (IsValid(Option.QuestToStart))
			{
				QuestComponent->StartQuest(Option.QuestToStart);
			}

			if (Option.QuestEventTag.IsValid())
			{
				if (IsValid(Option.QuestToAdvance))
				{
					QuestComponent->AdvanceSpecificQuestByEvent(Option.QuestToAdvance, Option.QuestEventTag);
				}
				else
				{
					QuestComponent->AdvanceQuestByEvent(Option.QuestEventTag);
				}
			}
		}
	}

	UProtoRewardFunctionLibrary::ApplyRewardBundle(Player, Option.RewardBundle, Player, DeviceActor);

	if (Option.bOneTimeUse && IsValid(DeviceActor))
	{
		DeviceActor->MarkOptionUsed(Option.OptionId);
	}

	RebuildOptions();

	if (Option.bClosesDevice)
	{
		CloseDevicePopup();
	}
}

FText UProtoDevicePopup::GetHumanAttributeText(EProtoHumanAttribute HumanAttribute) const
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return NSLOCTEXT("ProtoDevicePopup", "HumanHeart", "Heart");
	case EProtoHumanAttribute::Utility:
		return NSLOCTEXT("ProtoDevicePopup", "HumanUtility", "Utility");
	case EProtoHumanAttribute::Muscle:
		return NSLOCTEXT("ProtoDevicePopup", "HumanMuscle", "Muscle");
	case EProtoHumanAttribute::Acumen:
		return NSLOCTEXT("ProtoDevicePopup", "HumanAcumen", "Acumen");
	case EProtoHumanAttribute::Nerve:
	default:
		return NSLOCTEXT("ProtoDevicePopup", "HumanNerve", "Nerve");
	}
}
