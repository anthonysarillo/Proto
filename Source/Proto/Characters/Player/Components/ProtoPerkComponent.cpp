// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoPerkComponent.h"

#include "AbilitySystemComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoLocationComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoCollectibleData.h"
#include "Data/Items/ProtoItemData.h"
#include "Data/Locations/ProtoLocationData.h"
#include "Data/Items/ProtoProvisionData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "GameFramework/PlayerState.h"
#include "Modules/ModuleManager.h"

UProtoPerkComponent::UProtoPerkComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoPerkComponent::BeginPlay()
{
	Super::BeginPlay();
	SortPerks();
	BroadcastPerkStateChanged();
}

void UProtoPerkComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RemoveAllPerkGameplayEffects();
	InitializePerkDependencies(nullptr, nullptr, nullptr);
	Super::EndPlay(EndPlayReason);
}

void UProtoPerkComponent::InitializePerkDependencies(UProtoProgressionComponent* NewProgressionComponent,
	UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent)
{
	if (ProgressionComponent == NewProgressionComponent
		&& HumanComponent == NewHumanComponent
		&& TalentComponent == NewTalentComponent)
	{
		return;
	}

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.RemoveDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}

	ProgressionComponent = NewProgressionComponent;
	HumanComponent = NewHumanComponent;
	TalentComponent = NewTalentComponent;

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.AddUniqueDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}

	SyncPerkModifiers();
	SyncPerkGameplayEffects();
	BroadcastPerkStateChanged();
}

bool UProtoPerkComponent::IsPerkPurchased(const UProtoPerkData* PerkData) const
{
	const int32 PerkIndex = FindPerkIndex(PerkData);
	return Perks.IsValidIndex(PerkIndex) && Perks[PerkIndex].PurchasedRank > 0;
}

int32 UProtoPerkComponent::GetPerkRank(const UProtoPerkData* PerkData) const
{
	const int32 PerkIndex = FindPerkIndex(PerkData);
	return Perks.IsValidIndex(PerkIndex) ? Perks[PerkIndex].PurchasedRank : 0;
}

bool UProtoPerkComponent::IsPerkMaxRank(const UProtoPerkData* PerkData) const
{
	const int32 PerkIndex = FindPerkIndex(PerkData);
	if (!Perks.IsValidIndex(PerkIndex) || !IsValid(Perks[PerkIndex].PerkData))
	{
		return false;
	}

	return Perks[PerkIndex].PurchasedRank >= FMath::Max(1, Perks[PerkIndex].PerkData->MaxRanks);
}

bool UProtoPerkComponent::CanPurchasePerk(const UProtoPerkData* PerkData) const
{
	return AvailablePerkPoints > 0
		&& !IsPerkMaxRank(PerkData)
		&& MeetsRequirements(PerkData);
}

bool UProtoPerkComponent::PurchasePerk(UProtoPerkData* PerkData)
{
	if (!CanPurchasePerk(PerkData))
	{
		return false;
	}

	if (!GrantPerkRank(PerkData))
	{
		return false;
	}

	--AvailablePerkPoints;
	BroadcastPerkStateChanged();
	return true;
}

bool UProtoPerkComponent::GrantPerkRank(UProtoPerkData* PerkData)
{
	const int32 PerkIndex = FindPerkIndex(PerkData);
	if (!Perks.IsValidIndex(PerkIndex))
	{
		return false;
	}

	if (IsPerkMaxRank(PerkData))
	{
		return false;
	}

	const int32 MaxRanks = IsValid(Perks[PerkIndex].PerkData) ? FMath::Max(1, Perks[PerkIndex].PerkData->MaxRanks) : 1;
	Perks[PerkIndex].PurchasedRank = FMath::Clamp(Perks[PerkIndex].PurchasedRank + 1, 0, MaxRanks);
	AvailableHumanAttributePoints += FMath::Max(0, Perks[PerkIndex].PerkData->GameplayModifierPerRank.HumanAttributePointsGranted);
	GrantPerkPurchaseItems(Perks[PerkIndex].PerkData);
	if (Perks[PerkIndex].PerkData->GameplayModifierPerRank.bGrantAllSpecsOnPurchase)
	{
		GrantAllSpecItems();
	}
	if (Perks[PerkIndex].PerkData->GameplayModifierPerRank.bRevealAllLocationsOnPurchase)
	{
		RevealAllLocations();
	}
	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->GrantLevels(FMath::Max(0, Perks[PerkIndex].PerkData->GameplayModifierPerRank.InstantLevelsGrantedOnPurchase));
	}
	SyncPerkModifiers();
	BroadcastPerkStateChanged();
	return true;
}

