// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProtoBehaviorData.generated.h"

UENUM(BlueprintType)
enum class EProtoActorRole : uint8
{
	None,
	Boss,
	Capo,
	Soldier,
	Civilian,
	Outlaw,
	Creature
};

UENUM(BlueprintType)
enum class EProtoAggression : uint8
{
	Unaggressive,
	Aggressive,
	VeryAggressive,
	Frenzied
};

UENUM(BlueprintType)
enum class EProtoConfidence : uint8
{
	Cowardly,
	Cautious,
	Average,
	Brave,
	Foolhardy
};

UENUM(BlueprintType)
enum class EProtoAssistance : uint8
{
	HelpsNobody,
	HelpsAllies,
	HelpsFriendsAndAllies
};

UCLASS(BlueprintType)
class PROTO_API UProtoBehaviorData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Behavior|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior")
	FName BehaviorId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior")
	EProtoActorRole Role = EProtoActorRole::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat")
	EProtoAggression Aggression = EProtoAggression::Unaggressive;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat")
	EProtoConfidence Confidence = EProtoConfidence::Average;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat")
	EProtoAssistance Assistance = EProtoAssistance::HelpsNobody;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat", meta=(ClampMin="0"))
	float DetectionRadius = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat", meta=(ClampMin="0"))
	float PreferredCombatDistance = 450.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat", meta=(ClampMin="0"))
	float MinimumCombatDistance = 150.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat", meta=(ClampMin="0"))
	float MaximumCombatDistance = 1200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat")
	bool bCanFlee = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat")
	bool bCanWarn = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat", meta=(ClampMin="0"))
	float WarningDistance = 700.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat|Attacks", meta=(ClampMin="0.05", UIMin="0.05", UIMax="1.5"))
	float AttackRateMultiplier = 0.65f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat|Attacks", meta=(ClampMin="0", ClampMax="1", UIMin="0", UIMax="1"))
	float RangedAccuracy = 0.55f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Behavior|Combat|Attacks", meta=(ClampMin="0", ClampMax="1", UIMin="0", UIMax="1"))
	float MeleeAccuracy = 0.75f;
};
