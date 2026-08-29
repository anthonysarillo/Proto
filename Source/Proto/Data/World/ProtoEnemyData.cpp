// Sarillo Creative Co.

#include "Data/World/ProtoEnemyData.h"

#include "Data/Appearance/ProtoAppearanceData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/World/ProtoTribeData.h"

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

	if (DeathImpulseMultiplier < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "InvalidDeathImpulseMultiplier", "DeathImpulseMultiplier cannot be negative."));
	}

	if (bCanBeLooted && DeathContactActionText.IsEmpty())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "MissingDeathContactActionText", "bCanBeLooted is true but DeathContactActionText is empty."));
	}

	if (!bPersistCorpse && CorpseLifetime <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "InvalidCorpseLifetime", "CorpseLifetime must be greater than 0 when bPersistCorpse is false."));
	}

	if (bCorpseLootIsCrime && !TribeTag.IsValid() && (!IsValid(TribeData.Get()) || !TribeData->TribeTag.IsValid()) && !IsValid(CrimeData))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CorpseLootCrimeMissingOwner", "Corpse loot is a crime but no TribeTag, TribeData, or CrimeData is set."));
	}

	if (bCorpseLootIsCrime
		&& !IsValid(CrimeData)
		&& !IsValid(WitnessedCorpseLootEvent.Get())
		&& !IsValid(UnwitnessedCorpseLootEvent.Get()))
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CorpseLootCrimeMissingEvents", "Corpse loot is a crime but no corpse loot crime events are set."));
	}

	if (IsValid(EventToRecordWhenDamagedByPlayer) && !EventToRecordWhenDamagedByPlayer->EventTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "DamageEventMissingTag", "EventToRecordWhenDamagedByPlayer has no valid EventTag."));
	}

	if (IsValid(EventToRecordWhenKilledByPlayer) && !EventToRecordWhenKilledByPlayer->EventTag.IsValid())
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "KillEventMissingTag", "EventToRecordWhenKilledByPlayer has no valid EventTag."));
	}

	const bool bHasCrimeTribe =
		TribeTag.IsValid()
		|| (IsValid(TribeData.Get()) && TribeData->TribeTag.IsValid())
		|| (IsValid(CrimeData.Get()) && CrimeData->OwnerTribe.IsValid())
		|| (IsValid(CrimeData.Get()) && IsValid(CrimeData->OwnerTribeData.Get()) && CrimeData->OwnerTribeData->TribeTag.IsValid());
	if ((bPlayerDamageIsCrime || bPlayerKillIsCrime) && !bHasCrimeTribe)
	{
		Warnings.Add(NSLOCTEXT("ProtoEnemyData", "CrimeMissingTribe", "Crime events are enabled but no TribeTag or TribeData is set."));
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
