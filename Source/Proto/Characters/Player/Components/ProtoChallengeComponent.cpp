// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoChallengeComponent.h"

#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Data/Attributes/ProtoChallengeData.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Items/ProtoWeaponData.h"

UProtoChallengeComponent::UProtoChallengeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoChallengeComponent::BeginPlay()
{
	Super::BeginPlay();
	SortChallenges();
	OnChallengesChanged.Broadcast();
}

void UProtoChallengeComponent::InitializeChallengeDependencies(UProtoProgressionComponent* NewProgressionComponent, UProtoPerkComponent* NewPerkComponent)
{
	ProgressionComponent = NewProgressionComponent;
	PerkComponent = NewPerkComponent;
}

int32 UProtoChallengeComponent::GetCompletedRank(const UProtoChallengeData* ChallengeData) const
{
	const int32 ChallengeIndex = FindChallengeIndex(ChallengeData);
	return Challenges.IsValidIndex(ChallengeIndex) ? Challenges[ChallengeIndex].CompletedRank : 0;
}

void UProtoChallengeComponent::ReportKill(EProtoEnemyType EnemyTypeKilled, FName SpecificEnemyId, UProtoWeaponData* WeaponUsed)
{
	for (FProtoChallengeState& ChallengeState : Challenges)
	{
		const UProtoChallengeData* ChallengeData = ChallengeState.ChallengeData;
		if (!IsValid(ChallengeData))
		{
			continue;
		}

		const bool bRequiresWeaponType = ChallengeData->KillRules.WeaponTypeToUse != EProtoWeaponItemType::None;
		const bool bRequiresEnemyType = ChallengeData->KillRules.EnemyTypeToKill != EProtoEnemyType::None;
		const bool bMatchesEnemyType = !bRequiresEnemyType
			|| ChallengeData->KillRules.EnemyTypeToKill == EnemyTypeKilled
			|| (ChallengeData->KillRules.EnemyTypeToKill == EProtoEnemyType::All && EnemyTypeKilled != EProtoEnemyType::None);
		const bool bRequiresSpecificEnemy = !ChallengeData->KillRules.SpecificEnemyId.IsNone();
		if (!CanProgressChallenge(ChallengeState)
			|| ChallengeData->ChallengeType != EProtoChallengeType::Kill
			|| !bMatchesEnemyType
			|| (bRequiresSpecificEnemy && ChallengeData->KillRules.SpecificEnemyId != SpecificEnemyId)
			|| (bRequiresWeaponType && (!IsValid(WeaponUsed) || WeaponUsed->WeaponItemType != ChallengeData->KillRules.WeaponTypeToUse)))
		{
			continue;
		}

		AddProgress(ChallengeState, 1);
	}
}

void UProtoChallengeComponent::ReportDamage(EProtoBodyPart BodyPartDamaged, EProtoDamageType DamageType, int32 DamageAmount, UProtoWeaponData* WeaponUsed)
{
	for (FProtoChallengeState& ChallengeState : Challenges)
	{
		const UProtoChallengeData* ChallengeData = ChallengeState.ChallengeData;
		if (!IsValid(ChallengeData))
		{
			continue;
		}

		const bool bRequiresWeaponType = ChallengeData->DamageRules.WeaponTypeToUse != EProtoWeaponItemType::None;
		const bool bRequiresBodyPart = ChallengeData->DamageRules.BodyPartToDamage != EProtoBodyPart::None;
		const bool bRequiresDamageType = ChallengeData->DamageRules.DamageType != EProtoDamageType::None;
		if (!CanProgressChallenge(ChallengeState)
			|| ChallengeData->ChallengeType != EProtoChallengeType::Damage
			|| (bRequiresBodyPart && ChallengeData->DamageRules.BodyPartToDamage != BodyPartDamaged)
			|| (bRequiresDamageType && ChallengeData->DamageRules.DamageType != DamageType)
			|| (bRequiresWeaponType && (!IsValid(WeaponUsed) || WeaponUsed->WeaponItemType != ChallengeData->DamageRules.WeaponTypeToUse)))
		{
			continue;
		}

		AddProgress(ChallengeState, FMath::Max(0, DamageAmount));
	}
}

