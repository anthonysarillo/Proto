// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoDamageTypes.generated.h"

class AActor;
class AProtoCharacter;
class UProtoWeaponData;

UENUM(BlueprintType)
enum class EProtoBodyPart : uint8
{
	None,
	Head,
	Torso,
	LeftArm,
	RightArm,
	LeftLeg,
	RightLeg
};

UENUM(BlueprintType)
enum class EProtoDamageType : uint8
{
	None,
	Physical,
	Ballistic,
	Explosive,
	Fire,
	Energy,
	Poison
};

USTRUCT(BlueprintType)
struct FProtoDamageModifierData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage")
	TArray<EProtoWeaponItemType> AffectedWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float PerkModifierMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float DamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float SkillBonusMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float AmmoModifierMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0", ClampMax="1"))
	float CriticalChanceBonus = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float CriticalHitMultiplierBonus = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float DamageThresholdIgnoreFlat = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Damage", meta=(ClampMin="0"))
	float DeathImpulseMultiplier = 1.f;
};

USTRUCT(BlueprintType)
struct FProtoDamageModifiers
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float PerkModifier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float DamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float ConditionPenalty = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float SkillBonus = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float AmmoModifier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float CriticalChanceBonus = 0.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float CriticalHitMultiplierBonus = 0.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float CriticalDamageAgainstCreaturesMultiplier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float CriticalHitDamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float SneakCriticalDamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float DamageThresholdIgnoreFlat = 0.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	float DeathImpulseMultiplier = 1.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Proto|Damage")
	bool bForceCriticalHit = false;
};

USTRUCT(BlueprintType)
struct FProtoDamageResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	TObjectPtr<AActor> DamageSource = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	TObjectPtr<AProtoCharacter> SourceCharacter = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	TObjectPtr<AProtoCharacter> TargetCharacter = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	TObjectPtr<UProtoWeaponData> WeaponData = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float BaseDamage = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float PreDefenseDamage = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float FinalDamage = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float PerkModifier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float DamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float ConditionPenalty = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float SkillBonus = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float AmmoModifier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float AttackDistance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float RangeDamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalChanceBonus = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalHitMultiplierBonus = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalDamageAgainstCreaturesMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalHitDamageMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float DamageResistance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float DamageThreshold = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float DamageThresholdIgnored = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float ConditionalDamageThresholdBonus = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalChance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	FVector ImpactPoint = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	FVector DeathImpulseDirection = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	FName HitBoneName = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	EProtoBodyPart HitBodyPart = EProtoBodyPart::None;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	float DeathImpulseStrength = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage|Impact")
	float DeathImpulseMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bCriticalHit = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bDamageNegated = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bKilledTarget = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bCrippledBodyPart = false;
};
