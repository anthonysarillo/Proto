// Sarillo Creative Co.

#include "Data/World/ProtoEnemyData.h"

#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"

TArray<FText> UProtoEnemyData::ValidateData() const
{
	TArray<FText> Warnings;

	if (EnemyId.IsNone())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingEnemyId", "EnemyId is not set."));
	}

	if (EnemyType == EProtoEnemyType::None || EnemyType == EProtoEnemyType::All)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "InvalidEnemyType", "EnemyType must be NonPlayer or Creature."));
	}

	if (DisplayName.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingDisplayName", "DisplayName is empty."));
	}

	if (EnemyType == EProtoEnemyType::NonPlayer && !IsValid(AppearanceData))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingNonPlayerAppearanceData", "NonPlayer EnemyData is missing AppearanceData."));
	}

	if (bAwardExperienceOnDeath && ExperienceReward <= 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingExperienceReward", "bAwardExperienceOnDeath is true but ExperienceReward is 0."));
	}

	if (bAwardCurrencyOnDeath && CurrencyReward <= 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingCurrencyReward", "bAwardCurrencyOnDeath is true but CurrencyReward is 0."));
	}

	if (IsValid(EventToRecordWhenDamagedByPlayer) && !EventToRecordWhenDamagedByPlayer->EventTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "DamageEventMissingTag", "EventToRecordWhenDamagedByPlayer has no valid EventTag."));
	}

	if (IsValid(EventToRecordWhenKilledByPlayer) && !EventToRecordWhenKilledByPlayer->EventTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "KillEventMissingTag", "EventToRecordWhenKilledByPlayer has no valid EventTag."));
	}

	if ((bPlayerDamageIsCrime || bPlayerKillIsCrime) && !TribeTag.IsValid() && (!IsValid(CrimeData) || !CrimeData->OwnerTribe.IsValid()))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CrimeMissingTribe", "Crime events are enabled but TribeTag is not set."));
	}

	if ((bPlayerDamageIsCrime || bPlayerKillIsCrime) && !IsValid(CrimeData) && CrimeWitnessRadius <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CrimeInvalidWitnessRadius", "Crime events are enabled but CrimeWitnessRadius is 0."));
	}

	if (bPlayerDamageIsCrime
		&& !IsValid(CrimeData)
		&& !IsValid(WitnessedAssaultEvent.Get())
		&& !IsValid(UnwitnessedAssaultEvent.Get())
		&& !IsValid(EventToRecordWhenDamagedByPlayer.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CrimeMissingAssaultEvent", "Player damage is a crime but no assault event is set."));
	}

	if (bPlayerKillIsCrime
		&& !IsValid(CrimeData)
		&& !IsValid(WitnessedMurderEvent.Get())
		&& !IsValid(UnwitnessedMurderEvent.Get())
		&& !IsValid(EventToRecordWhenKilledByPlayer.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CrimeMissingMurderEvent", "Player kill is a crime but no murder event is set."));
	}

	return Warnings;
}
