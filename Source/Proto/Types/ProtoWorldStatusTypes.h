// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoWorldStatusTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoWorldStatusType : uint8
{
	None,
	Undetected UMETA(DisplayName="UNDETECTED"),
	Visible UMETA(DisplayName="VISIBLE"),
	Combat UMETA(DisplayName="COMBAT"),
	Trespassing UMETA(DisplayName="TRESSPASSING"),
	Restricted
};
