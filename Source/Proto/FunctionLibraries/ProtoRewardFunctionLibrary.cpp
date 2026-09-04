// Sarillo Creative Co.

#include "FunctionLibraries/ProtoRewardFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/World/ProtoTribeData.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

namespace
{
AProtoPlayer* ResolveRewardPlayer(AActor* RewardReceiver)
{
	if (AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(RewardReceiver))
	{
		return ProtoPlayer;
	}

	return IsValid(RewardReceiver)
		? Cast<AProtoPlayer>(RewardReceiver->GetInstigator())
		: nullptr;
}

void QueueGameplayRewardMessage(AProtoPlayerController* PlayerController, const FText& Message)
{
	if (IsValid(PlayerController) && !Message.IsEmpty())
	{
		PlayerController->QueueGameplayPopupMessage(Message);
	}
}

void ShowRewardExperiencePopup(AProtoPlayer* ProtoPlayer, UProtoProgressionComponent* ProgressionComponent, int32 ExperienceGained)
{
	if (!IsValid(ProtoPlayer) || !IsValid(ProgressionComponent) || ExperienceGained <= 0)
	{
		return;
	}

	const int32 PreviousPlayerLevel = ProgressionComponent->GetPlayerLevel();
	const int32 PreviousExperience = ProgressionComponent->GetCurrentExperience();
	const int32 PreviousExperienceRequiredForCurrentLevel = ProgressionComponent->GetExperienceRequiredForCurrentLevel();
	const int32 PreviousExperienceRequiredForNextLevel = ProgressionComponent->GetExperienceToNextLevel();
	const int32 ModifiedExperienceGained = ProgressionComponent->CalculateExperienceGain(ExperienceGained);

	ProgressionComponent->AddExperience(ExperienceGained);

	if (AProtoPlayerController* PlayerController = ProtoPlayer->GetProtoPlayerController())
	{
		PlayerController->ShowExperiencePopup(
			ModifiedExperienceGained,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			ProgressionComponent->GetPlayerLevel(),
			ProgressionComponent->GetCurrentExperience(),
			ProgressionComponent->GetExperienceRequiredForCurrentLevel(),
			ProgressionComponent->GetExperienceToNextLevel());
	}
}

bool FullyHealPlayer(AProtoPlayer* ProtoPlayer)
{
	if (!IsValid(ProtoPlayer) || ProtoPlayer->IsDead())
	{
		return false;
	}

	UAbilitySystemComponent* AbilitySystemComponent = ProtoPlayer->GetAbilitySystemComponent();
	const UProtoAttributeSet* AttributeSet = ProtoPlayer->GetAttributeSet();
	bool bAppliedAnyHeal = false;

	if (IsValid(AbilitySystemComponent) && IsValid(AttributeSet))
	{
		const float MaxHealth = FMath::Max(0.f, AttributeSet->GetMaxHealth());
		const float OldHealth = FMath::Clamp(AttributeSet->GetHealth(), 0.f, MaxHealth);
		if (!FMath::IsNearlyEqual(OldHealth, MaxHealth))
		{
			AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), MaxHealth);
			bAppliedAnyHeal = true;
		}
	}

	bAppliedAnyHeal |= ProtoPlayer->RestoreAllBodyPartConditionsToFull();
	return bAppliedAnyHeal;
}
}

