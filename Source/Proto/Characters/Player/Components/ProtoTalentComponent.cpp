// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoTalentComponent.h"

#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Attributes/ProtoTalentData.h"

namespace
{
	constexpr int32 HumanTalentModifierPerPoint = 2;
	constexpr int32 CharacterCreationTaggedTalentBonusValue = 5;

	FString MakeTalentLookupKey(FName TalentId)
	{
		if (TalentId.IsNone())
		{
			return FString();
		}

		FString LookupKey = TalentId.ToString();
		LookupKey.ReplaceInline(TEXT("."), TEXT(""));
		LookupKey.ReplaceInline(TEXT("_"), TEXT(""));
		LookupKey.ReplaceInline(TEXT(" "), TEXT(""));
		return LookupKey.ToLower();
	}

	FString MakeTalentLookupKey(const UProtoTalentData* TalentData)
	{
		if (!IsValid(TalentData))
		{
			return FString();
		}

		FString LookupKey = TalentData->TalentId.IsNone()
			? FString()
			: TalentData->TalentId.ToString();
		LookupKey += TEXT(" ");
		LookupKey += TalentData->DisplayName.ToString();
		LookupKey.ReplaceInline(TEXT("."), TEXT(""));
		LookupKey.ReplaceInline(TEXT("_"), TEXT(""));
		LookupKey.ReplaceInline(TEXT(" "), TEXT(""));
		return LookupKey.ToLower();
	}

	bool IsTalentKey(const FString& LookupKey, const TCHAR* ExpectedName)
	{
		return LookupKey == ExpectedName || LookupKey.EndsWith(ExpectedName);
	}

	bool DoTalentKeysMatch(const FString& A, const FString& B)
	{
		return !A.IsEmpty()
			&& !B.IsEmpty()
			&& (A == B || A.EndsWith(B) || B.EndsWith(A) || A.Contains(B) || B.Contains(A));
	}

	bool DoTalentDataAssetsMatch(const UProtoTalentData* A, const UProtoTalentData* B)
	{
		if (!IsValid(A) || !IsValid(B))
		{
			return false;
		}

		return A == B
			|| (!A->TalentId.IsNone() && A->TalentId == B->TalentId)
			|| DoTalentKeysMatch(MakeTalentLookupKey(A->TalentId), MakeTalentLookupKey(B->TalentId))
			|| DoTalentKeysMatch(MakeTalentLookupKey(A), MakeTalentLookupKey(B));
	}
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
		Talents[TalentIndex].Value
			+ Talents[TalentIndex].Modifier
			+ CalculateHumanTalentModifier(Talents[TalentIndex].TalentData, true),
		0,
		100);
}

int32 UProtoTalentComponent::GetTalentModifier(const UProtoTalentData* TalentData) const
{
	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || !IsValid(Talents[TalentIndex].TalentData))
	{
		return 0;
	}

	const int32 RawModifier = Talents[TalentIndex].Modifier + CalculateHumanTalentModifier(Talents[TalentIndex].TalentData, true);
	return FMath::Clamp(Talents[TalentIndex].Value + RawModifier, 0, 100) - Talents[TalentIndex].Value;
}

