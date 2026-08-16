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