bool UProtoPerkComponent::SpendHumanAttributePoint(EProtoHumanAttribute HumanAttribute)
{
	if (AvailableHumanAttributePoints <= 0 || !IsValid(HumanComponent))
	{
		return false;
	}

	const int32 CurrentBaseValue = HumanComponent->GetBaseValue(HumanAttribute);
	if (CurrentBaseValue >= 10)
	{
		return false;
	}

	HumanComponent->SetBaseValue(HumanAttribute, CurrentBaseValue + 1);
	--AvailableHumanAttributePoints;
	BroadcastPerkStateChanged();
	return true;
}

FProtoSavedPerkState UProtoPerkComponent::MakeSaveData() const
{
	FProtoSavedPerkState SaveData;
	SaveData.AvailablePerkPoints = AvailablePerkPoints;
	SaveData.LastRewardedEvenLevel = LastRewardedEvenLevel;
	SaveData.AvailableHumanAttributePoints = AvailableHumanAttributePoints;

	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData))
		{
			continue;
		}

		FProtoSavedPerkStateValue SavedPerk;
		SavedPerk.PerkData = Perk.PerkData;
		SavedPerk.PurchasedRank = Perk.PurchasedRank;
		SaveData.Perks.Add(SavedPerk);
	}

	return SaveData;
}

void UProtoPerkComponent::ApplySaveData(const FProtoSavedPerkState& SaveData)
{
	AvailablePerkPoints = FMath::Max(0, SaveData.AvailablePerkPoints);
	LastRewardedEvenLevel = FMath::Max(0, SaveData.LastRewardedEvenLevel);
	AvailableHumanAttributePoints = FMath::Max(0, SaveData.AvailableHumanAttributePoints);

	for (FProtoPerkState& Perk : Perks)
	{
		Perk.PurchasedRank = 0;
	}

	for (const FProtoSavedPerkStateValue& SavedPerk : SaveData.Perks)
	{
		UProtoPerkData* PerkData = SavedPerk.PerkData.LoadSynchronous();
		const int32 PerkIndex = FindPerkIndex(PerkData);
		if (Perks.IsValidIndex(PerkIndex))
		{
			const int32 MaxRanks = IsValid(Perks[PerkIndex].PerkData) ? FMath::Max(1, Perks[PerkIndex].PerkData->MaxRanks) : 1;
			Perks[PerkIndex].PurchasedRank = FMath::Clamp(SavedPerk.PurchasedRank, 0, MaxRanks);
		}
	}

	SortPerks();
	SyncPerkModifiers();
	SyncPerkGameplayEffects();
	BroadcastPerkStateChanged();
}

void UProtoPerkComponent::HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel)
{
	GrantPerkPointsForReachedEvenLevels(OldLevel, NewLevel);
}

void UProtoPerkComponent::GrantPerkPointsForReachedEvenLevels(int32 OldLevel, int32 NewLevel)
{
	const int32 StartLevel = FMath::Max(2, OldLevel + 1);
	bool bGrantedAnyPoints = false;

	for (int32 Level = StartLevel; Level <= NewLevel; ++Level)
	{
		if (Level % 2 != 0 || Level <= LastRewardedEvenLevel)
		{
			continue;
		}

		AvailablePerkPoints += PerkPointsPerEvenLevel;
		LastRewardedEvenLevel = Level;
		bGrantedAnyPoints = true;
	}

	if (bGrantedAnyPoints)
	{
		BroadcastPerkStateChanged();
	}
}

