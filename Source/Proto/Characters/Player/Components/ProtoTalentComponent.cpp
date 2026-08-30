// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoTalentComponent.h"

#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Data/Attributes/ProtoTalentData.h"

namespace
{
	const FName Talent_Bomber(TEXT("Bomber"));
	const FName Talent_CloseQuarters(TEXT("CloseQuarters"));
	const FName Talent_Firearms(TEXT("Firearms"));
	const FName Talent_Fisticuffs(TEXT("Fisticuffs"));
	const FName Talent_Grit(TEXT("Grit"));
	const FName Talent_Healing(TEXT("Healing"));
	const FName Talent_Locksmith(TEXT("Locksmith"));
	const FName Talent_Mend(TEXT("Mend"));
	const FName Talent_Stealth(TEXT("Stealth"));
	const FName Talent_Talk(TEXT("Talk"));
	const FName Talent_Trade(TEXT("Trade"));

	constexpr int32 HumanTalentModifierPerPoint = 2;
}

UProtoTalentComponent::UProtoTalentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoTalentComponent::BeginPlay()
{
	Super::BeginPlay();
	EnsureConfiguredTalents();
	BroadcastTalentStateChanged();
}

void UProtoTalentComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	InitializeTalentDependencies(nullptr, nullptr);
	Super::EndPlay(EndPlayReason);
}

void UProtoTalentComponent::InitializeTalentDependencies(UProtoProgressionComponent* NewProgressionComponent, UProtoHumanComponent* NewHumanComponent)
{
	if (ProgressionComponent == NewProgressionComponent && HumanComponent == NewHumanComponent)
	{
		return;
	}

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.RemoveDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}

	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.RemoveDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}

	ProgressionComponent = NewProgressionComponent;
	HumanComponent = NewHumanComponent;

	if (IsValid(ProgressionComponent))
	{
		ProgressionComponent->OnPlayerLevelChanged.AddUniqueDynamic(this, &ThisClass::HandlePlayerLevelChanged);
	}

	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}
}

int32 UProtoTalentComponent::GetTalentValue(const UProtoTalentData* TalentData) const
{
	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || !IsValid(Talents[TalentIndex].TalentData))
	{
		return 0;
	}

	return FMath::Clamp(
		Talents[TalentIndex].Value + Talents[TalentIndex].Modifier + CalculateHumanTalentModifier(Talents[TalentIndex].TalentData->TalentId),
		GetMinimumTalentValue(),
		100);
}

int32 UProtoTalentComponent::GetTalentModifier(const UProtoTalentData* TalentData) const
{
	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || !IsValid(Talents[TalentIndex].TalentData))
	{
		return 0;
	}

	return Talents[TalentIndex].Modifier + CalculateHumanTalentModifier(Talents[TalentIndex].TalentData->TalentId);
}

int32 UProtoTalentComponent::GetTalentValueById(FName TalentId) const
{
	if (TalentId.IsNone())
	{
		return 0;
	}

	for (const FProtoTalentValue& Talent : Talents)
	{
		if (IsValid(Talent.TalentData) && Talent.TalentData->TalentId == TalentId)
		{
			return FMath::Clamp(Talent.Value + Talent.Modifier + CalculateHumanTalentModifier(TalentId), GetMinimumTalentValue(), 100);
		}
	}

	return 0;
}

bool UProtoTalentComponent::SpendTalentPoint(UProtoTalentData* TalentData)
{
	if (!IsValid(TalentData) || AvailableTalentPoints <= 0)
	{
		return false;
	}

	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || Talents[TalentIndex].Value >= 100)
	{
		return false;
	}

	++Talents[TalentIndex].Value;
	--AvailableTalentPoints;
	BroadcastTalentStateChanged();
	return true;
}

