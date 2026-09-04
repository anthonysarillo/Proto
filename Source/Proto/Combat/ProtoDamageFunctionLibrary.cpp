// Sarillo Creative Co.

#include "Combat/ProtoDamageFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Creature/ProtoCreature.h"
#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoTribeData.h"
#include "Engine/HitResult.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "HAL/IConsoleManager.h"

namespace
{
	static TAutoConsoleVariable<int32> CVarProtoDamageDebug(
		TEXT("proto.Damage.Debug"),
		0,
		TEXT("Logs detailed Proto damage calculations when set to 1."),
		ECVF_Default);

	const FName Talent_Firearms(TEXT("Firearms"));
	const FName Talent_Bomber(TEXT("Bomber"));
	const FName Talent_Fisticuffs(TEXT("Fisticuffs"));
	const FName Talent_CloseQuarters(TEXT("CloseQuarters"));

	FGameplayTag ResolveDamageEnemyCrimeOwnerTribe(const UProtoEnemyData* EnemyData)
	{
		if (!IsValid(EnemyData))
		{
			return FGameplayTag();
		}

		if (EnemyData->TribeTag.IsValid())
		{
			return EnemyData->TribeTag;
		}

		if (IsValid(EnemyData->TribeData.Get()) && EnemyData->TribeData->TribeTag.IsValid())
		{
			return EnemyData->TribeData->TribeTag;
		}

		if (IsValid(EnemyData->CrimeData))
		{
			if (EnemyData->CrimeData->OwnerTribe.IsValid())
			{
				return EnemyData->CrimeData->OwnerTribe;
			}

			if (IsValid(EnemyData->CrimeData->OwnerTribeData.Get()))
			{
				return EnemyData->CrimeData->OwnerTribeData->TribeTag;
			}
		}

		return FGameplayTag();
	}

	UProtoEventData* ResolveDamageWitnessedAssaultEvent(const UProtoEnemyData* EnemyData)
	{
		if (!IsValid(EnemyData))
		{
			return nullptr;
		}

		if (IsValid(EnemyData->WitnessedAssaultEvent.Get()))
		{
			return EnemyData->WitnessedAssaultEvent.Get();
		}

		if (IsValid(EnemyData->CrimeData) && IsValid(EnemyData->CrimeData->WitnessedAssaultEvent))
		{
			return EnemyData->CrimeData->WitnessedAssaultEvent.Get();
		}

		return EnemyData->EventToRecordWhenDamagedByPlayer.Get();
	}

	UProtoEventData* ResolveDamageUnwitnessedAssaultEvent(const UProtoEnemyData* EnemyData)
	{
		if (!IsValid(EnemyData))
		{
			return nullptr;
		}

		if (IsValid(EnemyData->UnwitnessedAssaultEvent.Get()))
		{
			return EnemyData->UnwitnessedAssaultEvent.Get();
		}

		return IsValid(EnemyData->CrimeData) ? EnemyData->CrimeData->UnwitnessedAssaultEvent.Get() : nullptr;
	}

	bool DoesModifierAffectWeapon(const FProtoDamageModifierData& ModifierData, const UProtoWeaponData* WeaponData)
	{
		return IsValid(WeaponData)
			&& (ModifierData.AffectedWeaponTypes.IsEmpty()
				|| ModifierData.AffectedWeaponTypes.Contains(WeaponData->WeaponItemType));
	}

	void ApplyDamageModifierData(const FProtoDamageModifierData& ModifierData, const UProtoWeaponData* WeaponData, FProtoDamageModifiers& DamageModifiers)
	{
		if (!DoesModifierAffectWeapon(ModifierData, WeaponData))
		{
			return;
		}

		DamageModifiers.PerkModifier *= FMath::Max(0.f, ModifierData.PerkModifierMultiplier);
		DamageModifiers.DamageMultiplier *= FMath::Max(0.f, ModifierData.DamageMultiplier);
		DamageModifiers.SkillBonus *= FMath::Max(0.f, ModifierData.SkillBonusMultiplier);
		DamageModifiers.AmmoModifier *= FMath::Max(0.f, ModifierData.AmmoModifierMultiplier);
		DamageModifiers.CriticalChanceBonus += FMath::Max(0.f, ModifierData.CriticalChanceBonus);
		DamageModifiers.CriticalHitMultiplierBonus += FMath::Max(0.f, ModifierData.CriticalHitMultiplierBonus);
		DamageModifiers.DamageThresholdIgnoreFlat += FMath::Max(0.f, ModifierData.DamageThresholdIgnoreFlat);
		DamageModifiers.DeathImpulseMultiplier *= FMath::Max(0.f, ModifierData.DeathImpulseMultiplier);
	}

