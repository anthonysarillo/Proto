// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoAnimationTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoPlayerWeaponAnimType : uint8
{
	Unarmed,
	Fists,
	OneHandedMelee,
	TwoHandedMelee,
	Pistol,
	Rifle,
	Shotgun,
	Explosive
};