int32 UProtoTalentComponent::GetTalentValueById(FName TalentId) const
{
	if (TalentId.IsNone())
	{
		return 0;
	}

	for (const FProtoTalentValue& Talent : Talents)
	{
		if (IsValid(Talent.TalentData) && DoTalentKeysMatch(MakeTalentLookupKey(Talent.TalentData), MakeTalentLookupKey(TalentId)))
		{
			return FMath::Clamp(
				Talent.Value + Talent.Modifier + CalculateHumanTalentModifier(Talent.TalentData, true),
				0,
				100);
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
		-Talents[TalentIndex].Value,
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
	if (!Talents.IsValidIndex(TalentIndex) || Talents[TalentIndex].Value <= 0)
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
	Talents[TalentIndex].Value = FMath::Clamp(OldValue + Delta, 0, 100);
	if (Talents[TalentIndex].Value == OldValue)
	{
		return false;
	}

	BroadcastTalentStateChanged();
	return true;
}

bool UProtoTalentComponent::SpecializeTalent(UProtoTalentData* TalentData)
{
	if (!IsValid(TalentData) || AvailableSpecializedTalentPicks <= 0 || SpecializedTalentBonus <= 0)
	{
		return false;
	}

	const int32 TalentIndex = FindTalentIndex(TalentData);
	if (!Talents.IsValidIndex(TalentIndex) || Talents[TalentIndex].Value >= 100)
	{
		return false;
	}

	const int32 OldValue = Talents[TalentIndex].Value;
	Talents[TalentIndex].Value = FMath::Clamp(OldValue + SpecializedTalentBonus, 0, 100);
	if (Talents[TalentIndex].Value == OldValue)
	{
		return false;
	}

	--AvailableSpecializedTalentPicks;
	UE_LOG(LogTemp, Log, TEXT("Specialized talent applied: %s Bonus=%d FinalValue=%d."),
		*GetNameSafe(TalentData),
		SpecializedTalentBonus,
		GetTalentValue(Talents[TalentIndex].TalentData));
	BroadcastTalentStateChanged();
	return true;
}

void UProtoTalentComponent::AddSpecializedTalentPicks(int32 PickDelta, int32 NewSpecializedTalentBonus)
{
	if (PickDelta == 0)
	{
		return;
	}

	AvailableSpecializedTalentPicks = FMath::Max(0, AvailableSpecializedTalentPicks + PickDelta);
	if (NewSpecializedTalentBonus > 0)
	{
		SpecializedTalentBonus = NewSpecializedTalentBonus;
	}
	BroadcastTalentStateChanged();
}

void UProtoTalentComponent::ApplyCharacterCreationTagTalents(const TArray<UProtoTalentData*>& TagTalents)
{
	bHasAppliedRuntimeTalentState = true;

	for (FProtoTalentValue& Talent : Talents)
	{
		Talent.Value = FMath::Clamp(CalculateHumanTalentModifier(Talent.TalentData, false), 0, 100);
		Talent.Modifier = 0;
	}

	AvailableTalentPoints = 0;
	AvailableSpecializedTalentPicks = 0;
	LastRewardedEvenLevel = 0;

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
			UE_LOG(LogTemp, Warning, TEXT("Character creation tagged talent skipped: %s was not found in TalentComponent Talents array."), *GetNameSafe(TalentData));
			continue;
		}

		Talents[TalentIndex].Value = FMath::Clamp(Talents[TalentIndex].Value + CharacterCreationTaggedTalentBonusValue, 0, 100);
		UE_LOG(LogTemp, Log, TEXT("Character creation tagged talent applied: %s StoredValue=%d Bonus=%d FinalValue=%d."),
			*GetNameSafe(TalentData),
			Talents[TalentIndex].Value,
			CharacterCreationTaggedTalentBonusValue,
			GetTalentValue(Talents[TalentIndex].TalentData));
		++AppliedCount;
	}

	if (IsValid(HumanComponent))
	{
		UE_LOG(LogTemp, Log, TEXT("Character creation talent human values: Heart=%d Utility=%d Muscle=%d Acumen=%d Nerve=%d."),
			HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Heart),
			HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Utility),
			HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Muscle),
			HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Acumen),
			HumanComponent->GetEffectiveValue(EProtoHumanAttribute::Nerve));
	}

	BroadcastTalentStateChanged();
}

