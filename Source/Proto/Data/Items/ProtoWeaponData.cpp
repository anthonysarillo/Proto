// Sarillo Creative Co.

#include "Data/Items/ProtoWeaponData.h"

UProtoWeaponData::UProtoWeaponData()
{
	ItemCategory = EProtoItemCategory::Weapon;
}

TArray<FText> UProtoWeaponData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (WeaponItemType == EProtoWeaponItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingWeaponItemType", "WeaponItemType is None."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingExplosiveWeaponItemType", "ExplosiveWeaponItemType is None for explosive weapon."));
	}

	if (WeaponItemType == EProtoWeaponItemType::Explosive && ExplosiveWeaponExplosionType == EProtoExplosiveWeaponExplosionType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoWeaponValidation", "MissingExplosiveWeaponExplosionType", "ExplosiveWeaponExplosionType is None for explosive weapon."));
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