bool UProtoTalentComponent::AddTalentModifierDelta(UProtoTalentData* TalentData, int32 ModifierDelta)
{
	if (!IsValid(TalentData) || ModifierDelta == 0)
	{
		return false;
	}

	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex))
	{
		return false;
	}

	const int32 OldModifier = Talents[TalentIndex].Modifier;
	Talents[TalentIndex].Modifier = FMath::Clamp(
		OldModifier + ModifierDelta,
		GetMinimumTalentValue() - Talents[TalentIndex].Value,
		100 - Talents[TalentIndex].Value);
	if (Talents[TalentIndex].Modifier == OldModifier)
	{
		return false;
	}

	BroadcastTalentStateChanged();
	return true;
}

bool UProtoTalentComponent::RefundTalentPoint(UProtoTalentData* TalentData)
{
	if (!IsValid(TalentData))
	{
		return false;
	}

	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || Talents[TalentIndex].Value <= GetMinimumTalentValue())
	{
		return false;
	}

	--Talents[TalentIndex].Value;
	++AvailableTalentPoints;
	BroadcastTalentStateChanged();
	return true;
}

bool UProtoTalentComponent::AddTalentValue(UProtoTalentData* TalentData, int32 Delta)
{
	if (!IsValid(TalentData) || Delta == 0)
	{
		return false;
	}

	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex))
	{
		return false;
	}

	const int32 OldValue = Talents[TalentIndex].Value;
	Talents[TalentIndex].Value = FMath::Clamp(OldValue + Delta, GetMinimumTalentValue(), 100);
	if (Talents[TalentIndex].Value == OldValue)
	{
		return false;
	}

	BroadcastTalentStateChanged();
	return true;
}

void UProtoTalentComponent::ApplyCharacterCreationTagTalents(const TArray<UProtoTalentData*>& TagTalents)
{
	int32 AppliedCount = 0;
	for (UProtoTalentData* TalentData : TagTalents)
	{
		if (!IsValid(TalentData) || AppliedCount >= MaxTaggedTalents)
		{
			continue;
		}

		const int32 TalentIndex = FindTalentIndex(TalentData);
		if (!Talents.IsValidIndex(TalentIndex))
		{
			continue;
		}

		Talents[TalentIndex].Value = FMath::Clamp(Talents[TalentIndex].Value + TaggedTalentBonusValue, GetMinimumTalentValue(), 100);
		++AppliedCount;
	}

	BroadcastTalentStateChanged();
}

FProtoSavedTalentState UProtoTalentComponent::MakeSaveData() const
{
	FProtoSavedTalentState SaveData;
	SaveData.AvailableTalentPoints = AvailableTalentPoints;
	SaveData.LastRewardedEvenLevel = LastRewardedEvenLevel;

	for (const FProtoTalentValue& Talent : Talents)
	{
		if (!IsValid(Talent.TalentData))
		{
			continue;
		}

		FProtoSavedTalentValue SavedTalent;
		SavedTalent.TalentData = Talent.TalentData;
		SavedTalent.Value = Talent.Value;
		SaveData.Talents.Add(SavedTalent);
	}

	return SaveData;
}

void UProtoTalentComponent::ApplySaveData(const FProtoSavedTalentState& SaveData)
{
	EnsureConfiguredTalents();
	AvailableTalentPoints = FMath::Max(0, SaveData.AvailableTalentPoints);
	LastRewardedEvenLevel = FMath::Max(0, SaveData.LastRewardedEvenLevel);

	for (const FProtoSavedTalentValue& SavedTalent : SaveData.Talents)
	{
		UProtoTalentData* TalentData = SavedTalent.TalentData.LoadSynchronous();
		const int32 TalentIndex = FindTalentIndex(TalentData);
		if (Talents.IsValidIndex(TalentIndex))
		{
			Talents[TalentIndex].Value = FMath::Clamp(SavedTalent.Value, GetMinimumTalentValue(), 100);
			Talents[TalentIndex].Modifier = 0;
		}
	}

	SortTalents();
	BroadcastTalentStateChanged();
}

void UProtoTalentComponent::HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel)
{
	GrantTalentPointsForReachedEvenLevels(OldLevel, NewLevel);
}

void UProtoTalentComponent::HandleHumanAttributesChanged()
{
	BroadcastTalentStateChanged();
}

