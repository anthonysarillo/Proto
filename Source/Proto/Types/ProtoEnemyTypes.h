// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoEnemyTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoEnemyType : uint8
{
	None,
	All,
	NonPlayer,
	Creature
};