bool UProtoChallengeComponent::ReportOther(FName Requirement, int32 Amount)
{
	bool bProgressed = false;

	for (FProtoChallengeState& ChallengeState : Challenges)
	{
		const UProtoChallengeData* ChallengeData = ChallengeState.ChallengeData;
		if (!IsValid(ChallengeData))
		{
			continue;
		}

		if (!CanProgressChallenge(ChallengeState)
			|| ChallengeData->ChallengeType != EProtoChallengeType::Other
			|| (!ChallengeData->OtherRules.Requirement.IsNone() && ChallengeData->OtherRules.Requirement != Requirement))
		{
			continue;
		}

		bProgressed |= AddProgress(ChallengeState, FMath::Max(0, Amount));
	}

	return bProgressed;
}

FProtoSavedChallengeState UProtoChallengeComponent::MakeSaveData() const
{
	FProtoSavedChallengeState SaveData;
	for (const FProtoChallengeState& Challenge : Challenges)
	{
		if (!IsValid(Challenge.ChallengeData))
		{
			continue;
		}

		FProtoSavedChallengeStateValue SavedChallenge;
		SavedChallenge.ChallengeData = Challenge.ChallengeData;
		SavedChallenge.CurrentAmount = Challenge.CurrentAmount;
		SavedChallenge.CompletedRank = Challenge.CompletedRank;
		SaveData.Challenges.Add(SavedChallenge);
	}

	return SaveData;
}

void UProtoChallengeComponent::ApplySaveData(const FProtoSavedChallengeState& SaveData)
{
	for (FProtoChallengeState& Challenge : Challenges)
	{
		Challenge.CurrentAmount = 0;
		Challenge.CompletedRank = 0;
	}

	for (const FProtoSavedChallengeStateValue& SavedChallenge : SaveData.Challenges)
	{
		UProtoChallengeData* ChallengeData = SavedChallenge.ChallengeData.LoadSynchronous();
		const int32 ChallengeIndex = FindChallengeIndex(ChallengeData);
		if (!Challenges.IsValidIndex(ChallengeIndex))
		{
			continue;
		}

		const int32 TargetAmount = Challenges[ChallengeIndex].ChallengeData->GetTargetAmount();
		Challenges[ChallengeIndex].CurrentAmount = FMath::Clamp(SavedChallenge.CurrentAmount, 0, TargetAmount);
		Challenges[ChallengeIndex].CompletedRank = FMath::Max(0, SavedChallenge.CompletedRank);
	}

	SortChallenges();
	OnChallengesChanged.Broadcast();
}

void UProtoChallengeComponent::SortChallenges()
{
	Challenges.Sort([](const FProtoChallengeState& A, const FProtoChallengeState& B)
	{
		const int32 SortA = IsValid(A.ChallengeData) ? A.ChallengeData->SortOrder : MAX_int32;
		const int32 SortB = IsValid(B.ChallengeData) ? B.ChallengeData->SortOrder : MAX_int32;
		if (SortA != SortB)
		{
			return SortA < SortB;
		}

		const FString NameA = IsValid(A.ChallengeData) ? A.ChallengeData->DisplayName.ToString() : FString();
		const FString NameB = IsValid(B.ChallengeData) ? B.ChallengeData->DisplayName.ToString() : FString();
		return NameA < NameB;
	});
}

int32 UProtoChallengeComponent::FindChallengeIndex(const UProtoChallengeData* ChallengeData) const
{
	if (!IsValid(ChallengeData))
	{
		return INDEX_NONE;
	}

	return Challenges.IndexOfByPredicate([ChallengeData](const FProtoChallengeState& Challenge)
	{
		return Challenge.ChallengeData == ChallengeData;
	});
}

bool UProtoChallengeComponent::CanProgressChallenge(const FProtoChallengeState& ChallengeState) const
{
	if (!IsValid(ChallengeState.ChallengeData) || IsChallengeComplete(ChallengeState))
	{
		return false;
	}

	if (IsValid(ChallengeState.ChallengeData->Prerequisite.Get())
		&& GetCompletedRank(ChallengeState.ChallengeData->Prerequisite.Get()) <= 0)
	{
		return false;
	}

	return true;
}