	float GetRangeDamageMultiplier(const UProtoWeaponData* WeaponData, float AttackDistance)
	{
		if (!IsValid(WeaponData) || AttackDistance <= 0.f)
		{
			return 1.f;
		}

		const bool bUsesRangedFalloff =
			WeaponData->WeaponItemType == EProtoWeaponItemType::Pistol
			|| WeaponData->WeaponItemType == EProtoWeaponItemType::Rifle
			|| WeaponData->WeaponItemType == EProtoWeaponItemType::Shotgun;
		if (!bUsesRangedFalloff || WeaponData->GetMaxRange() <= 0.f)
		{
			return 1.f;
		}

		const float EffectiveRange = FMath::Max(0.f, WeaponData->EffectiveRange);
		const float MaxRange = WeaponData->GetMaxRange();
		if (AttackDistance <= EffectiveRange)
		{
			return 1.f;
		}

		if (AttackDistance > MaxRange)
		{
			return 0.f;
		}

		const float FalloffRange = MaxRange - EffectiveRange;
		if (FalloffRange <= UE_SMALL_NUMBER)
		{
			return 0.f;
		}

		return FMath::Clamp(1.f - ((AttackDistance - EffectiveRange) / FalloffRange), 0.f, 1.f);
	}

	FName GetDamageTalentIdForWeapon(const UProtoWeaponData* WeaponData)
	{
		if (!IsValid(WeaponData))
		{
			return NAME_None;
		}

		switch (WeaponData->WeaponItemType)
		{
		case EProtoWeaponItemType::Unarmed:
			return Talent_Fisticuffs;

		case EProtoWeaponItemType::MeleeOneHanded:
		case EProtoWeaponItemType::MeleeTwoHanded:
			return Talent_CloseQuarters;

		case EProtoWeaponItemType::Pistol:
		case EProtoWeaponItemType::Rifle:
		case EProtoWeaponItemType::Shotgun:
			return Talent_Firearms;

		case EProtoWeaponItemType::Explosive:
			return Talent_Bomber;

		default:
			return NAME_None;
		}
	}

	FName GetBodyPartChallengeName(EProtoBodyPart BodyPart)
	{
		switch (BodyPart)
		{
		case EProtoBodyPart::Head:
			return TEXT("Head");

		case EProtoBodyPart::Torso:
			return TEXT("Torso");

		case EProtoBodyPart::LeftArm:
			return TEXT("LeftArm");

		case EProtoBodyPart::RightArm:
			return TEXT("RightArm");

		case EProtoBodyPart::LeftLeg:
			return TEXT("LeftLeg");

		case EProtoBodyPart::RightLeg:
			return TEXT("RightLeg");

		case EProtoBodyPart::None:
		default:
			return NAME_None;
		}
	}

	float GetAttributeBaseDamageBonus(const AProtoCharacter* DamageSource, const UProtoWeaponData* WeaponData)
	{
		if (!IsValid(DamageSource) || !IsValid(WeaponData))
		{
			return 0.f;
		}

		const UProtoAttributeSet* AttributeSet = DamageSource->GetAttributeSet();
		if (!IsValid(AttributeSet))
		{
			return 0.f;
		}

		switch (WeaponData->WeaponItemType)
		{
		case EProtoWeaponItemType::Unarmed:
			return FMath::Max(0.f, AttributeSet->GetUnarmedDamage());

		case EProtoWeaponItemType::MeleeOneHanded:
		case EProtoWeaponItemType::MeleeTwoHanded:
			return FMath::Max(0.f, AttributeSet->GetMeleeDamage());

		default:
			return 0.f;
		}
	}

	bool IsPlayerSneakCritical(const AProtoCharacter* DamageSource)
	{
		const AProtoPlayer* PlayerSource = Cast<AProtoPlayer>(DamageSource);
		if (!IsValid(PlayerSource) || !PlayerSource->IsStealthed())
		{
			return false;
		}

		const AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(PlayerSource->GetController());
		return IsValid(ProtoPlayerController)
			&& ProtoPlayerController->HasWorldStatus(EProtoWorldStatusType::Undetected)
			&& !ProtoPlayerController->HasWorldStatus(EProtoWorldStatusType::Combat)
			&& !ProtoPlayerController->HasWorldStatus(EProtoWorldStatusType::Visible);
	}

