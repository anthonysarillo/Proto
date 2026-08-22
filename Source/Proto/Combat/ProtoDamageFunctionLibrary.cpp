// Sarillo Creative Co.

#include "Combat/ProtoDamageFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Data/Items/ProtoWeaponData.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

bool UProtoDamageFunctionLibrary::ApplyWeaponDamage(
	AActor* DamageSource,
	AActor* DamageTarget,
	const UProtoWeaponData* WeaponData,
	const FProtoDamageModifiers& DamageModifiers,
	FProtoDamageResult& OutDamageResult)
{
	OutDamageResult = FProtoDamageResult();

	if (!IsValid(DamageSource) || !IsValid(DamageTarget) || !IsValid(WeaponData))
	{
		return false;
	}

	const AProtoCharacter* TargetCharacter = Cast<AProtoCharacter>(DamageTarget);
	if (IsValid(TargetCharacter) && TargetCharacter->IsDead())
	{
		return false;
	}

	OutDamageResult = CalculateWeaponDamage(TargetCharacter, WeaponData, DamageModifiers);
	if (OutDamageResult.FinalDamage <= 0.f)
	{
		UE_LOG(LogTemp, Log, TEXT("Weapon damage negated. Source=%s Target=%s Weapon=%s Base=%.2f PreDefense=%.2f DR=%.2f DT=%.2f Crit=%s."),
			*GetNameSafe(DamageSource),
			*GetNameSafe(DamageTarget),
			*GetNameSafe(WeaponData),
			OutDamageResult.BaseDamage,
			OutDamageResult.PreDefenseDamage,
			OutDamageResult.DamageResistance,
			OutDamageResult.DamageThreshold,
			OutDamageResult.bCriticalHit ? TEXT("true") : TEXT("false"));
		return false;
	}

	UAbilitySystemComponent* TargetAbilitySystem = DamageTarget->FindComponentByClass<UAbilitySystemComponent>();
	if (!IsValid(TargetAbilitySystem))
	{
		return false;
	}

	TargetAbilitySystem->ApplyModToAttribute(
		UProtoAttributeSet::GetHealthAttribute(),
		EGameplayModOp::Additive,
		-OutDamageResult.FinalDamage);

	UE_LOG(LogTemp, Log, TEXT("Weapon damage applied. Source=%s Target=%s Weapon=%s Base=%.2f PreDefense=%.2f Final=%.2f Perk=%.2f DamageMult=%.2f Condition=%.2f Skill=%.2f Ammo=%.2f DR=%.2f DT=%.2f CritChance=%.2f Crit=%s."),
		*GetNameSafe(DamageSource),
		*GetNameSafe(DamageTarget),
		*GetNameSafe(WeaponData),
		OutDamageResult.BaseDamage,
		OutDamageResult.PreDefenseDamage,
		OutDamageResult.FinalDamage,
		OutDamageResult.PerkModifier,
		OutDamageResult.DamageMultiplier,
		OutDamageResult.ConditionPenalty,
		OutDamageResult.SkillBonus,
		OutDamageResult.AmmoModifier,
		OutDamageResult.DamageResistance,
		OutDamageResult.DamageThreshold,
		OutDamageResult.CriticalChance,
		OutDamageResult.bCriticalHit ? TEXT("true") : TEXT("false"));

	return true;
}

FProtoDamageResult UProtoDamageFunctionLibrary::CalculateWeaponDamage(
	const AProtoCharacter* DamageTarget,
	const UProtoWeaponData* WeaponData,
	const FProtoDamageModifiers& DamageModifiers)
{
	FProtoDamageResult Result;
	if (!IsValid(WeaponData))
	{
		return Result;
	}

	Result.PerkModifier = FMath::Max(0.f, DamageModifiers.PerkModifier);
	Result.DamageMultiplier = FMath::Max(0.f, DamageModifiers.DamageMultiplier);
	Result.ConditionPenalty = FMath::Max(0.f, DamageModifiers.ConditionPenalty);
	Result.SkillBonus = FMath::Max(0.f, DamageModifiers.SkillBonus);
	Result.AmmoModifier = FMath::Max(0.f, DamageModifiers.AmmoModifier);

	if (IsValid(DamageTarget))
	{
		if (const UProtoAttributeSet* AttributeSet = DamageTarget->GetAttributeSet())
		{
			Result.DamageResistance = FMath::Clamp(AttributeSet->GetDamageResistance(), 0.f, 0.8f);
			Result.DamageThreshold = FMath::Max(0.f, AttributeSet->GetDamageThreshold());
			Result.CriticalChance = FMath::Clamp(AttributeSet->GetCriticalChance(), 0.f, 1.f);
		}
	}

	Result.bCriticalHit = Result.CriticalChance > 0.f && FMath::FRand() <= Result.CriticalChance;
	Result.BaseDamage = FMath::Max(0.f, WeaponData->Damage);
	if (Result.bCriticalHit)
	{
		Result.BaseDamage *= FMath::Max(1.f, WeaponData->CriticalHitMultiplier);
	}

	Result.PreDefenseDamage = Result.BaseDamage
		* Result.PerkModifier
		* Result.DamageMultiplier
		* Result.ConditionPenalty
		* Result.SkillBonus
		* Result.AmmoModifier;

	const float ThresholdReducedDamage = FMath::Max(0.f, Result.PreDefenseDamage - Result.DamageThreshold);
	Result.FinalDamage = ThresholdReducedDamage * (1.f - Result.DamageResistance);
	Result.bDamageNegated = Result.FinalDamage <= 0.f;

	return Result;
}
