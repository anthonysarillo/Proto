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
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/World/ProtoTribeData.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"

namespace
{
FGameplayTag ResolveAccessCrimeOwnerTribe(const UProtoAccessData* AccessData)
{
	if (!IsValid(AccessData))
	{
		return FGameplayTag();
	}

	if (AccessData->OwnerTribe.IsValid())
	{
		return AccessData->OwnerTribe;
	}

	if (IsValid(AccessData->OwnerTribeData.Get()) && AccessData->OwnerTribeData->TribeTag.IsValid())
	{
		return AccessData->OwnerTribeData->TribeTag;
	}

	if (IsValid(AccessData->CrimeData))
	{
		if (AccessData->CrimeData->OwnerTribe.IsValid())
		{
			return AccessData->CrimeData->OwnerTribe;
		}

		if (IsValid(AccessData->CrimeData->OwnerTribeData.Get()))
		{
			return AccessData->CrimeData->OwnerTribeData->TribeTag;
		}
	}

	return FGameplayTag();
}

UProtoEventData* ResolveWitnessedIllegalAccessEvent(const UProtoAccessData* AccessData)
{
	if (!IsValid(AccessData))
	{
		return nullptr;
	}

	if (IsValid(AccessData->WitnessedCrimeEvent.Get()))
	{
		return AccessData->WitnessedCrimeEvent.Get();
	}

	if (IsValid(AccessData->CrimeData) && IsValid(AccessData->CrimeData->WitnessedIllegalAccessEvent))
	{
		return AccessData->CrimeData->WitnessedIllegalAccessEvent.Get();
	}

	return AccessData->EventToRecordOnIllegalAccess.Get();
}

UProtoEventData* ResolveUnwitnessedIllegalAccessEvent(const UProtoAccessData* AccessData)
{
	if (!IsValid(AccessData))
	{
		return nullptr;
	}

	if (IsValid(AccessData->UnwitnessedCrimeEvent.Get()))
	{
		return AccessData->UnwitnessedCrimeEvent.Get();
	}

	return IsValid(AccessData->CrimeData) ? AccessData->CrimeData->UnwitnessedIllegalAccessEvent.Get() : nullptr;
}

UProtoEventData* ResolveWitnessedTheftEvent(const UProtoAccessData* AccessData)
{
	if (!IsValid(AccessData))
	{
		return nullptr;
	}

	if (IsValid(AccessData->WitnessedCrimeEvent.Get()))
	{
		return AccessData->WitnessedCrimeEvent.Get();
	}

	if (IsValid(AccessData->CrimeData) && IsValid(AccessData->CrimeData->WitnessedTheftEvent.Get()))
	{
		return AccessData->CrimeData->WitnessedTheftEvent.Get();
	}

	return AccessData->EventToRecordOnIllegalAccess.Get();
}

UProtoEventData* ResolveUnwitnessedTheftEvent(const UProtoAccessData* AccessData)
{
	if (!IsValid(AccessData))
	{
		return nullptr;
	}

	if (IsValid(AccessData->UnwitnessedCrimeEvent.Get()))
	{
		return AccessData->UnwitnessedCrimeEvent.Get();
	}

	return IsValid(AccessData->CrimeData) ? AccessData->CrimeData->UnwitnessedTheftEvent.Get() : nullptr;
}
}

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
	return ResolveAccessCrimeOwnerTribe(AccessData);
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

FText UProtoAccessComponent::GetAccessDisplayName() const
{
	return IsValid(AccessData) ? AccessData->DisplayName : FText::GetEmpty();
}

FText UProtoAccessComponent::GetIllegalActionText() const
{
	return IsValid(AccessData) ? AccessData->IllegalActionText : FText::GetEmpty();
}

bool UProtoAccessComponent::ShouldShowIllegalPrompt() const
{
	return IsOwned() && !IsLocked();
}

bool UProtoAccessComponent::CanBeLockpicked() const
{
	return IsValid(AccessData) && AccessData->bStartsLocked && AccessData->bCanBeLockpicked;
}

int32 UProtoAccessComponent::GetLockDifficultyValue() const
{
	if (!IsValid(AccessData))
	{
		return 0;
	}

	switch (AccessData->LockDifficulty)
	{
	case EProtoLockDifficulty::Easy:
		return 25;
	case EProtoLockDifficulty::Medium:
		return 50;
	case EProtoLockDifficulty::Hard:
		return 75;
	case EProtoLockDifficulty::Master:
		return 100;
	case EProtoLockDifficulty::None:
	default:
		return 0;
	}
}