void UProtoPerkComponent::SortPerks()
{
	Perks.Sort([](const FProtoPerkState& A, const FProtoPerkState& B)
	{
		const int32 SortA = IsValid(A.PerkData) ? A.PerkData->SortOrder : MAX_int32;
		const int32 SortB = IsValid(B.PerkData) ? B.PerkData->SortOrder : MAX_int32;
		if (SortA != SortB)
		{
			return SortA < SortB;
		}

		const FString NameA = IsValid(A.PerkData) ? A.PerkData->DisplayName.ToString() : FString();
		const FString NameB = IsValid(B.PerkData) ? B.PerkData->DisplayName.ToString() : FString();
		return NameA < NameB;
	});
}

int32 UProtoPerkComponent::FindPerkIndex(const UProtoPerkData* PerkData) const
{
	if (!IsValid(PerkData))
	{
		return INDEX_NONE;
	}

	return Perks.IndexOfByPredicate([PerkData](const FProtoPerkState& Perk)
	{
		return Perk.PerkData == PerkData;
	});
}

bool UProtoPerkComponent::MeetsRequirements(const UProtoPerkData* PerkData) const
{
	if (!IsValid(PerkData) || !IsValid(ProgressionComponent))
	{
		return false;
	}

	if (ProgressionComponent->GetPlayerLevel() < PerkData->RequiredPlayerLevel)
	{
		return false;
	}

	for (const FProtoPerkHumanRequirement& HumanRequirement : PerkData->HumanRequirements)
	{
		if (!HumanRequirement.bRequiresHumanAttribute)
		{
			continue;
		}

		if (!IsValid(HumanComponent)
			|| HumanComponent->GetEffectiveValue(HumanRequirement.HumanAttribute) < HumanRequirement.RequiredValue)
		{
			return false;
		}
	}

	for (const FProtoPerkTalentRequirement& TalentRequirement : PerkData->TalentRequirements)
	{
		if (TalentRequirement.RequiredValue <= 0)
		{
			continue;
		}

		if (!IsValid(TalentComponent)
			|| !IsValid(TalentRequirement.TalentData)
			|| TalentComponent->GetTalentValue(TalentRequirement.TalentData) < TalentRequirement.RequiredValue)
		{
			return false;
		}
	}

	return true;
}

void UProtoPerkComponent::SyncPerkModifiers()
{
	if (!IsValid(HumanComponent) && !IsValid(TalentComponent))
	{
		return;
	}

	for (FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData))
		{
			continue;
		}

		const int32 PurchasedRank = FMath::Clamp(Perk.PurchasedRank, 0, FMath::Max(1, Perk.PerkData->MaxRanks));
		const int32 AppliedRank = AppliedModifierRanks.FindRef(Perk.PerkData);
		const int32 RankDelta = PurchasedRank - AppliedRank;
		if (RankDelta == 0)
		{
			continue;
		}

		ApplyPerkModifierDelta(Perk.PerkData, RankDelta);
		AppliedModifierRanks.FindOrAdd(Perk.PerkData) = PurchasedRank;
	}
}

void UProtoPerkComponent::ApplyPerkModifierDelta(UProtoPerkData* PerkData, int32 RankDelta)
{
	if (!IsValid(PerkData) || RankDelta == 0)
	{
		return;
	}

	if (IsValid(HumanComponent))
	{
		for (const FProtoHumanAttributeModifier& HumanModifier : PerkData->HumanModifiersPerRank)
		{
			HumanComponent->AddModifierDelta(HumanModifier.HumanAttribute, HumanModifier.ModifierDelta * RankDelta);
		}
	}

	if (IsValid(TalentComponent))
	{
		for (const FProtoTalentModifier& TalentModifier : PerkData->TalentModifiersPerRank)
		{
			TalentComponent->AddTalentModifierDelta(TalentModifier.TalentData, TalentModifier.ModifierDelta * RankDelta);
		}

		const int32 SpecializedTalentPicks = PerkData->GameplayModifierPerRank.SpecializedTalentPicksGranted * RankDelta;
		if (SpecializedTalentPicks != 0)
		{
			TalentComponent->AddSpecializedTalentPicks(SpecializedTalentPicks, PerkData->GameplayModifierPerRank.SpecializedTalentBonus);
		}
	}
}