void UProtoTalentComponent::GrantTalentPointsForReachedEvenLevels(int32 OldLevel, int32 NewLevel)
{
	const int32 StartLevel = FMath::Max(2, OldLevel + 1);
	for (int32 Level = StartLevel; Level <= NewLevel; ++Level)
	{
		if (Level % 2 != 0 || Level <= LastRewardedEvenLevel)
		{
			continue;
		}

		AvailableTalentPoints += CalculateTalentPointsForLevel(Level);
		LastRewardedEvenLevel = Level;
	}

	if (NewLevel >= StartLevel)
	{
		BroadcastTalentStateChanged();
	}
}

int32 UProtoTalentComponent::CalculateTalentPointsForLevel(int32 Level) const
{
	const int32 AcumenValue = IsValid(HumanComponent)
		? HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Acumen)
		: 5;
	return FMath::Max(0, BaseTalentPointsPerEvenLevel + (AcumenValue * TalentPointsPerAcumen));
}

void UProtoTalentComponent::SortTalents()
{
	Talents.Sort([](const FProtoTalentValue& A, const FProtoTalentValue& B)
	{
		const int32 SortA = IsValid(A.TalentData) ? A.TalentData->SortOrder : MAX_int32;
		const int32 SortB = IsValid(B.TalentData) ? B.TalentData->SortOrder : MAX_int32;
		if (SortA != SortB)
		{
			return SortA < SortB;
		}

		const FString NameA = IsValid(A.TalentData) ? A.TalentData->DisplayName.ToString() : FString();
		const FString NameB = IsValid(B.TalentData) ? B.TalentData->DisplayName.ToString() : FString();
		return NameA < NameB;
	});
}

int32 UProtoTalentComponent::FindTalentIndex(const UProtoTalentData* TalentData) const
{
	if (!IsValid(TalentData))
	{
		return INDEX_NONE;
	}

	return Talents.IndexOfByPredicate([TalentData](const FProtoTalentValue& Talent)
	{
		return Talent.TalentData == TalentData;
	});
}

int32 UProtoTalentComponent::GetMinimumTalentValue() const
{
	return 2;
}

int32 UProtoTalentComponent::CalculateHumanTalentModifier(FName TalentId) const
{
	if (!IsValid(HumanComponent) || TalentId.IsNone())
	{
		return 0;
	}

	int32 Modifier = HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Nerve) * HumanTalentModifierPerPoint;

	if (TalentId == Talent_Grit
		|| TalentId == Talent_Firearms
		|| TalentId == Talent_Fisticuffs)
	{
		Modifier += HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Heart) * HumanTalentModifierPerPoint;
	}
	else if (TalentId == Talent_Bomber
		|| TalentId == Talent_Locksmith
		|| TalentId == Talent_Mend)
	{
		Modifier += HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Utility) * HumanTalentModifierPerPoint;
	}
	else if (TalentId == Talent_CloseQuarters
		|| TalentId == Talent_Stealth)
	{
		Modifier += HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Muscle) * HumanTalentModifierPerPoint;
	}
	else if (TalentId == Talent_Healing
		|| TalentId == Talent_Talk
		|| TalentId == Talent_Trade)
	{
		Modifier += HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Acumen) * HumanTalentModifierPerPoint;
	}

	return Modifier;
}

void UProtoTalentComponent::EnsureConfiguredTalents()
{
	for (FProtoTalentValue& Talent : Talents)
	{
		if (!IsValid(Talent.TalentData))
		{
			continue;
		}

		if (Talent.Value < GetMinimumTalentValue())
		{
			Talent.Value = Talent.TalentData->StartingValue;
		}

		Talent.Value = FMath::Clamp(Talent.Value, GetMinimumTalentValue(), 100);
		Talent.Modifier = FMath::Clamp(Talent.Modifier, GetMinimumTalentValue() - Talent.Value, 100 - Talent.Value);
	}

	SortTalents();
}

void UProtoTalentComponent::BroadcastTalentStateChanged()
{
	OnTalentsChanged.Broadcast();
	OnTalentPointsChanged.Broadcast(AvailableTalentPoints);
}