FText UProtoAccessComponent::GetLockDifficultyText() const
{
	if (!IsValid(AccessData))
	{
		return FText::GetEmpty();
	}

	switch (AccessData->LockDifficulty)
	{
	case EProtoLockDifficulty::Easy:
		return NSLOCTEXT("ProtoAccess", "LockDifficultyEasy", "Easy");
	case EProtoLockDifficulty::Medium:
		return NSLOCTEXT("ProtoAccess", "LockDifficultyMedium", "Medium");
	case EProtoLockDifficulty::Hard:
		return NSLOCTEXT("ProtoAccess", "LockDifficultyHard", "Hard");
	case EProtoLockDifficulty::Master:
		return NSLOCTEXT("ProtoAccess", "LockDifficultyMaster", "Master");
	case EProtoLockDifficulty::None:
	default:
		return NSLOCTEXT("ProtoAccess", "LockDifficultyNone", "None");
	}
}

bool UProtoAccessComponent::CanAttemptLock(AActor* AccessingActor, FText& OutFailureMessage) const
{
	if (!IsLocked())
	{
		return true;
	}

	if (!CanBeLockpicked())
	{
		OutFailureMessage = IsValid(AccessData) ? AccessData->LockedMessage : NSLOCTEXT("ProtoAccess", "LockedDefault", "Locked.");
		return false;
	}

	if (IsValid(AccessData->KeyItem) && HasKey(AccessingActor, AccessData->KeyItem))
	{
		return true;
	}

	if (!AccessData->AccessRoutes.IsEmpty())
	{
		FText RouteFailureMessage;
		if (PassesAccessRoutes(AccessingActor, RouteFailureMessage))
		{
			return true;
		}
	}

	if (IsValid(AccessData->LockpickItem) && !HasKey(AccessingActor, AccessData->LockpickItem))
	{
		OutFailureMessage = NSLOCTEXT("ProtoAccess", "MissingLockpick", "Requires a lockpick.");
		return false;
	}

	const int32 LocksmithValue = GetTalentValue(AccessingActor, AccessData->LocksmithTalent);
	const int32 RequiredValue = GetLockDifficultyValue();
	if (LocksmithValue < RequiredValue)
	{
		const FText TalentName = IsValid(AccessData->LocksmithTalent) && !AccessData->LocksmithTalent->DisplayName.IsEmpty()
			? AccessData->LocksmithTalent->DisplayName
			: NSLOCTEXT("ProtoAccess", "LocksmithFallbackName", "Locksmith");
		OutFailureMessage = FText::Format(
			NSLOCTEXT("ProtoAccess", "LockTalentRequirementFailedFormat", "You need {0}: {1} to unlock."),
			TalentName,
			FText::AsNumber(RequiredValue));
		return false;
	}

	return true;
}

bool UProtoAccessComponent::Unlock(AActor* AccessingActor, bool bRecordUnlockEvent)
{
	if (!IsLocked())
	{
		return true;
	}

	bUnlocked = true;
	if (bRecordUnlockEvent)
	{
		RecordAccessEvent(AccessingActor, AccessData, false);
	}
	return true;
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
			Unlock(AccessingActor, true);
			Result.bUnlockedByKey = true;
			Result.Message = NSLOCTEXT("ProtoAccess", "UnlockedWithKey", "Unlocked.");
		}
		else if (!AccessData->AccessRoutes.IsEmpty() && PassesAccessRoutes(AccessingActor, Result.Message))
		{
			Unlock(AccessingActor, true);
			Result.Message = NSLOCTEXT("ProtoAccess", "UnlockedByAccessRoute", "Unlocked.");
		}
		else
		{
			FText LockFailureMessage;
			Result.bCanAttemptLock = CanAttemptLock(AccessingActor, LockFailureMessage);
			Result.bAllowed = false;
			Result.Message = Result.bCanAttemptLock ? AccessData->LockedMessage : LockFailureMessage;
			return Result;
		}
	}

	FText RequirementFailure;
	if (!PassesAccessRoutes(AccessingActor, RequirementFailure)
		|| !PassesHumanCheck(AccessingActor, RequirementFailure)
		|| !PassesTalentCheck(AccessingActor, RequirementFailure))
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