float UProtoPerkComponent::GetExperienceGainedMultiplier() const
{
	float Multiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			Multiplier += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.ExperienceGainedMultiplierBonus) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0.f, Multiplier);
}

float UProtoPerkComponent::GetCriticalChanceGranted() const
{
	float CriticalChanceGranted = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			CriticalChanceGranted += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.CriticalChanceGranted) * Perk.PurchasedRank;
		}
	}
	return FMath::Clamp(CriticalChanceGranted, 0.f, 1.f);
}

float UProtoPerkComponent::GetReloadTimeMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::ReloadTimeMultiplier);
}

float UProtoPerkComponent::GetReadyHolsterMontagePlayRateMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::ReadyHolsterMontagePlayRateMultiplier);
}

float UProtoPerkComponent::GetAttackRateMultiplier(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return 1.f;
	}

	float Multiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.AttackRateModifierWeaponTypes.IsEmpty()
			&& !ModifierData.AttackRateModifierWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		const float PerRankMultiplier = FMath::Max(0.f, ModifierData.AttackRateMultiplier);
		Multiplier *= FMath::Pow(PerRankMultiplier, Perk.PurchasedRank);
	}

	return FMath::Max(0.01f, Multiplier);
}

int32 UProtoPerkComponent::GetBonusTalentPointsOnLevelUp() const
{
	int32 BonusTalentPoints = 0;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			BonusTalentPoints += FMath::Max(0, Perk.PerkData->GameplayModifierPerRank.BonusTalentPointsOnLevelUp) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0, BonusTalentPoints);
}

float UProtoPerkComponent::GetSpreadMultiplier(const UProtoWeaponData* WeaponData, bool bAiming, bool bMoving) const
{
	if (!IsValid(WeaponData) || (!bAiming && !bMoving))
	{
		return 1.f;
	}

	float SpreadMultiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.SpreadModifierWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		const float PerRankMultiplier = FMath::Max(0.f, ModifierData.SpreadMultiplierWhileAimingOrMoving);
		SpreadMultiplier *= FMath::Pow(PerRankMultiplier, Perk.PurchasedRank);
	}

	return FMath::Max(0.f, SpreadMultiplier);
}

float UProtoPerkComponent::GetLightArmorOrNoArmorMovementSpeedMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::LightArmorOrNoArmorMovementSpeedMultiplier);
}

float UProtoPerkComponent::GetBackpackMaxGranted() const
{
	float BackpackMaxGranted = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			BackpackMaxGranted += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.BackpackMaxGranted) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0.f, BackpackMaxGranted);
}

float UProtoPerkComponent::GetThrowableExplosiveVelocityMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::ThrowableExplosiveVelocityMultiplier);
}

float UProtoPerkComponent::GetThrowableExplosiveRangeMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::ThrowableExplosiveRangeMultiplier);
}

float UProtoPerkComponent::GetCriticalDamageAgainstCreaturesMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::CriticalDamageAgainstCreaturesMultiplier);
}

float UProtoPerkComponent::GetCriticalHitDamageMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::CriticalHitDamageMultiplier);
}

float UProtoPerkComponent::GetHealthMaxGranted() const
{
	float HealthMaxGranted = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			HealthMaxGranted += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.HealthMaxGranted) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0.f, HealthMaxGranted);
}

bool UProtoPerkComponent::CanFastTravelWhenOverBackpack() const
{
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData)
			&& Perk.PurchasedRank > 0
			&& Perk.PerkData->GameplayModifierPerRank.bCanFastTravelWhenOverBackpack)
		{
			return true;
		}
	}

	return false;
}