	bool IsPlayerInCombat(const AProtoCharacter* DamageSource)
	{
		const AProtoPlayer* PlayerSource = Cast<AProtoPlayer>(DamageSource);
		const AProtoPlayerController* ProtoPlayerController = IsValid(PlayerSource)
			? Cast<AProtoPlayerController>(PlayerSource->GetController())
			: nullptr;
		return IsValid(ProtoPlayerController)
			&& ProtoPlayerController->HasWorldStatus(EProtoWorldStatusType::Combat);
	}

	bool IsCharacterBlocking(const AProtoCharacter* Character)
	{
		if (const AProtoPlayer* Player = Cast<AProtoPlayer>(Character))
		{
			return Player->IsBlocking();
		}

		return false;
	}

	FProtoDamageModifiers MakeCharacterDamageModifiers(
		const AProtoCharacter* DamageSource,
		const AProtoCharacter* DamageTarget,
		const UProtoWeaponData* WeaponData,
		const FProtoDamageModifiers& BaseModifiers)
	{
		FProtoDamageModifiers DamageModifiers = BaseModifiers;
		if (!IsValid(DamageSource) || !IsValid(WeaponData))
		{
			return DamageModifiers;
		}

		if (const UProtoEquipmentComponent* EquipmentComponent = DamageSource->GetEquipmentComponent())
		{
			ApplyDamageModifierData(WeaponData->DamageModifier, WeaponData, DamageModifiers);
			ApplyDamageModifierData(EquipmentComponent->GetEquippedBodyArmorData() ? EquipmentComponent->GetEquippedBodyArmorData()->DamageModifier : FProtoDamageModifierData(), WeaponData, DamageModifiers);
			ApplyDamageModifierData(EquipmentComponent->GetEquippedHeadwearData() ? EquipmentComponent->GetEquippedHeadwearData()->DamageModifier : FProtoDamageModifierData(), WeaponData, DamageModifiers);
			ApplyDamageModifierData(EquipmentComponent->GetEquippedFullBodyArmorData() ? EquipmentComponent->GetEquippedFullBodyArmorData()->DamageModifier : FProtoDamageModifierData(), WeaponData, DamageModifiers);
		}

		DamageModifiers.DamageMultiplier *= DamageSource->GetBodyPartOutgoingDamageMultiplier(WeaponData->WeaponItemType);

		const AProtoPlayerState* ProtoPlayerState = DamageSource->GetPlayerState<AProtoPlayerState>();
		if (IsValid(ProtoPlayerState))
		{
			if (const UProtoTalentComponent* TalentComponent = ProtoPlayerState->GetTalentComponent())
			{
				const FName DamageTalentId = GetDamageTalentIdForWeapon(WeaponData);
				const int32 TalentValue = TalentComponent->GetTalentValueById(DamageTalentId);
				DamageModifiers.SkillBonus *= 1.f + (FMath::Clamp(TalentValue, 0, 100) * FMath::Max(0.f, WeaponData->TalentDamageBonusPerPoint));
			}

			if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
			{
				for (const FProtoPerkState& PerkState : PerkComponent->GetPerks())
				{
					if (!IsValid(PerkState.PerkData) || PerkState.PurchasedRank <= 0)
					{
						continue;
					}

					for (int32 RankIndex = 0; RankIndex < PerkState.PurchasedRank; ++RankIndex)
					{
						ApplyDamageModifierData(PerkState.PerkData->DamageModifierPerRank, WeaponData, DamageModifiers);
					}

					DamageModifiers.CriticalDamageAgainstCreaturesMultiplier *= FMath::Pow(
						FMath::Max(0.f, PerkState.PerkData->GameplayModifierPerRank.CriticalDamageAgainstCreaturesMultiplier),
						PerkState.PurchasedRank);
				}

				DamageModifiers.CriticalHitDamageMultiplier *= PerkComponent->GetCriticalHitDamageMultiplier();

				if (IsPlayerSneakCritical(DamageSource))
				{
					DamageModifiers.SneakCriticalDamageMultiplier *= PerkComponent->GetSneakCriticalDamageMultiplier(WeaponData);
				}

				if (IsCharacterBlocking(DamageTarget))
				{
					DamageModifiers.DamageMultiplier *= PerkComponent->GetBlockedTargetDamageMultiplier(WeaponData);
				}
			}
		}

		return DamageModifiers;
	}

