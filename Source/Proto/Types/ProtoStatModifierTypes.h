// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "ProtoStatModifierTypes.generated.h"

class UProtoTalentData;

USTRUCT(BlueprintType)
struct FProtoHumanAttributeModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Modifiers")
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Heart;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Modifiers")
	int32 ModifierDelta = 0;
};

USTRUCT(BlueprintType)
struct FProtoTalentModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Modifiers")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Modifiers")
	int32 ModifierDelta = 0;
};
