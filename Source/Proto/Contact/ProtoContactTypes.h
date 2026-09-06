// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoContactTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoContactableType : uint8
{
	None,
	NonPlayer,
	Pickup,
	Container,
	Device,
	Door,
	Creature,
	Rest,
	Crafting,
	Readable
};