	void ReportPlayerDamageChallengeCredit(const AProtoCharacter* DamageSource, const FProtoDamageResult& DamageResult)
	{
		if (!IsValid(DamageSource) || !IsValid(DamageResult.WeaponData) || DamageResult.FinalDamage <= 0.f)
		{
			return;
		}

		AProtoPlayerState* ProtoPlayerState = DamageSource->GetPlayerState<AProtoPlayerState>();
		if (!IsValid(ProtoPlayerState))
		{
			return;
		}

		UProtoChallengeComponent* ChallengeComponent = ProtoPlayerState->GetChallengeComponent();
		if (!IsValid(ChallengeComponent))
		{
			return;
		}

		ChallengeComponent->ReportDamage(
			GetBodyPartChallengeName(DamageResult.HitBodyPart),
			NAME_None,
			FMath::Max(1, FMath::RoundToInt(DamageResult.FinalDamage)),
			DamageResult.WeaponData);
	}

	void RecordPlayerDamageEvent(const AProtoCharacter* DamageSource, const AProtoCharacter* DamageTarget)
	{
		if (!IsValid(DamageSource) || !IsValid(DamageTarget))
		{
			return;
		}

		const UProtoEnemyData* EnemyData = DamageTarget->GetCombatEnemyData();
		if (!IsValid(EnemyData))
		{
			return;
		}

		if (EnemyData->bPlayerDamageIsCrime)
		{
			const UProtoCrimeData* CrimeData = EnemyData->CrimeData;
			UProtoCrimeFunctionLibrary::ReportCrime(
				const_cast<AProtoCharacter*>(DamageSource),
				const_cast<AProtoCharacter*>(DamageSource),
				const_cast<AProtoCharacter*>(DamageTarget),
				ResolveDamageEnemyCrimeOwnerTribe(EnemyData),
				ResolveDamageWitnessedAssaultEvent(EnemyData),
				ResolveDamageUnwitnessedAssaultEvent(EnemyData),
				IsValid(CrimeData) ? CrimeData->WitnessRadius : EnemyData->CrimeWitnessRadius,
				IsValid(CrimeData) ? CrimeData->bRequiresLineOfSight : EnemyData->bCrimeRequiresLineOfSight,
				IsValid(CrimeData) ? CrimeData->bAlertWitnesses : EnemyData->bAlertWitnessesOnCrime,
				IsValid(CrimeData) ? CrimeData->AssaultWitnessReaction : EProtoCrimeWitnessReaction::Attack);
			return;
		}

		UProtoEventData* DamageEvent = EnemyData->EventToRecordWhenDamagedByPlayer.Get();
		if (!IsValid(DamageEvent))
		{
			return;
		}

		AProtoPlayerState* ProtoPlayerState = DamageSource->GetPlayerState<AProtoPlayerState>();
		UProtoEventComponent* EventComponent = IsValid(ProtoPlayerState)
			? ProtoPlayerState->GetEventComponent()
			: nullptr;
		if (IsValid(EventComponent))
		{
			EventComponent->RecordEvent(DamageEvent, const_cast<AProtoCharacter*>(DamageSource), const_cast<AProtoCharacter*>(DamageTarget));
		}
	}

	FVector GetDamageDirection(AActor* DamageSource, AActor* DamageTarget, const FHitResult* HitResult)
	{
		if (HitResult && !HitResult->TraceStart.Equals(HitResult->TraceEnd))
		{
			return (HitResult->TraceEnd - HitResult->TraceStart).GetSafeNormal();
		}

		if (IsValid(DamageSource) && IsValid(DamageTarget))
		{
			return (DamageTarget->GetActorLocation() - DamageSource->GetActorLocation()).GetSafeNormal();
		}

		return FVector::ForwardVector;
	}

	FVector GetDamageImpactPoint(AActor* DamageTarget, const FHitResult* HitResult)
	{
		if (HitResult)
		{
			if (!HitResult->ImpactPoint.IsNearlyZero())
			{
				return HitResult->ImpactPoint;
			}

			if (!HitResult->Location.IsNearlyZero())
			{
				return HitResult->Location;
			}
		}

		return IsValid(DamageTarget) ? DamageTarget->GetActorLocation() : FVector::ZeroVector;
	}

