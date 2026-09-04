// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ProtoDamageTypes.h"
#include "Engine/DataAsset.h"
#include "Types/ProtoEnemyTypes.h"
#include "Types/ProtoItemTypes.h"
#include "ProtoChallengeData.generated.h"

class UProtoPerkData;

UENUM(BlueprintType)
enum class EProtoChallengeType : uint8
{
	Kill,
	Damage,
	Other
};

USTRUCT(BlueprintType)
struct FProtoChallengeReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Reward", meta=(ClampMin="0"))
	int32 ExperienceGained = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Reward")
	TObjectPtr<UProtoPerkData> PerkGiven = nullptr;
};

USTRUCT(BlueprintType)
struct FProtoKillChallengeRules
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Kill")
	EProtoEnemyType EnemyTypeToKill = EProtoEnemyType::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Kill")
	FName SpecificEnemyId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Kill", meta=(ClampMin="1"))
	int32 AmountToKill = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Kill")
	EProtoWeaponItemType WeaponTypeToUse = EProtoWeaponItemType::None;
};

USTRUCT(BlueprintType)
struct FProtoDamageChallengeRules
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Damage")
	EProtoBodyPart BodyPartToDamage = EProtoBodyPart::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Damage")
	EProtoDamageType DamageType = EProtoDamageType::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Damage", meta=(ClampMin="1"))
	int32 AmountOfDamageType = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Damage")
	EProtoWeaponItemType WeaponTypeToUse = EProtoWeaponItemType::None;
};

USTRUCT(BlueprintType)
struct FProtoOtherChallengeRules
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Other")
	FName Requirement = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Other", meta=(ClampMin="1"))
	int32 AmountToDo = 1;
};

UCLASS(BlueprintType)
class PROTO_API UProtoChallengeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Challenge|Validation")
	TArray<FText> ValidateData() const;

	UFUNCTION(BlueprintPure, Category="Proto|Challenge")
	int32 GetTargetAmount() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	FName ChallengeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	EProtoChallengeType ChallengeType = EProtoChallengeType::Other;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	bool bRecurring = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge", meta=(ClampMin="1", EditCondition="!bRecurring"))
	int32 MaxRanks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge")
	TObjectPtr<UProtoChallengeData> Prerequisite = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Rules", meta=(EditCondition="ChallengeType==EProtoChallengeType::Kill", EditConditionHides))
	FProtoKillChallengeRules KillRules;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Rules", meta=(EditCondition="ChallengeType==EProtoChallengeType::Damage", EditConditionHides))
	FProtoDamageChallengeRules DamageRules;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Rules", meta=(EditCondition="ChallengeType==EProtoChallengeType::Other", EditConditionHides))
	FProtoOtherChallengeRules OtherRules;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Challenge|Reward")
	FProtoChallengeReward Reward;
};