bool UProtoChallengeComponent::IsChallengeComplete(const FProtoChallengeState& ChallengeState) const
{
	return IsValid(ChallengeState.ChallengeData)
		&& !ChallengeState.ChallengeData->bRecurring
		&& ChallengeState.CompletedRank >= FMath::Max(1, ChallengeState.ChallengeData->MaxRanks);
}

bool UProtoChallengeComponent::AddProgress(FProtoChallengeState& ChallengeState, int32 Amount)
{
	if (Amount <= 0 || !IsValid(ChallengeState.ChallengeData))
	{
		return false;
	}

	ChallengeState.CurrentAmount += Amount;
	const int32 TargetAmount = ChallengeState.ChallengeData->GetTargetAmount();

	while (ChallengeState.CurrentAmount >= TargetAmount && !IsChallengeComplete(ChallengeState))
	{
		ChallengeState.CurrentAmount -= TargetAmount;
		CompleteChallenge(ChallengeState);
	}

	if (IsChallengeComplete(ChallengeState))
	{
		ChallengeState.CurrentAmount = TargetAmount;
	}

	OnChallengesChanged.Broadcast();
	return true;
}

void UProtoChallengeComponent::CompleteChallenge(FProtoChallengeState& ChallengeState)
{
	if (!IsValid(ChallengeState.ChallengeData))
	{
		return;
	}

	++ChallengeState.CompletedRank;
	ApplyReward(ChallengeState.ChallengeData);
	OnChallengeCompleted.Broadcast(ChallengeState.ChallengeData);
	QueueGameplayPopupMessage(FText::Format(
		NSLOCTEXT("ProtoChallengeComponent", "ChallengeCompletedFormat", "Challenge completed: {0}"),
		ChallengeState.ChallengeData->DisplayName));
}

void UProtoChallengeComponent::ApplyReward(const UProtoChallengeData* ChallengeData)
{
	if (!IsValid(ChallengeData))
	{
		return;
	}

	if (ChallengeData->Reward.ExperienceGained > 0 && IsValid(ProgressionComponent))
	{
		const int32 PreviousPlayerLevel = ProgressionComponent->GetPlayerLevel();
		const int32 PreviousExperience = ProgressionComponent->GetCurrentExperience();
		const int32 PreviousExperienceRequiredForCurrentLevel = ProgressionComponent->GetExperienceRequiredForCurrentLevel();
		const int32 PreviousExperienceRequiredForNextLevel = ProgressionComponent->GetExperienceToNextLevel();
		const int32 ModifiedExperienceGained = ProgressionComponent->CalculateExperienceGain(ChallengeData->Reward.ExperienceGained);

		ProgressionComponent->AddExperience(ChallengeData->Reward.ExperienceGained);
		ShowExperiencePopup(
			ModifiedExperienceGained,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel);
	}

	if (IsValid(ChallengeData->Reward.PerkGiven.Get()) && IsValid(PerkComponent))
	{
		PerkComponent->GrantPerkRank(ChallengeData->Reward.PerkGiven.Get());
		QueueGameplayPopupMessage(FText::Format(
			NSLOCTEXT("ProtoChallengeComponent", "PerkGainedFormat", "Perk gained: {0}"),
			ChallengeData->Reward.PerkGiven.Get()->DisplayName));
	}
}

void UProtoChallengeComponent::QueueGameplayPopupMessage(const FText& Message) const
{
	if (Message.IsEmpty())
	{
		return;
	}

	const UWorld* World = GetWorld();
	AProtoPlayerController* PlayerController = IsValid(World)
		? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
		: nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->QueueGameplayPopupMessage(Message);
	}
}

void UProtoChallengeComponent::ShowExperiencePopup(int32 ExperienceGained, int32 PreviousPlayerLevel, int32 PreviousExperience, int32 PreviousExperienceRequiredForCurrentLevel, int32 PreviousExperienceRequiredForNextLevel) const
{
	if (!IsValid(ProgressionComponent))
	{
		return;
	}

	const UWorld* World = GetWorld();
	AProtoPlayerController* PlayerController = IsValid(World)
		? Cast<AProtoPlayerController>(World->GetFirstPlayerController())
		: nullptr;
	if (IsValid(PlayerController))
	{
		PlayerController->ShowExperiencePopup(
			ExperienceGained,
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
