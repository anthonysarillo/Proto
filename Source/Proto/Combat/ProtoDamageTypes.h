// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoDamageTypes.generated.h"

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
};

USTRUCT(BlueprintType)
struct FProtoDamageResult
{
	GENERATED_BODY()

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
	float DamageResistance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float DamageThreshold = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	float CriticalChance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bCriticalHit = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Damage")
	bool bDamageNegated = false;
};