void UProtoAccessComponent::ReportTheft(AActor* StealingActor, AActor* TheftTargetActor) const
{
	if (!IsOwned() || !IsValid(StealingActor) || !IsValid(AccessData))
	{
		return;
	}

	const UProtoCrimeData* SourceCrimeData = AccessData->CrimeData;
	UProtoCrimeFunctionLibrary::ReportCrime(
		GetOwner(),
		StealingActor,
		IsValid(TheftTargetActor) ? TheftTargetActor : GetOwner(),
		ResolveAccessCrimeOwnerTribe(AccessData),
		ResolveWitnessedTheftEvent(AccessData),
		ResolveUnwitnessedTheftEvent(AccessData),
		IsValid(SourceCrimeData) ? SourceCrimeData->WitnessRadius : AccessData->CrimeWitnessRadius,
		IsValid(SourceCrimeData) ? SourceCrimeData->bRequiresLineOfSight : AccessData->bCrimeRequiresLineOfSight,
		IsValid(SourceCrimeData) ? SourceCrimeData->bAlertWitnesses : AccessData->bAlertWitnessesOnCrime,
		IsValid(SourceCrimeData) ? SourceCrimeData->TheftWitnessReaction : EProtoCrimeWitnessReaction::Attack);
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

int32 UProtoAccessComponent::GetHumanValue(AActor* AccessingActor, EProtoHumanAttribute HumanAttribute) const
{
	const AProtoCharacter* Character = Cast<AProtoCharacter>(AccessingActor);
	const AProtoPlayerState* PlayerState = IsValid(Character) ? Character->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoHumanComponent* HumanComponent = IsValid(PlayerState) ? PlayerState->GetHumanComponent() : nullptr;
	return IsValid(HumanComponent) ? HumanComponent->GetEffectiveValue(HumanAttribute) : 0;
}

int32 UProtoAccessComponent::GetTalentValue(AActor* AccessingActor, const UProtoTalentData* TalentData) const
{
	const AProtoCharacter* Character = Cast<AProtoCharacter>(AccessingActor);
	const AProtoPlayerState* PlayerState = IsValid(Character) ? Character->GetPlayerState<AProtoPlayerState>() : nullptr;
	const UProtoTalentComponent* TalentComponent = IsValid(PlayerState) ? PlayerState->GetTalentComponent() : nullptr;
	return IsValid(TalentComponent) ? TalentComponent->GetTalentValue(TalentData) : 0;
}

bool UProtoAccessComponent::PassesAccessRoutes(AActor* AccessingActor, FText& OutFailureMessage) const
{
	if (!IsValid(AccessData) || AccessData->AccessRoutes.IsEmpty())
	{
		return true;
	}

	for (const FProtoCheckRoute& AccessRoute : AccessData->AccessRoutes)
	{
		if (PassesCheckRoute(AccessingActor, AccessRoute))
		{
			return true;
		}
	}

	OutFailureMessage = NSLOCTEXT("ProtoAccess", "AccessRouteRequirementFailed", "You do not meet the requirements.");
	return false;
}

bool UProtoAccessComponent::PassesCheckRoute(AActor* AccessingActor, const FProtoCheckRoute& CheckRoute) const
{
	for (const FProtoHumanCheck& HumanCheck : CheckRoute.HumanChecks)
	{
		if (GetHumanValue(AccessingActor, HumanCheck.HumanAttribute) < HumanCheck.RequiredValue)
		{
			return false;
		}
	}

	for (const FProtoTalentCheck& TalentCheck : CheckRoute.TalentChecks)
	{
		if (!IsValid(TalentCheck.TalentData) || GetTalentValue(AccessingActor, TalentCheck.TalentData) < TalentCheck.RequiredValue)
		{
			return false;
		}
	}

	return !CheckRoute.HumanChecks.IsEmpty() || !CheckRoute.TalentChecks.IsEmpty();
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

	const int32 CurrentValue = GetTalentValue(AccessingActor, AccessData->RequiredTalent);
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

	if (bIllegalEvent)
	{
		const UProtoCrimeData* CrimeData = SourceAccessData->CrimeData;
		UProtoCrimeFunctionLibrary::ReportCrime(
			GetOwner(),
			AccessingActor,
			GetOwner(),
			ResolveAccessCrimeOwnerTribe(SourceAccessData),
			ResolveWitnessedIllegalAccessEvent(SourceAccessData),
			ResolveUnwitnessedIllegalAccessEvent(SourceAccessData),
			IsValid(CrimeData) ? CrimeData->WitnessRadius : SourceAccessData->CrimeWitnessRadius,
			IsValid(CrimeData) ? CrimeData->bRequiresLineOfSight : SourceAccessData->bCrimeRequiresLineOfSight,
			IsValid(CrimeData) ? CrimeData->bAlertWitnesses : SourceAccessData->bAlertWitnessesOnCrime,
			IsValid(CrimeData) ? CrimeData->IllegalAccessWitnessReaction : EProtoCrimeWitnessReaction::Attack);
		return;
	}

	UProtoEventData* EventData = SourceAccessData->EventToRecordOnUnlock.Get();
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