bool UProtoPerkComponent::CanMendItemsWithSimilarItems() const
{
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData)
			&& Perk.PurchasedRank > 0
			&& Perk.PerkData->GameplayModifierPerRank.bCanMendItemsWithSimilarItems)
		{
			return true;
		}
	}

	return false;
}

bool UProtoPerkComponent::DoesNotTriggerPlacedExplosives() const
{
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData)
			&& Perk.PurchasedRank > 0
			&& Perk.PerkData->GameplayModifierPerRank.bDoesNotTriggerPlacedExplosives)
		{
			return true;
		}
	}

	return false;
}

float UProtoPerkComponent::GetExplosiveAreaOfEffectMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::ExplosiveAreaOfEffectMultiplier);
}

float UProtoPerkComponent::GetFirstAidHealthRestoredMultiplier(const UProtoProvisionData* ProvisionData) const
{
	if (!IsValid(ProvisionData) || !ProvisionData->bIsFirstAidKit)
	{
		return 1.f;
	}

	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::FirstAidHealthRestoredMultiplier);
}

float UProtoPerkComponent::GetDrugActiveEffectDurationMultiplier(const UProtoProvisionData* ProvisionData) const
{
	if (!IsValid(ProvisionData) || ProvisionData->ProvisionItemType != EProtoProvisionItemType::Drug)
	{
		return 1.f;
	}

	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::DrugActiveEffectDurationMultiplier);
}

float UProtoPerkComponent::GetDrugDependencyChanceMultiplier(const UProtoProvisionData* ProvisionData) const
{
	if (!IsValid(ProvisionData) || ProvisionData->ProvisionItemType != EProtoProvisionItemType::Drug)
	{
		return 1.f;
	}

	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::DrugDependencyChanceMultiplier);
}

int32 UProtoPerkComponent::GetWeaponMuscleRequirementReduction() const
{
	int32 RequirementReduction = 0;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			RequirementReduction += FMath::Max(0, Perk.PerkData->GameplayModifierPerRank.WeaponMuscleRequirementReduction) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0, RequirementReduction);
}

int32 UProtoPerkComponent::GetLockpickAttemptBonus() const
{
	int32 AttemptBonus = 0;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			AttemptBonus += FMath::Max(0, Perk.PerkData->GameplayModifierPerRank.LockpickAttemptBonus) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0, AttemptBonus);
}

float UProtoPerkComponent::GetStopMovementOnHitSeconds(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return 0.f;
	}

	float StopSeconds = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.StopMovementOnHitWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		StopSeconds = FMath::Max(StopSeconds, ModifierData.StopMovementOnHitSeconds * Perk.PurchasedRank);
	}
	return FMath::Max(0.f, StopSeconds);
}

float UProtoPerkComponent::GetBlockedTargetDamageMultiplier(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return 1.f;
	}

	float Multiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.BlockedTargetDamageWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		const float PerRankMultiplier = FMath::Max(0.f, ModifierData.BlockedTargetDamageMultiplier);
		Multiplier *= FMath::Pow(PerRankMultiplier, Perk.PurchasedRank);
	}

	return FMath::Max(0.f, Multiplier);
}

float UProtoPerkComponent::GetSneakCriticalDamageMultiplier(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return 1.f;
	}

	float Multiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.SneakCriticalWeaponTypes.IsEmpty()
			&& !ModifierData.SneakCriticalWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		const float PerRankMultiplier = FMath::Max(0.f, ModifierData.SneakCriticalDamageMultiplier);
		Multiplier *= FMath::Pow(PerRankMultiplier, Perk.PurchasedRank);
	}

	return FMath::Max(0.f, Multiplier);
}

float UProtoPerkComponent::GetDamageThresholdGranted() const
{
	float DamageThreshold = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			DamageThreshold += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.DamageThresholdGranted) * Perk.PurchasedRank;
		}
	}
	return FMath::Max(0.f, DamageThreshold);
}