	bool ApplyWeaponDamageInternal(
		AActor* DamageSource,
		AActor* DamageTarget,
		const UProtoWeaponData* WeaponData,
		const FProtoDamageModifiers& DamageModifiers,
		const FHitResult* HitResult,
		FProtoDamageResult& OutDamageResult)
	{
		OutDamageResult = FProtoDamageResult();

		if (!IsValid(DamageSource) || !IsValid(DamageTarget) || !IsValid(WeaponData))
		{
			return false;
		}

		AProtoCharacter* TargetCharacter = Cast<AProtoCharacter>(DamageTarget);
		const AProtoCharacter* SourceCharacter = Cast<AProtoCharacter>(DamageSource);
		if (IsValid(TargetCharacter) && TargetCharacter->IsDead())
		{
			return false;
		}

		const float AttackDistance = FVector::Dist(DamageSource->GetActorLocation(), DamageTarget->GetActorLocation());
		OutDamageResult = UProtoDamageFunctionLibrary::CalculateWeaponDamage(SourceCharacter, TargetCharacter, WeaponData, DamageModifiers, AttackDistance);
		OutDamageResult.DamageSource = DamageSource;
		OutDamageResult.SourceCharacter = const_cast<AProtoCharacter*>(SourceCharacter);
		OutDamageResult.TargetCharacter = TargetCharacter;
		OutDamageResult.WeaponData = const_cast<UProtoWeaponData*>(WeaponData);
		OutDamageResult.ImpactPoint = GetDamageImpactPoint(DamageTarget, HitResult);
		OutDamageResult.DeathImpulseDirection = GetDamageDirection(DamageSource, DamageTarget, HitResult);
		OutDamageResult.HitBoneName = HitResult ? HitResult->BoneName : NAME_None;
		OutDamageResult.HitBodyPart = IsValid(TargetCharacter)
			? TargetCharacter->ResolveBodyPartFromBone(OutDamageResult.HitBoneName)
			: EProtoBodyPart::None;
		OutDamageResult.DeathImpulseStrength = FMath::Max(0.f, WeaponData->DeathImpulseStrength * OutDamageResult.DeathImpulseMultiplier);
		if (OutDamageResult.FinalDamage <= 0.f)
		{
			UE_LOG(LogTemp, Log, TEXT("Weapon damage negated. Source=%s Target=%s Weapon=%s Distance=%.2f EffectiveRange=%.2f MaxRange=%.2f RangeMultiplier=%.2f Base=%.2f PreDefense=%.2f DR=%.2f DT=%.2f CritChance=%.2f Crit=%s."),
				*GetNameSafe(DamageSource),
				*GetNameSafe(DamageTarget),
				*GetNameSafe(WeaponData),
				OutDamageResult.AttackDistance,
				WeaponData->EffectiveRange,
				WeaponData->GetMaxRange(),
				OutDamageResult.RangeDamageMultiplier,
				OutDamageResult.BaseDamage,
				OutDamageResult.PreDefenseDamage,
				OutDamageResult.DamageResistance,
				OutDamageResult.DamageThreshold,
				OutDamageResult.CriticalChance,
				OutDamageResult.bCriticalHit ? TEXT("true") : TEXT("false"));
			return false;
		}

		UAbilitySystemComponent* TargetAbilitySystem = DamageTarget->FindComponentByClass<UAbilitySystemComponent>();
		if (!IsValid(TargetAbilitySystem))
		{
			return false;
		}

		if (IsValid(TargetCharacter))
		{
			TargetCharacter->RecordLastDamageSource(DamageSource, const_cast<UProtoWeaponData*>(WeaponData));
			TargetCharacter->RecordLastDamageImpact(
				OutDamageResult.ImpactPoint,
				OutDamageResult.DeathImpulseDirection,
				OutDamageResult.HitBoneName,
				OutDamageResult.DeathImpulseStrength);

			if (AProtoNonPlayerController* TargetNonPlayerController = Cast<AProtoNonPlayerController>(TargetCharacter->GetController()))
			{
				TargetNonPlayerController->NotifyDamagedByActor(DamageSource);
			}
		}

		TargetAbilitySystem->ApplyModToAttribute(
			UProtoAttributeSet::GetHealthAttribute(),
			EGameplayModOp::Additive,
			-OutDamageResult.FinalDamage);

		if (const UProtoAttributeSet* TargetAttributeSet = IsValid(TargetCharacter) ? TargetCharacter->GetAttributeSet() : nullptr)
		{
			OutDamageResult.bKilledTarget = TargetAttributeSet->GetHealth() <= 0.f;
		}

		if (IsValid(TargetCharacter))
		{
			OutDamageResult.bCrippledBodyPart = TargetCharacter->ApplyBodyPartDamage(
				OutDamageResult.HitBodyPart,
				OutDamageResult.FinalDamage,
				DamageSource,
				const_cast<UProtoWeaponData*>(WeaponData),
				OutDamageResult);

			TargetCharacter->NotifyDamageTaken(DamageSource, const_cast<UProtoWeaponData*>(WeaponData), OutDamageResult);

			if (UProtoEquipmentComponent* TargetEquipmentComponent = TargetCharacter->GetEquipmentComponent())
			{
				TargetEquipmentComponent->DamageEquippedArmorCondition(OutDamageResult.FinalDamage);
			}
		}

		ReportPlayerDamageChallengeCredit(SourceCharacter, OutDamageResult);
		if (!OutDamageResult.bKilledTarget)
		{
			RecordPlayerDamageEvent(SourceCharacter, TargetCharacter);
		}

		if (OutDamageResult.bCriticalHit && IsValid(SourceCharacter))
		{
			if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(SourceCharacter->GetController()))
			{
				ProtoPlayerController->QueueGameplayPopupMessage(NSLOCTEXT("ProtoDamage", "CriticalHitPopup", "Critical Hit"));
			}
		}

