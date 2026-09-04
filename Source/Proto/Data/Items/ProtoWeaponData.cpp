// Sarillo Creative Co.

#include "Data/Items/ProtoWeaponData.h"

#include "Data/Attributes/ProtoTalentData.h"
#include "World/Items/ProtoWorldItem.h"

UProtoWeaponData::UProtoWeaponData()
{
	ItemCategory = EProtoItemCategory::Weapon;
}

bool UProtoWeaponData::UsesAmmo() const
{
	return AmmoItemType != EProtoAmmoItemType::None && Capacity > 0;
}

bool UProtoWeaponData::IsExplosiveWeapon() const
{
	return WeaponItemType == EProtoWeaponItemType::Explosive
		|| ExplosiveWeaponItemType != EProtoExplosiveWeaponItemType::None
		|| ExplosiveWeaponExplosionType != EProtoExplosiveWeaponExplosionType::None;
}

float UProtoWeaponData::GetSecondsPerAttack() const
{
	return AttacksPerSecond > 0.f ? 1.f / AttacksPerSecond : 0.f;
}

float UProtoWeaponData::GetMaxRange() const
{
	return MaxRange > 0.f ? MaxRange : EffectiveRange;
}

TArray<FText> UProtoWeaponData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (WeaponItemType == EProtoWeaponItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingWeaponItemType", "WeaponItemType is None."));
	}

	if (DamageType == EProtoDamageType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingDamageType", "DamageType is None."));
	}

	if (AttacksPerSecond <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidAttacksPerSecond", "AttacksPerSecond must be greater than 0."));
	}

	if (CriticalHitMultiplier < 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidCriticalHitMultiplier", "CriticalHitMultiplier must be at least 1."));
	}

	if (TalentDamageBonusPerPoint < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidTalentDamageBonusPerPoint", "TalentDamageBonusPerPoint cannot be negative."));
	}

	if (DeathImpulseStrength < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidDeathImpulseStrength", "DeathImpulseStrength cannot be negative."));
	}

	if (EffectiveRange < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidEffectiveRange", "EffectiveRange cannot be negative."));
	}

	if (MaxRange < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidMaxRange", "MaxRange cannot be negative."));
	}

	if (MaxRange > 0.f && EffectiveRange > 0.f && MaxRange < EffectiveRange)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MaxRangeBelowEffectiveRange", "MaxRange should be greater than or equal to EffectiveRange."));
	}

	if ((WeaponItemType == EProtoWeaponItemType::Pistol
			|| WeaponItemType == EProtoWeaponItemType::Rifle
			|| WeaponItemType == EProtoWeaponItemType::Shotgun)
		&& EffectiveRange <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingRangedEffectiveRange", "Ranged weapons should have an EffectiveRange greater than 0."));
	}

	if ((WeaponItemType == EProtoWeaponItemType::Pistol
			|| WeaponItemType == EProtoWeaponItemType::Rifle
			|| WeaponItemType == EProtoWeaponItemType::Shotgun)
		&& MaxRange <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingRangedMaxRange", "Ranged weapons should have a MaxRange greater than 0."));
	}

	if (StartingCondition > MaxCondition)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "StartingConditionAboveMax", "Starting Durability is greater than Durability."));
	}

	if (ZeroConditionSpreadMultiplier < 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidZeroConditionSpreadMultiplier", "ZeroConditionSpreadMultiplier must be at least 1."));
	}

	if (ZeroConditionReloadTimeMultiplier < 1.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "InvalidZeroConditionReloadTimeMultiplier", "ZeroConditionReloadTimeMultiplier must be at least 1."));
	}

	if (AmmoItemType != EProtoAmmoItemType::None && Capacity <= 0)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "AmmoTypeWithoutCapacity", "AmmoType is set but Capacity is 0."));
	}

	if (Capacity > 0 && AmmoItemType == EProtoAmmoItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "CapacityWithoutAmmoType", "Capacity is set but AmmoType is None."));
	}

	if (bAutomaticFire && !UsesAmmo())
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "AutomaticFireWithoutAmmo", "AutomaticFire is enabled but the weapon does not use ammo."));
	}

	if (bAutomaticFire
		&& WeaponItemType != EProtoWeaponItemType::Pistol
		&& WeaponItemType != EProtoWeaponItemType::Rifle
		&& WeaponItemType != EProtoWeaponItemType::Shotgun)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "AutomaticFireInvalidWeaponType", "AutomaticFire is only supported for pistol, rifle, and shotgun weapons."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingExplosiveWeaponItemType", "ExplosiveWeaponItemType is None for explosive weapon."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && ExplosiveWeaponExplosionType == EProtoExplosiveWeaponExplosionType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingExplosiveWeaponExplosionType", "ExplosiveWeaponExplosionType is None for explosive weapon."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && AreaOfEffectRadius <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingAreaOfEffectRadius", "AreaOfEffectRadius is 0 for explosive weapon."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && DamageType != EProtoDamageType::Explosive)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "ExplosiveWeaponDamageTypeMismatch", "Explosive weapons should use DamageType Explosive."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive
		&& ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::Thrown
		&& ThrowVelocity <= 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingThrowVelocity", "Thrown explosive weapons should have ThrowVelocity greater than 0."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive
		&& ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::Thrown
		&& !WorldItemClass
		&& !IsValid(WorldMesh))
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingThrownExplosiveWorldVisual", "Thrown explosive weapons should have a WorldItemClass or WorldMesh."));
	}

	if (RequiredTalentValue > 0 && RequiredTalentId == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "TalentValueWithoutTalentId", "RequiredTalentValue is set but RequiredTalentId is None."));
	}

	for (int32 Index = 0; Index < HumanModifiers.Num(); ++Index)
	{
		if (HumanModifiers[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoWeaponValidation", "EmptyHumanModifier", "HumanModifiers[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < TalentModifiers.Num(); ++Index)
	{
		if (!IsValid(TalentModifiers[Index].TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoWeaponValidation", "MissingTalentModifierData", "TalentModifiers[{0}] has no TalentData."),
				FText::AsNumber(Index)));
		}

		if (TalentModifiers[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoWeaponValidation", "EmptyTalentModifier", "TalentModifiers[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < GameplayEffects.Num(); ++Index)
	{
		if (!GameplayEffects[Index])
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoWeaponValidation", "MissingGameplayEffect", "GameplayEffects[{0}] is not set."),
				FText::AsNumber(Index)));
		}
	}

	if (WeaponAnimType != EProtoPlayerWeaponAnimType::Unarmed && !IsValid(WorldMesh))
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingWorldMesh", "Weapon uses a visible animation type but WorldMesh is missing."));
	}

	if (IsValid(WorldMesh) && HolsteredSocketName == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingHolsteredSocket", "WorldMesh is set but HolsteredSocketName is None."));
	}

	if (IsValid(WorldMesh) && ReadySocketName == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingReadySocket", "WorldMesh is set but ReadySocketName is None."));
	}

	return Warnings;
}
