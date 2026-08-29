// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Combat/ProtoDamageTypes.h"
#include "ProtoDamageFunctionLibrary.generated.h"

class AProtoCharacter;
class UProtoWeaponData;
struct FHitResult;

UCLASS()
class PROTO_API UProtoDamageFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Damage")
	static bool ApplyWeaponDamage(
		AActor* DamageSource,
		AActor* DamageTarget,
		const UProtoWeaponData* WeaponData,
		const FProtoDamageModifiers& DamageModifiers,
		FProtoDamageResult& OutDamageResult);

	static bool ApplyWeaponDamageFromHit(
		AActor* DamageSource,
		AActor* DamageTarget,
		const UProtoWeaponData* WeaponData,
		const FProtoDamageModifiers& DamageModifiers,
		const FHitResult& HitResult,
		FProtoDamageResult& OutDamageResult);

	UFUNCTION(BlueprintPure, Category="Proto|Damage")
	static FProtoDamageResult CalculateWeaponDamage(
		const AProtoCharacter* DamageSource,
		const AProtoCharacter* DamageTarget,
		const UProtoWeaponData* WeaponData,
		const FProtoDamageModifiers& DamageModifiers,
		float AttackDistance = 0.f);
};