float UProtoPerkComponent::GetDamageResistanceGranted() const
{
	float DamageResistance = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData) && Perk.PurchasedRank > 0)
		{
			DamageResistance += FMath::Max(0.f, Perk.PerkData->GameplayModifierPerRank.DamageResistanceGranted) * Perk.PurchasedRank;
		}
	}
	return FMath::Clamp(DamageResistance, 0.f, 0.8f);
}

float UProtoPerkComponent::GetDamageThresholdBonusAgainstWeapon(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return 0.f;
	}

	float DamageThreshold = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (!ModifierData.DamageThresholdBonusWeaponTypes.Contains(WeaponData->WeaponItemType))
		{
			continue;
		}

		DamageThreshold += FMath::Max(0.f, ModifierData.DamageThresholdBonusAgainstWeaponTypes) * Perk.PurchasedRank;
	}

	return FMath::Max(0.f, DamageThreshold);
}

float UProtoPerkComponent::GetLowHealthDamageThresholdGranted(float HealthPercent) const
{
	float DamageThreshold = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (ModifierData.LowHealthThresholdPercent <= 0.f || HealthPercent > ModifierData.LowHealthThresholdPercent)
		{
			continue;
		}

		DamageThreshold += FMath::Max(0.f, ModifierData.LowHealthDamageThresholdGranted) * Perk.PurchasedRank;
	}
	return FMath::Max(0.f, DamageThreshold);
}

int32 UProtoPerkComponent::GetLowHealthMinimumHumanValue(EProtoHumanAttribute HumanAttribute, float HealthPercent) const
{
	int32 MinimumValue = 0;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (ModifierData.LowHealthThresholdPercent <= 0.f || HealthPercent > ModifierData.LowHealthThresholdPercent)
		{
			continue;
		}

		for (const FProtoPerkLowHealthHumanOverride& HumanOverride : ModifierData.LowHealthHumanOverrides)
		{
			if (HumanOverride.HumanAttribute == HumanAttribute)
			{
				MinimumValue = FMath::Max(MinimumValue, HumanOverride.MinimumEffectiveValue);
			}
		}
	}
	return FMath::Clamp(MinimumValue, 0, 10);
}

FText UProtoPerkComponent::GetLowHealthGameplayPopupMessage(float HealthPercent) const
{
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		if (ModifierData.LowHealthThresholdPercent > 0.f
			&& HealthPercent <= ModifierData.LowHealthThresholdPercent
			&& !ModifierData.LowHealthGameplayPopupMessage.IsEmpty())
		{
			return ModifierData.LowHealthGameplayPopupMessage;
		}
	}

	return FText::GetEmpty();
}

float UProtoPerkComponent::GetCurrencyLootMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::CurrencyLootMultiplier);
}

float UProtoPerkComponent::GetCurrencyLootChanceMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::CurrencyLootChanceMultiplier);
}

float UProtoPerkComponent::GetAmmoLootQuantityMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::AmmoLootQuantityMultiplier);
}

float UProtoPerkComponent::GetAmmoLootChanceMultiplier() const
{
	return GetStackedGameplayMultiplier(&FProtoPerkGameplayModifierData::AmmoLootChanceMultiplier);
}

bool UProtoPerkComponent::CanUseConversationIntimidation() const
{
	for (const FProtoPerkState& Perk : Perks)
	{
		if (IsValid(Perk.PerkData)
			&& Perk.PurchasedRank > 0
			&& Perk.PerkData->GameplayModifierPerRank.bEnablesConversationIntimidation)
		{
			return true;
		}
	}

	return false;
}

float UProtoPerkComponent::GetConversationIntimidationFleeSeconds() const
{
	float FleeSeconds = 0.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData)
			|| Perk.PurchasedRank <= 0
			|| !Perk.PerkData->GameplayModifierPerRank.bEnablesConversationIntimidation)
		{
			continue;
		}

		FleeSeconds = FMath::Max(FleeSeconds, Perk.PerkData->GameplayModifierPerRank.ConversationIntimidationFleeSeconds);
	}

	return FMath::Max(0.f, FleeSeconds);
}