bool UProtoRewardFunctionLibrary::ApplyRewardBundle(AActor* RewardReceiver, const FProtoRewardBundle& RewardBundle, AActor* InstigatorActor, AActor* TargetActor)
{
	AProtoPlayer* ProtoPlayer = ResolveRewardPlayer(RewardReceiver);
	if (!IsValid(ProtoPlayer) || !RewardBundle.HasAnyReward())
	{
		return false;
	}

	AProtoPlayerState* ProtoPlayerState = ProtoPlayer->GetPlayerState<AProtoPlayerState>();
	if (!IsValid(ProtoPlayerState))
	{
		return false;
	}

	AProtoPlayerController* PlayerController = ProtoPlayer->GetProtoPlayerController();
	UProtoInventoryComponent* InventoryComponent = ProtoPlayer->GetInventoryComponent();

	if (RewardBundle.CurrencyDelta < 0)
	{
		const int32 CurrencyCost = FMath::Abs(RewardBundle.CurrencyDelta);
		if (!IsValid(InventoryComponent) || InventoryComponent->GetCurrency() < CurrencyCost)
		{
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				NSLOCTEXT("ProtoReward", "NotEnoughCurrencyFormat", "You need ${0}."),
				FText::AsNumber(CurrencyCost)));
			return false;
		}
	}

	bool bAppliedAnyReward = false;

	if (UProtoProgressionComponent* ProgressionComponent = ProtoPlayerState->GetProgressionComponent())
	{
		if (RewardBundle.ExperienceGained > 0)
		{
			ShowRewardExperiencePopup(ProtoPlayer, ProgressionComponent, RewardBundle.ExperienceGained);
			bAppliedAnyReward = true;
		}
	}

	if (IsValid(InventoryComponent))
	{
		if (RewardBundle.CurrencyDelta > 0 && InventoryComponent->AddCurrency(RewardBundle.CurrencyDelta))
		{
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				NSLOCTEXT("ProtoReward", "CurrencyAddedFormat", "Currency added: ${0}"),
				FText::AsNumber(RewardBundle.CurrencyDelta)));
			bAppliedAnyReward = true;
		}
		else if (RewardBundle.CurrencyDelta < 0 && InventoryComponent->RemoveCurrency(FMath::Abs(RewardBundle.CurrencyDelta)))
		{
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				NSLOCTEXT("ProtoReward", "CurrencyRemovedFormat", "Currency removed: ${0}"),
				FText::AsNumber(FMath::Abs(RewardBundle.CurrencyDelta))));
			bAppliedAnyReward = true;
		}

		for (const FProtoRewardItem& RewardItem : RewardBundle.ItemsGiven)
		{
			if (!IsValid(RewardItem.ItemData) || RewardItem.Quantity <= 0)
			{
				continue;
			}

			if (InventoryComponent->AddItem(RewardItem.ItemData, RewardItem.Quantity))
			{
				QueueGameplayRewardMessage(PlayerController, FText::Format(
					NSLOCTEXT("ProtoReward", "ItemAddedFormat", "Added: {0} x{1}"),
					RewardItem.ItemData->DisplayName,
					FText::AsNumber(RewardItem.Quantity)));
				bAppliedAnyReward = true;
			}
		}
	}

	if (UProtoRespectComponent* RespectComponent = ProtoPlayerState->GetRespectComponent())
	{
		if (RewardBundle.RespectDelta != 0)
		{
			RespectComponent->AddRespect(RewardBundle.RespectDelta);
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				RewardBundle.RespectDelta > 0
					? NSLOCTEXT("ProtoReward", "RespectGainedFormat", "Respect gained: +{0}")
					: NSLOCTEXT("ProtoReward", "RespectLostFormat", "Respect lost: {0}"),
				FText::AsNumber(RewardBundle.RespectDelta)));
			bAppliedAnyReward = true;
		}
	}

	if (UProtoHonorComponent* HonorComponent = ProtoPlayerState->GetHonorComponent())
	{
		for (const FProtoRewardHonorDelta& HonorDelta : RewardBundle.HonorDeltas)
		{
			if (!IsValid(HonorDelta.TribeData) || HonorDelta.HonorDelta == 0)
			{
				continue;
			}

			HonorComponent->AddHonorForTribe(HonorDelta.TribeData, HonorDelta.HonorDelta);
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				HonorDelta.HonorDelta > 0
					? NSLOCTEXT("ProtoReward", "HonorGainedFormat", "Honor gained with {0}: +{1}")
					: NSLOCTEXT("ProtoReward", "HonorLostFormat", "Honor lost with {0}: {1}"),
				HonorDelta.TribeData->DisplayName,
				FText::AsNumber(HonorDelta.HonorDelta)));
			bAppliedAnyReward = true;
		}
	}

	if (UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
	{
		if (IsValid(RewardBundle.PerkGiven) && PerkComponent->GrantPerkRank(RewardBundle.PerkGiven))
		{
			QueueGameplayRewardMessage(PlayerController, FText::Format(
				NSLOCTEXT("ProtoReward", "PerkGainedFormat", "Perk gained: {0}"),
				RewardBundle.PerkGiven->DisplayName));
			bAppliedAnyReward = true;
		}
	}

	if (RewardBundle.bFullyHealPlayer && FullyHealPlayer(ProtoPlayer))
	{
		QueueGameplayRewardMessage(PlayerController, NSLOCTEXT("ProtoReward", "PlayerFullyHealed", "You were fully healed."));
		bAppliedAnyReward = true;
	}

	if (UProtoEventComponent* EventComponent = ProtoPlayerState->GetEventComponent())
	{
		if (IsValid(RewardBundle.EventToRecord))
		{
			EventComponent->RecordEvent(
				RewardBundle.EventToRecord,
				IsValid(InstigatorActor) ? InstigatorActor : ProtoPlayer,
				TargetActor);
			bAppliedAnyReward = true;
		}
	}

	return bAppliedAnyReward;
}
