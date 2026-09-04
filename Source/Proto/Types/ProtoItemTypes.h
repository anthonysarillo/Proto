// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoItemTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoItemCategory : uint8
{
	None,
	Weapon,
	Armor,
	Provision,
	Resource,
	Collectible
};

UENUM(BlueprintType)
enum class EProtoWeaponItemType : uint8
{
	None,
	Unarmed,
	MeleeOneHanded,
	MeleeTwoHanded,
	Pistol,
	Rifle,
	Shotgun,
	Explosive
};

UENUM(BlueprintType)
enum class EProtoExplosiveWeaponItemType : uint8
{
	None,
	Thrown,
	Placed
};

UENUM(BlueprintType)
enum class EProtoExplosiveWeaponExplosionType : uint8
{
	None,
	OnImpact,
	Fused,
	StickyFuse,
	OnTrigger
};

UENUM(BlueprintType)
enum class EProtoArmorSlot : uint8
{
	None,
	Body,
	Headwear,
	FullBody
};

UENUM(BlueprintType)
enum class EProtoBodyArmorType : uint8
{
	None,
	Light,
	Medium,
	Heavy
};

UENUM(BlueprintType)
enum class EProtoHeadwearType : uint8
{
	None,
	Helmet,
	Hat,
	Mask
};

UENUM(BlueprintType)
enum class EProtoProvisionItemType : uint8
{
	None,
	Food,
	Drink,
	Drug,
	Specialty
};

UENUM(BlueprintType)
enum class EProtoProvisionMenderType : uint8
{
	None,
	Weapon,
	Armor,
	Addiction,
	Body
};

// I want provisions to have a dependency flag - if a certain amount is consumed in a certain amount of time
// the player will become addicted to that provision and have to consume more of it and also get penalties for being addicted/dependant

UENUM(BlueprintType)
enum class EProtoResourceItemType : uint8
{
	None,
	Ammo,
	Craftable,
	Junk
};

UENUM(BlueprintType)
enum class EProtoAmmoItemType : uint8
{
	None,
	SmallIron,
	BigIron,
	Slugs
};

UENUM(BlueprintType)
enum class EProtoCollectibleItemType : uint8
{
	None,
	Key,
	Note,
	Audio,
	Disc,
	QuestItem,
	Spec
};
