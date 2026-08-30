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

USTRUCT(BlueprintType)
struct FProtoWorldStatusTextStyle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style")
	bool bOverrideTextStyle = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style")
	bool bOverrideTextColor = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style", meta=(EditCondition="bOverrideTextStyle", ClampMin="0"))
	int32 OutlineSize = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style", meta=(EditCondition="bOverrideTextStyle"))
	FLinearColor OutlineColor = FLinearColor::Black;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style", meta=(EditCondition="bOverrideTextStyle"))
	FVector2D ShadowOffset = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|WorldStatus|Style", meta=(EditCondition="bOverrideTextStyle"))
	FLinearColor ShadowColor = FLinearColor::Transparent;
};