		if (OutDamageResult.bCrippledBodyPart && IsValid(SourceCharacter))
		{
			if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(SourceCharacter->GetController()))
			{
				ProtoPlayerController->QueueGameplayPopupMessage(FText::Format(
					NSLOCTEXT("ProtoDamage", "CrippledBodyPartPopup", "Crippled {0}"),
					AProtoCharacter::GetBodyPartDisplayName(OutDamageResult.HitBodyPart)));
			}
		}

		if (IsValid(SourceCharacter) && IsValid(TargetCharacter) && IsValid(WeaponData) && WeaponData->WeaponItemType == EProtoWeaponItemType::Unarmed)
		{
			const AProtoPlayerState* SourcePlayerState = SourceCharacter->GetPlayerState<AProtoPlayerState>();
			const UProtoPerkComponent* SourcePerkComponent = IsValid(SourcePlayerState) ? SourcePlayerState->GetPerkComponent() : nullptr;
			const float StopMovementSeconds = IsValid(SourcePerkComponent) ? SourcePerkComponent->GetStopMovementOnHitSeconds(WeaponData) : 0.f;
			if (StopMovementSeconds > 0.f)
			{
				if (AProtoNonPlayerController* TargetNonPlayerController = Cast<AProtoNonPlayerController>(TargetCharacter->GetController()))
				{
					TargetNonPlayerController->StopBehaviorMovementForSeconds(StopMovementSeconds);
				}
			}
		}

		if (IsValid(SourceCharacter) && IsValid(TargetCharacter))
		{
			if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(SourceCharacter->GetController()))
			{
				ProtoPlayerController->SetCombatTarget(TargetCharacter);
			}
		}

		UE_LOG(LogTemp, Log, TEXT("Weapon damage applied. Source=%s Target=%s Weapon=%s Distance=%.2f RangeMultiplier=%.2f Base=%.2f PreDefense=%.2f Final=%.2f Perk=%.2f DamageMult=%.2f Condition=%.2f Skill=%.2f Ammo=%.2f CritChanceBonus=%.2f CritHitBonus=%.2f DR=%.2f DT=%.2f ConditionalDT=%.2f DTIgnored=%.2f CritChance=%.2f Crit=%s Bone=%s BodyPart=%d Crippled=%s Impulse=%.2f ImpulseMult=%.2f."),
			*GetNameSafe(DamageSource),
			*GetNameSafe(DamageTarget),
			*GetNameSafe(WeaponData),
			OutDamageResult.AttackDistance,
			OutDamageResult.RangeDamageMultiplier,
			OutDamageResult.BaseDamage,
			OutDamageResult.PreDefenseDamage,
			OutDamageResult.FinalDamage,
			OutDamageResult.PerkModifier,
			OutDamageResult.DamageMultiplier,
			OutDamageResult.ConditionPenalty,
			OutDamageResult.SkillBonus,
			OutDamageResult.AmmoModifier,
			OutDamageResult.CriticalChanceBonus,
			OutDamageResult.CriticalHitMultiplierBonus,
			OutDamageResult.DamageResistance,
			OutDamageResult.DamageThreshold,
			OutDamageResult.ConditionalDamageThresholdBonus,
			OutDamageResult.DamageThresholdIgnored,
			OutDamageResult.CriticalChance,
			OutDamageResult.bCriticalHit ? TEXT("true") : TEXT("false"),
			*OutDamageResult.HitBoneName.ToString(),
			static_cast<int32>(OutDamageResult.HitBodyPart),
			OutDamageResult.bCrippledBodyPart ? TEXT("true") : TEXT("false"),
			OutDamageResult.DeathImpulseStrength,
			OutDamageResult.DeathImpulseMultiplier);

		if (CVarProtoDamageDebug.GetValueOnGameThread() != 0)
		{
			const UProtoEquipmentComponent* SourceEquipmentComponent = IsValid(SourceCharacter) ? SourceCharacter->GetEquipmentComponent() : nullptr;
			const UProtoEquipmentComponent* TargetEquipmentComponent = IsValid(TargetCharacter) ? TargetCharacter->GetEquipmentComponent() : nullptr;
			const float SourceWeaponConditionPercent = IsValid(SourceEquipmentComponent) ? SourceEquipmentComponent->GetEquippedWeaponConditionPercent() : 1.f;
			const float TargetArmorConditionPercent = IsValid(TargetEquipmentComponent) ? TargetEquipmentComponent->GetLowestEquippedArmorConditionPercent() : 1.f;

			UE_LOG(LogTemp, Log, TEXT("Damage debug: Weapon=%s Type=%d Source=%s Target=%s Distance=%.2f EffectiveRange=%.2f MaxRange=%.2f RangeMultiplier=%.2f WeaponCondition=%.2f ArmorCondition=%.2f Base=%.2f PreDefense=%.2f Final=%.2f DR=%.2f DT=%.2f ConditionalDT=%.2f CritChance=%.2f Crit=%s Perk=%.2f DamageMult=%.2f Condition=%.2f Skill=%.2f Ammo=%.2f."),
				*GetNameSafe(WeaponData),
				static_cast<int32>(WeaponData->WeaponItemType),
				*GetNameSafe(DamageSource),
				*GetNameSafe(DamageTarget),
				OutDamageResult.AttackDistance,
				WeaponData->EffectiveRange,
				WeaponData->GetMaxRange(),
				OutDamageResult.RangeDamageMultiplier,
				SourceWeaponConditionPercent,
				TargetArmorConditionPercent,
				OutDamageResult.BaseDamage,
				OutDamageResult.PreDefenseDamage,
				OutDamageResult.FinalDamage,
				OutDamageResult.DamageResistance,
				OutDamageResult.DamageThreshold,
				OutDamageResult.ConditionalDamageThresholdBonus,
				OutDamageResult.CriticalChance,
				OutDamageResult.bCriticalHit ? TEXT("true") : TEXT("false"),
				OutDamageResult.PerkModifier,
				OutDamageResult.DamageMultiplier,
				OutDamageResult.ConditionPenalty,
				OutDamageResult.SkillBonus,
				OutDamageResult.AmmoModifier);
		}

		return true;
	}
}