float UProtoPerkComponent::GetStackedGameplayMultiplier(float FProtoPerkGameplayModifierData::* MultiplierMember) const
{
	float Multiplier = 1.f;
	for (const FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData) || Perk.PurchasedRank <= 0)
		{
			continue;
		}

		const FProtoPerkGameplayModifierData& ModifierData = Perk.PerkData->GameplayModifierPerRank;
		const float PerRankMultiplier = FMath::Max(0.f, ModifierData.*MultiplierMember);
		Multiplier *= FMath::Pow(PerRankMultiplier, Perk.PurchasedRank);
	}

	return FMath::Max(0.f, Multiplier);
}

void UProtoPerkComponent::GrantPerkPurchaseItems(const UProtoPerkData* PerkData) const
{
	if (!IsValid(PerkData) || PerkData->GameplayModifierPerRank.ItemsGrantedOnPurchase.IsEmpty())
	{
		return;
	}

	UProtoInventoryComponent* InventoryComponent = GetOwnerInventoryComponent();
	if (!IsValid(InventoryComponent))
	{
		return;
	}

	for (const TObjectPtr<UProtoItemData>& ItemData : PerkData->GameplayModifierPerRank.ItemsGrantedOnPurchase)
	{
		if (IsValid(ItemData.Get()))
		{
			InventoryComponent->AddItem(ItemData.Get(), 1);
		}
	}
}

void UProtoPerkComponent::GrantAllSpecItems() const
{
	UProtoInventoryComponent* InventoryComponent = GetOwnerInventoryComponent();
	if (!IsValid(InventoryComponent))
	{
		return;
	}

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	TArray<FAssetData> AssetDataList;
	AssetRegistryModule.Get().GetAssetsByClass(UProtoCollectibleData::StaticClass()->GetClassPathName(), AssetDataList, true);

	for (const FAssetData& AssetData : AssetDataList)
	{
		UProtoCollectibleData* CollectibleData = Cast<UProtoCollectibleData>(AssetData.GetAsset());
		if (IsValid(CollectibleData) && CollectibleData->CollectibleItemType == EProtoCollectibleItemType::Spec)
		{
			InventoryComponent->AddItem(CollectibleData, 1);
		}
	}
}

void UProtoPerkComponent::RevealAllLocations() const
{
	UProtoLocationComponent* LocationComponent = GetOwnerLocationComponent();
	if (!IsValid(LocationComponent))
	{
		return;
	}

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	TArray<FAssetData> AssetDataList;
	AssetRegistryModule.Get().GetAssetsByClass(UProtoLocationData::StaticClass()->GetClassPathName(), AssetDataList, true);

	for (const FAssetData& AssetData : AssetDataList)
	{
		UProtoLocationData* LocationData = Cast<UProtoLocationData>(AssetData.GetAsset());
		if (IsValid(LocationData))
		{
			LocationComponent->MarkLocationDiscovered(LocationData, false);
		}
	}
}

UProtoInventoryComponent* UProtoPerkComponent::GetOwnerInventoryComponent() const
{
	const APlayerState* OwnerPlayerState = Cast<APlayerState>(GetOwner());
	APawn* OwnerPawn = IsValid(OwnerPlayerState) ? OwnerPlayerState->GetPawn() : nullptr;
	AProtoCharacter* OwnerCharacter = Cast<AProtoCharacter>(OwnerPawn);
	return IsValid(OwnerCharacter) ? OwnerCharacter->GetInventoryComponent() : nullptr;
}

UProtoLocationComponent* UProtoPerkComponent::GetOwnerLocationComponent() const
{
	const APlayerState* OwnerPlayerState = Cast<APlayerState>(GetOwner());
	AProtoPlayer* OwnerPlayer = IsValid(OwnerPlayerState) ? Cast<AProtoPlayer>(OwnerPlayerState->GetPawn()) : nullptr;
	return IsValid(OwnerPlayer) ? OwnerPlayer->GetLocationComponent() : nullptr;
}

