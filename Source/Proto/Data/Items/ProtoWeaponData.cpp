// Sarillo Creative Co.

#include "Data/Items/ProtoWeaponData.h"

UProtoWeaponData::UProtoWeaponData()
{
	ItemCategory = EProtoItemCategory::Weapon;
}

TArray<FText> UProtoWeaponData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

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