bool UProtoDamageFunctionLibrary::ApplyWeaponDamage(
	AActor* DamageSource,
	AActor* DamageTarget,
	const UProtoWeaponData* WeaponData,
	const FProtoDamageModifiers& DamageModifiers,
	FProtoDamageResult& OutDamageResult)
{
	return ApplyWeaponDamageInternal(DamageSource, DamageTarget, WeaponData, DamageModifiers, nullptr, OutDamageResult);
}

bool UProtoDamageFunctionLibrary::ApplyWeaponDamageFromHit(
	AActor* DamageSource,
	AActor* DamageTarget,
	const UProtoWeaponData* WeaponData,
	const FProtoDamageModifiers& DamageModifiers,
	const FHitResult& HitResult,
	FProtoDamageResult& OutDamageResult)
{
	return ApplyWeaponDamageInternal(DamageSource, DamageTarget, WeaponData, DamageModifiers, &HitResult, OutDamageResult);
}

FProtoDamageResult UProtoDamageFunctionLibrary::CalculateWeaponDamage(
	const AProtoCharacter* DamageSource,
	const AProtoCharacter* DamageTarget,
	const UProtoWeaponData* WeaponData,
	const FProtoDamageModifiers& DamageModifiers,
	float AttackDistance)
{
	FProtoDamageResult Result;
	if (!IsValid(WeaponData))
	{
		return Result;
	}

	Result.SourceCharacter = const_cast<AProtoCharacter*>(DamageSource);
	Result.TargetCharacter = const_cast<AProtoCharacter*>(DamageTarget);
	Result.WeaponData = const_cast<UProtoWeaponData*>(WeaponData);

	const FProtoDamageModifiers ResolvedModifiers = MakeCharacterDamageModifiers(DamageSource, DamageTarget, WeaponData, DamageModifiers);

	Result.PerkModifier = FMath::Max(0.f, ResolvedModifiers.PerkModifier);
	Result.DamageMultiplier = FMath::Max(0.f, ResolvedModifiers.DamageMultiplier);
	Result.ConditionPenalty = FMath::Max(0.f, ResolvedModifiers.ConditionPenalty);
	Result.SkillBonus = FMath::Max(0.f, ResolvedModifiers.SkillBonus);
	Result.AmmoModifier = FMath::Max(0.f, ResolvedModifiers.AmmoModifier);
	Result.AttackDistance = FMath::Max(0.f, AttackDistance);
	Result.RangeDamageMultiplier = GetRangeDamageMultiplier(WeaponData, Result.AttackDistance);
	Result.CriticalChanceBonus = FMath::Max(0.f, ResolvedModifiers.CriticalChanceBonus);
	Result.CriticalHitMultiplierBonus = FMath::Max(0.f, ResolvedModifiers.CriticalHitMultiplierBonus);
	Result.CriticalDamageAgainstCreaturesMultiplier = FMath::Max(0.f, ResolvedModifiers.CriticalDamageAgainstCreaturesMultiplier);
	Result.CriticalHitDamageMultiplier = FMath::Max(0.f, ResolvedModifiers.CriticalHitDamageMultiplier);
	Result.DamageThresholdIgnored = FMath::Max(0.f, ResolvedModifiers.DamageThresholdIgnoreFlat);
	Result.DeathImpulseMultiplier = FMath::Max(0.f, ResolvedModifiers.DeathImpulseMultiplier);

	if (IsValid(DamageSource))
	{
		if (const UProtoAttributeSet* AttributeSet = DamageSource->GetAttributeSet())
		{
			const float BodyCriticalChanceMultiplier = DamageSource->GetBodyPartCriticalChanceMultiplier();
			Result.CriticalChance = FMath::Clamp((AttributeSet->GetCriticalChance() + Result.CriticalChanceBonus) * BodyCriticalChanceMultiplier, 0.f, 1.f);
		}
	}

	if (IsValid(DamageTarget))
	{
		if (const UProtoAttributeSet* AttributeSet = DamageTarget->GetAttributeSet())
		{
			float ConditionalDamageThresholdBonus = 0.f;
			if (const AProtoPlayerState* TargetPlayerState = DamageTarget->GetPlayerState<AProtoPlayerState>())
			{
				if (const UProtoPerkComponent* TargetPerkComponent = TargetPlayerState->GetPerkComponent())
				{
					ConditionalDamageThresholdBonus = TargetPerkComponent->GetDamageThresholdBonusAgainstWeapon(WeaponData);
				}
			}

			Result.ConditionalDamageThresholdBonus = ConditionalDamageThresholdBonus;
			Result.DamageResistance = FMath::Clamp(AttributeSet->GetDamageResistance(), 0.f, 0.8f);
			Result.DamageThreshold = FMath::Max(0.f, AttributeSet->GetDamageThreshold() + ConditionalDamageThresholdBonus - Result.DamageThresholdIgnored);
		}
	}

	Result.bCriticalHit = ResolvedModifiers.bForceCriticalHit
		|| IsPlayerSneakCritical(DamageSource)
		|| (Result.CriticalChance > 0.f && FMath::FRand() <= Result.CriticalChance);
	Result.BaseDamage = FMath::Max(0.f, WeaponData->Damage + GetAttributeBaseDamageBonus(DamageSource, WeaponData));
	if (Result.bCriticalHit)
	{
		float CriticalDamageMultiplier = FMath::Max(1.f, WeaponData->CriticalHitMultiplier + Result.CriticalHitMultiplierBonus);
		CriticalDamageMultiplier *= Result.CriticalHitDamageMultiplier;
		if (DamageTarget && DamageTarget->IsA<AProtoCreature>() && IsPlayerInCombat(DamageSource))
		{
			CriticalDamageMultiplier *= Result.CriticalDamageAgainstCreaturesMultiplier;
		}
		if (IsPlayerSneakCritical(DamageSource))
		{
			CriticalDamageMultiplier *= FMath::Max(0.f, ResolvedModifiers.SneakCriticalDamageMultiplier);
		}
		Result.BaseDamage *= CriticalDamageMultiplier;
	}

	Result.PreDefenseDamage = Result.BaseDamage
		* Result.PerkModifier
		* Result.DamageMultiplier
		* Result.ConditionPenalty
		* Result.SkillBonus
		* Result.AmmoModifier
		* Result.RangeDamageMultiplier;

	const float ThresholdReducedDamage = FMath::Max(0.f, Result.PreDefenseDamage - Result.DamageThreshold);
	Result.FinalDamage = ThresholdReducedDamage * (1.f - Result.DamageResistance);
	Result.bDamageNegated = Result.FinalDamage <= 0.f;

	return Result;
}