UAbilitySystemComponent* UProtoPerkComponent::GetOwnerAbilitySystemComponent() const
{
	const APlayerState* OwnerPlayerState = Cast<APlayerState>(GetOwner());
	const APawn* OwnerPawn = IsValid(OwnerPlayerState) ? OwnerPlayerState->GetPawn() : nullptr;
	const AProtoCharacter* OwnerCharacter = Cast<AProtoCharacter>(OwnerPawn);
	return IsValid(OwnerCharacter) ? OwnerCharacter->GetAbilitySystemComponent() : nullptr;
}

void UProtoPerkComponent::SyncPerkGameplayEffects()
{
	UAbilitySystemComponent* AbilitySystemComponent = GetOwnerAbilitySystemComponent();
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	for (FProtoPerkState& Perk : Perks)
	{
		if (!IsValid(Perk.PerkData))
		{
			continue;
		}

		const int32 PurchasedRank = FMath::Clamp(Perk.PurchasedRank, 0, FMath::Max(1, Perk.PerkData->MaxRanks));
		const int32 ActiveRank = AppliedGameplayEffectRanks.FindRef(Perk.PerkData);
		if (ActiveRank == PurchasedRank)
		{
			continue;
		}

		RemovePerkGameplayEffects(Perk.PerkData);
		for (int32 RankIndex = 0; RankIndex < PurchasedRank; ++RankIndex)
		{
			ApplyPerkGameplayEffectRank(Perk.PerkData);
		}
		AppliedGameplayEffectRanks.FindOrAdd(Perk.PerkData) = PurchasedRank;
	}
}

void UProtoPerkComponent::ApplyPerkGameplayEffectRank(UProtoPerkData* PerkData)
{
	if (!IsValid(PerkData) || PerkData->GameplayEffectsPerRank.IsEmpty())
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = GetOwnerAbilitySystemComponent();
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}

	FProtoActivePerkGameplayEffects& ActiveEffects = ActivePerkGameplayEffectHandles.FindOrAdd(PerkData);
	for (TSubclassOf<UGameplayEffect> GameplayEffectClass : PerkData->GameplayEffectsPerRank)
	{
		if (!GameplayEffectClass)
		{
			continue;
		}

		const FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		const FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec(GameplayEffectClass, 1.f, EffectContext);
		if (EffectSpec.IsValid())
		{
			const FActiveGameplayEffectHandle ActiveHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpec.Data.Get());
			if (ActiveHandle.IsValid())
			{
				ActiveEffects.Handles.Add(ActiveHandle);
			}
		}
	}
}

void UProtoPerkComponent::RemovePerkGameplayEffects(UProtoPerkData* PerkData)
{
	FProtoActivePerkGameplayEffects* ActiveEffects = ActivePerkGameplayEffectHandles.Find(PerkData);
	if (!ActiveEffects)
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = GetOwnerAbilitySystemComponent();
	if (IsValid(AbilitySystemComponent))
	{
		for (const FActiveGameplayEffectHandle& ActiveHandle : ActiveEffects->Handles)
		{
			if (ActiveHandle.IsValid())
			{
				AbilitySystemComponent->RemoveActiveGameplayEffect(ActiveHandle);
			}
		}
	}

	ActivePerkGameplayEffectHandles.Remove(PerkData);
	AppliedGameplayEffectRanks.Remove(PerkData);
}

void UProtoPerkComponent::RemoveAllPerkGameplayEffects()
{
	TArray<TObjectPtr<UProtoPerkData>> PerkDatas;
	ActivePerkGameplayEffectHandles.GetKeys(PerkDatas);
	for (TObjectPtr<UProtoPerkData> PerkData : PerkDatas)
	{
		RemovePerkGameplayEffects(PerkData.Get());
	}
	ActivePerkGameplayEffectHandles.Reset();
	AppliedGameplayEffectRanks.Reset();
}

void UProtoPerkComponent::BroadcastPerkStateChanged()
{
	OnPerksChanged.Broadcast();
	OnPerkPointsChanged.Broadcast(AvailablePerkPoints);
	OnHumanAttributePointsChanged.Broadcast(AvailableHumanAttributePoints);
}