FProtoSavedTalentState UProtoTalentComponent::MakeSaveData() const
{
	FProtoSavedTalentState SaveData;
	SaveData.AvailableTalentPoints = AvailableTalentPoints;
	SaveData.AvailableSpecializedTalentPicks = AvailableSpecializedTalentPicks;
	SaveData.SpecializedTalentBonus = SpecializedTalentBonus;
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
	bHasAppliedRuntimeTalentState = true;
	AvailableTalentPoints = FMath::Max(0, SaveData.AvailableTalentPoints);
	AvailableSpecializedTalentPicks = FMath::Max(0, SaveData.AvailableSpecializedTalentPicks);
	SpecializedTalentBonus = SaveData.SpecializedTalentBonus > 0 ? SaveData.SpecializedTalentBonus : 15;
	LastRewardedEvenLevel = FMath::Max(0, SaveData.LastRewardedEvenLevel);

	for (const FProtoSavedTalentValue& SavedTalent : SaveData.Talents)
	{
		UProtoTalentData* TalentData = SavedTalent.TalentData.LoadSynchronous();
		const int32 TalentIndex = FindTalentIndex(TalentData);
		if (Talents.IsValidIndex(TalentIndex))
		{
			Talents[TalentIndex].Value = FMath::Clamp(SavedTalent.Value, 0, 100);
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

	const AProtoPlayerState* ProtoPlayerState = Cast<AProtoPlayerState>(GetOwner());
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	const int32 PerkTalentPoints = IsValid(PerkComponent) ? PerkComponent->GetBonusTalentPointsOnLevelUp() : 0;
	return FMath::Max(0, BaseTalentPointsPerEvenLevel + (AcumenValue * TalentPointsPerAcumen) + PerkTalentPoints);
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
		return DoTalentDataAssetsMatch(Talent.TalentData, TalentData);
	});
}

int32 UProtoTalentComponent::CalculateHumanTalentModifier(const UProtoTalentData* TalentData, bool bUseRuntimeModifiersOnly) const
{
	if (!IsValid(HumanComponent) || !IsValid(TalentData))
	{
		return 0;
	}

	const FString TalentKey = MakeTalentLookupKey(TalentData);
	auto GetHumanSourceValue = [this, bUseRuntimeModifiersOnly](EProtoHumanAttribute HumanAttribute)
	{
		return bUseRuntimeModifiersOnly
			? HumanComponent->GetModifier(HumanAttribute)
			: HumanComponent->GetBaseValue(HumanAttribute);
	};

	int32 Modifier = GetHumanSourceValue(EProtoHumanAttribute::Nerve) * HumanTalentModifierPerPoint;

	auto GetMatchingHumanModifier = [&GetHumanSourceValue](EProtoHumanAttribute HumanAttribute)
	{
		return GetHumanSourceValue(HumanAttribute) * HumanTalentModifierPerPoint;
	};

	if (IsTalentKey(TalentKey, TEXT("grit"))
		|| IsTalentKey(TalentKey, TEXT("firearms"))
		|| IsTalentKey(TalentKey, TEXT("fisticuffs")))
	{
		Modifier += GetMatchingHumanModifier(EProtoHumanAttribute::Heart);
	}
	else if (IsTalentKey(TalentKey, TEXT("bomber"))
		|| IsTalentKey(TalentKey, TEXT("locksmith"))
		|| IsTalentKey(TalentKey, TEXT("mend")))
	{
		Modifier += GetMatchingHumanModifier(EProtoHumanAttribute::Utility);
	}
	else if (IsTalentKey(TalentKey, TEXT("closequarters"))
		|| IsTalentKey(TalentKey, TEXT("stealth")))
	{
		Modifier += GetMatchingHumanModifier(EProtoHumanAttribute::Muscle);
	}
	else if (IsTalentKey(TalentKey, TEXT("healing"))
		|| IsTalentKey(TalentKey, TEXT("talk"))
		|| IsTalentKey(TalentKey, TEXT("trade")))
	{
		Modifier += GetMatchingHumanModifier(EProtoHumanAttribute::Acumen);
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

		if (!bHasAppliedRuntimeTalentState)
		{
			Talent.Value = 0;
		}
		Talent.Modifier = FMath::Clamp(Talent.Modifier, -Talent.Value, 100 - Talent.Value);
	}

	SortTalents();
}

void UProtoTalentComponent::BroadcastTalentStateChanged()
{
	OnTalentsChanged.Broadcast();
	OnTalentPointsChanged.Broadcast(AvailableTalentPoints);
}
