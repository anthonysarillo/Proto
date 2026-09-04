// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ProtoDamageTypes.h"
#include "Data/Items/ProtoItemData.h"
#include "GameplayEffect.h"
#include "Types/ProtoAnimationTypes.h"
#include "Types/ProtoItemTypes.h"
#include "Types/ProtoStatModifierTypes.h"
#include "ProtoWeaponData.generated.h"

class UAnimMontage;

UCLASS(BlueprintType)
class PROTO_API UProtoWeaponData : public UProtoItemData
{
	GENERATED_BODY()

public:
	UProtoWeaponData();
	
	virtual TArray<FText> ValidateData() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	EProtoPlayerWeaponAnimType WeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon")
	EProtoWeaponItemType WeaponItemType = EProtoWeaponItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage", meta=(ClampMin="0"))
	float Damage = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage")
	EProtoDamageType DamageType = EProtoDamageType::Physical;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage", meta=(ClampMin="0.01"))
	float AttacksPerSecond = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage")
	bool bAutomaticFire = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage", meta=(ClampMin="1"))
	float CriticalHitMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Damage", meta=(ClampMin="0"))
	float TalentDamageBonusPerPoint = 0.005f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Death", meta=(ClampMin="0"))
	float DeathImpulseStrength = 35000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Accuracy", meta=(ClampMin="0"))
	float Spread = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Range", meta=(ClampMin="0", Units="cm"))
	float EffectiveRange = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Range", meta=(ClampMin="0", Units="cm"))
	float MaxRange = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive")
	EProtoExplosiveWeaponItemType ExplosiveWeaponItemType = EProtoExplosiveWeaponItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive")
	EProtoExplosiveWeaponExplosionType ExplosiveWeaponExplosionType = EProtoExplosiveWeaponExplosionType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive", meta=(ClampMin="0"))
	float AreaOfEffectRadius = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive|Throw", meta=(ClampMin="0", Units="cm/s"))
	float ThrowVelocity = 1400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive|Throw", meta=(ClampMin="0", Units="cm/s"))
	float ThrowUpwardVelocity = 350.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive|Throw", meta=(ClampMin="0", Units="cm"))
	float ThrowSpawnDistance = 80.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive|Throw", meta=(ClampMin="0.05"))
	float ThrowPreviewDuration = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Explosive|Throw", meta=(ClampMin="0.01"))
	float ThrowPreviewStepTime = 0.05f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Ammo")
	EProtoAmmoItemType AmmoItemType = EProtoAmmoItemType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Ammo", meta=(ClampMin="0"))
	int32 Capacity = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Ammo", meta=(ClampMin="0"))
	float ReloadTime = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Ammo")
	bool bStartWithFullClip = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="0", DisplayName="Durability"))
	float MaxCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="0", DisplayName="Starting Durability"))
	float StartingCondition = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="1"))
	float ZeroConditionSpreadMultiplier = 2.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Condition", meta=(ClampMin="1"))
	float ZeroConditionReloadTimeMultiplier = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Requirements")
	FName RequiredTalentId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Requirements", meta=(ClampMin="0", ClampMax="100"))
	int32 RequiredTalentValue = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Requirements", meta=(ClampMin="0", ClampMax="10"))
	int32 RequiredMuscle = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Equip Effects")
	TArray<FProtoHumanAttributeModifier> HumanModifiers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Equip Effects")
	TArray<FProtoTalentModifier> TalentModifiers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Equip Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName HolsteredSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform HolsteredRelativeTransform = FTransform::Identity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FName ReadySocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Visual")
	FTransform ReadyRelativeTransform = FTransform::Identity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	TObjectPtr<UAnimMontage> DrawWeaponMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation", meta=(ClampMin="0.01"))
	float DrawWeaponMontagePlayRate = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation")
	TObjectPtr<UAnimMontage> HolsterWeaponMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation", meta=(ClampMin="0.01"))
	float HolsterWeaponMontagePlayRate = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation|Attack")
	TObjectPtr<UAnimMontage> AttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation|Attack")
	TObjectPtr<UAnimMontage> AlternateAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation|Attack")
	TObjectPtr<UAnimMontage> AimedAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation|Attack")
	TObjectPtr<UAnimMontage> PowerAttackMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Weapon|Animation|Attack", meta=(ClampMin="0.01"))
	float AttackMontagePlayRateMultiplier = 1.f;

	UFUNCTION(BlueprintPure, Category="Proto|Weapon")
	bool UsesAmmo() const;

	UFUNCTION(BlueprintPure, Category="Proto|Weapon")
	bool IsExplosiveWeapon() const;

	UFUNCTION(BlueprintPure, Category="Proto|Weapon")
	float GetSecondsPerAttack() const;

	UFUNCTION(BlueprintPure, Category="Proto|Weapon|Range")
	float GetMaxRange() const;
};
