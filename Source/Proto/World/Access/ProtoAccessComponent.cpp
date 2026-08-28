// Sarillo Creative Co.

#include "World/Access/ProtoAccessComponent.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Data/Access/ProtoAccessData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"

UProtoAccessComponent::UProtoAccessComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoAccessComponent::BeginPlay()
{
	Super::BeginPlay();
	SetAccessData(DefaultAccessData, true);
}

void UProtoAccessComponent::SetAccessData(UProtoAccessData* NewAccessData, bool bResetRuntimeState)
{
	AccessData = NewAccessData;
	if (bResetRuntimeState)
	{
		bUnlocked = IsValid(AccessData) ? !AccessData->bStartsLocked : true;
	}
}

bool UProtoAccessComponent::IsLocked() const
{
	return IsValid(AccessData) && AccessData->bStartsLocked && !bUnlocked;
}

bool UProtoAccessComponent::IsOwned() const
{
	return IsValid(AccessData) && AccessData->bOwned;
}

FGameplayTag UProtoAccessComponent::GetOwnerTribe() const
{
	return IsValid(AccessData) ? AccessData->OwnerTribe : FGameplayTag();
}

FText UProtoAccessComponent::GetPromptDetailText() const
{
	if (!IsValid(AccessData))
	{
		return FText::GetEmpty();
	}

	if (IsLocked())
	{
		return AccessData->LockedMessage;
	}

	return IsOwned() ? AccessData->IllegalPromptDetailText : FText::GetEmpty();
}

FText UProtoAccessComponent::GetIllegalActionText() const
{
	return IsValid(AccessData) ? AccessData->IllegalActionText : FText::GetEmpty();
}

bool UProtoAccessComponent::ShouldShowIllegalPrompt() const
{
	return IsOwned() && !IsLocked();
}

FProtoAccessResult UProtoAccessComponent::TryAccess(AActor* AccessingActor)
{
	FProtoAccessResult Result;
	if (!IsValid(AccessData))
	{
		return Result;
	}

	if (IsLocked())
	{
		if (IsValid(AccessData->KeyItem) && HasKey(AccessingActor, AccessData->KeyItem))
		{
			bUnlocked = true;
			Result.bUnlockedByKey = true;
			Result.Message = NSLOCTEXT("ProtoAccess", "UnlockedWithKey", "Unlocked.");
			RecordAccessEvent(AccessingActor, AccessData, false);
		}
		else
		{
			Result.bAllowed = false;
			Result.Message = AccessData->LockedMessage;
			return Result;
		}
	}

	FText RequirementFailure;
	if (!PassesHumanCheck(AccessingActor, RequirementFailure) || !PassesTalentCheck(AccessingActor, RequirementFailure))
	{
		Result.bAllowed = false;
		Result.Message = RequirementFailure;
		return Result;
	}

	if (IsOwned())
	{
		Result.bIllegal = true;
		RecordAccessEvent(AccessingActor, AccessData, true);
	}

	return Result;
}

FProtoSavedAccessState UProtoAccessComponent::MakeSaveData() const
{
	FProtoSavedAccessState SaveData;
	SaveData.bUnlocked = bUnlocked;
	return SaveData;
}

void UProtoAccessComponent::ApplySaveData(const FProtoSavedAccessState& SaveData)
{
	bUnlocked = SaveData.bUnlocked;
}

bool UProtoAccessComponent::HasKey(AActor* AccessingActor, const UProtoItemData* KeyItem) const
{
	const AProtoCharacter* Character = Cast<AProtoCharacter>(AccessingActor);
	const UProtoInventoryComponent* InventoryComponent = IsValid(Character) ? Character->GetInventoryComponent() : nullptr;
	if (!IsValid(InventoryComponent) || !IsValid(KeyItem))
	{
		return false;
	}

	FProtoInventoryEntry InventoryEntry;
	return InventoryComponent->GetInventoryEntry(const_cast<UProtoItemData*>(KeyItem), InventoryEntry) && InventoryEntry.Quantity > 0;
}

bool UProtoAccessComponent::PassesHumanCheck(AActor* AccessingActor, FText& OutFailureMessage) const
{
	if (!IsValid(AccessData) || !AccessData->bRequiresHumanCheck)
	{
		return true;
	}

	const AProtoCharacter* Character = Cast<AProtoCharacter>(AccessingActor);
	const AProtoPlayerState* PlayerState = IsValid(Character) ? Character->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoHumanComponent* HumanComponent = IsValid(PlayerState) ? PlayerState->GetHumanComponent() : nullptr;
	const int32 CurrentValue = IsValid(HumanComponent) ? HumanComponent->GetEffectiveValue(AccessData->RequiredHumanAttribute) : 0;
	if (CurrentValue >= AccessData->RequiredHumanValue)
	{
		return true;
	}

	OutFailureMessage = FText::Format(
		NSLOCTEXT("ProtoAccess", "HumanRequirementFailedFormat", "Requires Human {0}/{1}."),
		FText::AsNumber(CurrentValue),
		FText::AsNumber(AccessData->RequiredHumanValue));
	return false;
}

bool UProtoAccessComponent::PassesTalentCheck(AActor* AccessingActor, FText& OutFailureMessage) const
{
	if (!IsValid(AccessData) || !AccessData->bRequiresTalentCheck)
	{
		return true;
	}

	const AProtoCharacter* Character = Cast<AProtoCharacter>(AccessingActor);
	const AProtoPlayerState* PlayerState = IsValid(Character) ? Character->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(PlayerState) ? PlayerState->GetTalentComponent() : nullptr;
	const int32 CurrentValue = IsValid(TalentComponent) ? TalentComponent->GetTalentValue(AccessData->RequiredTalent) : 0;
	if (CurrentValue >= AccessData->RequiredTalentValue)
	{
		return true;
	}

	const FText TalentName = IsValid(AccessData->RequiredTalent)
		? AccessData->RequiredTalent->DisplayName
		: NSLOCTEXT("ProtoAccess", "TalentRequirementMissingTalentName", "Talent");
	OutFailureMessage = FText::Format(
		NSLOCTEXT("ProtoAccess", "TalentRequirementFailedFormat", "Requires {0} {1}/{2}."),
		TalentName,
		FText::AsNumber(CurrentValue),
		FText::AsNumber(AccessData->RequiredTalentValue));
	return false;
}

void UProtoAccessComponent::RecordAccessEvent(AActor* AccessingActor, UProtoAccessData* SourceAccessData, bool bIllegalEvent) const
{
	if (!IsValid(SourceAccessData))
	{
		return;
	}

	UProtoEventData* EventData = bIllegalEvent
		? SourceAccessData->EventToRecordOnIllegalAccess.Get()
		: SourceAccessData->EventToRecordOnUnlock.Get();
	if (!IsValid(EventData))
	{
		return;
	}

	AProtoPlayer* Player = Cast<AProtoPlayer>(AccessingActor);
	AProtoPlayerState* PlayerState = IsValid(Player) ? Player->GetPlayerState<AProtoPlayerState>() : nullptr;
	UProtoEventComponent* EventComponent = IsValid(PlayerState) ? PlayerState->GetEventComponent() : nullptr;
	if (IsValid(EventComponent))
	{
		EventComponent->RecordEvent(EventData, Player, GetOwner());
	}
}
