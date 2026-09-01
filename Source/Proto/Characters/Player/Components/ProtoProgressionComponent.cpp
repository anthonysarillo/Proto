// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoProgressionComponent.h"

#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"

UProtoProgressionComponent::UProtoProgressionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

int32 UProtoProgressionComponent::GetExperienceToNextLevel() const
{
	if (PlayerLevel >= GetMaxPlayerLevel())
	{
		return GetExperienceRequiredForCurrentLevel();
	}

	return GetExperienceRequiredForLevel(PlayerLevel + 1);
}

int32 UProtoProgressionComponent::GetExperienceRequiredForCurrentLevel() const
{
	return GetExperienceRequiredForLevel(PlayerLevel);
}

void UProtoProgressionComponent::AddExperience(int32 ExperienceAmount)
{
	if (ExperienceAmount <= 0 || PlayerLevel >= GetMaxPlayerLevel())
	{
		return;
	}

	const int32 ModifiedExperienceAmount = CalculateExperienceGain(ExperienceAmount);
	if (ModifiedExperienceAmount <= 0)
	{
		return;
	}

	CurrentExperience += ModifiedExperienceAmount;
	TotalExperience += ModifiedExperienceAmount;
	ProcessLevelUps();
	BroadcastProgressionChanged();
}

void UProtoProgressionComponent::GrantLevels(int32 LevelCount)
{
	if (LevelCount <= 0 || PlayerLevel >= GetMaxPlayerLevel())
	{
		return;
	}

	const int32 OldLevel = PlayerLevel;
	PlayerLevel = FMath::Clamp(PlayerLevel + LevelCount, 1, GetMaxPlayerLevel());
	TotalExperience = FMath::Max(TotalExperience, GetExperienceRequiredForLevel(PlayerLevel));
	if (PlayerLevel >= GetMaxPlayerLevel())
	{
		TotalExperience = FMath::Min(TotalExperience, GetExperienceRequiredForLevel(GetMaxPlayerLevel()));
	}
	CurrentExperience = TotalExperience;

	if (OldLevel != PlayerLevel)
	{
		OnPlayerLevelChanged.Broadcast(OldLevel, PlayerLevel);
	}

	BroadcastProgressionChanged();
}

int32 UProtoProgressionComponent::CalculateExperienceGain(int32 ExperienceAmount) const
{
	if (ExperienceAmount <= 0)
	{
		return 0;
	}

	const AProtoPlayerState* ProtoPlayerState = Cast<AProtoPlayerState>(GetOwner());
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetPerkComponent()
		: nullptr;
	const float ExperienceMultiplier = IsValid(PerkComponent)
		? PerkComponent->GetExperienceGainedMultiplier()
		: 1.f;

	return FMath::Max(0, FMath::RoundToInt(ExperienceAmount * FMath::Max(0.f, ExperienceMultiplier)));
}

void UProtoProgressionComponent::SetProgressionState(int32 NewPlayerLevel, int32 NewCurrentExperience, int32 NewTotalExperience)
{
	const int32 OldLevel = PlayerLevel;
	PlayerLevel = FMath::Clamp(NewPlayerLevel, 1, GetMaxPlayerLevel());
	CurrentExperience = FMath::Max(0, NewCurrentExperience);
	TotalExperience = FMath::Max(0, NewTotalExperience);
	if (PlayerLevel >= GetMaxPlayerLevel())
	{
		TotalExperience = FMath::Min(TotalExperience, GetExperienceRequiredForLevel(GetMaxPlayerLevel()));
		CurrentExperience = FMath::Min(CurrentExperience, TotalExperience);
	}

	ProcessLevelUps();

	if (OldLevel != PlayerLevel)
	{
		OnPlayerLevelChanged.Broadcast(OldLevel, PlayerLevel);
	}

	BroadcastProgressionChanged();
}

FProtoSavedProgressionState UProtoProgressionComponent::MakeSaveData() const
{
	FProtoSavedProgressionState SaveData;
	SaveData.PlayerLevel = PlayerLevel;
	SaveData.CurrentExperience = CurrentExperience;
	SaveData.TotalExperience = TotalExperience;
	return SaveData;
}

void UProtoProgressionComponent::ApplySaveData(const FProtoSavedProgressionState& SaveData)
{
	SetProgressionState(SaveData.PlayerLevel, SaveData.CurrentExperience, SaveData.TotalExperience);
}

void UProtoProgressionComponent::ProcessLevelUps()
{
	int32 OldLevel = PlayerLevel;
	while (PlayerLevel < GetMaxPlayerLevel() && TotalExperience >= GetExperienceRequiredForLevel(PlayerLevel + 1))
	{
		++PlayerLevel;
	}

	CurrentExperience = TotalExperience;
	if (PlayerLevel >= GetMaxPlayerLevel())
	{
		TotalExperience = FMath::Min(TotalExperience, GetExperienceRequiredForLevel(GetMaxPlayerLevel()));
		CurrentExperience = TotalExperience;
	}

	if (OldLevel != PlayerLevel)
	{
		OnPlayerLevelChanged.Broadcast(OldLevel, PlayerLevel);
	}
}

void UProtoProgressionComponent::BroadcastProgressionChanged()
{
	OnProgressionChanged.Broadcast(PlayerLevel, CurrentExperience, GetExperienceToNextLevel());
}

int32 UProtoProgressionComponent::GetExperienceRequiredForLevel(int32 Level) const
{
	if (ExperienceRequiredByLevel.IsEmpty())
	{
		return 0;
	}

	const int32 ClampedLevel = FMath::Clamp(Level, 1, ExperienceRequiredByLevel.Num());
	return ExperienceRequiredByLevel[ClampedLevel - 1];
}

int32 UProtoProgressionComponent::GetMaxPlayerLevel() const
{
	return FMath::Max(1, ExperienceRequiredByLevel.Num());
}
