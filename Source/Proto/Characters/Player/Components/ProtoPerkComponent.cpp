// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoPerkComponent.h"

#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Attributes/ProtoTalentData.h"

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
	SyncPerkModifiers();
	BroadcastPerkStateChanged();
	return true;
}

FProtoSavedPerkState UProtoPerkComponent::MakeSaveData() const
{
	FProtoSavedPerkState SaveData;
	SaveData.AvailablePerkPoints = AvailablePerkPoints;
	SaveData.LastRewardedEvenLevel = LastRewardedEvenLevel;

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

	if (PerkData->HumanRequirement.bRequiresHumanAttribute)
	{
		if (!IsValid(HumanComponent)
			|| HumanComponent->GetEffectiveValue(PerkData->HumanRequirement.HumanAttribute) < PerkData->HumanRequirement.RequiredValue)
		{
			return false;
		}
	}

	if (PerkData->TalentRequirement.RequiredValue > 0)
	{
		if (!IsValid(TalentComponent)
			|| !IsValid(PerkData->TalentRequirement.TalentData)
			|| TalentComponent->GetTalentValue(PerkData->TalentRequirement.TalentData) < PerkData->TalentRequirement.RequiredValue)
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
	}
}

void UProtoPerkComponent::BroadcastPerkStateChanged()
{
	OnPerksChanged.Broadcast();
	OnPerkPointsChanged.Broadcast(AvailablePerkPoints);
}
