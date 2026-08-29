// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoEnemyTypes.h"
#include "ProtoEnemyData.generated.h"

class UProtoAppearanceData;
class UProtoCrimeData;
class UProtoEventData;
class UProtoTribeData;

UCLASS(BlueprintType)
class PROTO_API UProtoEnemyData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Enemy|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FName EnemyId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	EProtoEnemyType EnemyType = EProtoEnemyType::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	FGameplayTag TribeTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	TObjectPtr<UProtoTribeData> TribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy")
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Appearance")
	TObjectPtr<UProtoAppearanceData> AppearanceData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards")
	bool bAwardExperienceOnDeath = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards", meta=(ClampMin="0", EditCondition="bAwardExperienceOnDeath"))
	int32 ExperienceReward = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards")
	bool bAwardCurrencyOnDeath = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Rewards", meta=(ClampMin="0", EditCondition="bAwardCurrencyOnDeath"))
	int32 CurrencyReward = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death")
	bool bCanRagdoll = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death", meta=(ClampMin="0"))
	float DeathImpulseMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death")
	bool bCanBeLooted = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Loot", meta=(EditCondition="bCanBeLooted"))
	bool bDropsInventory = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Loot", meta=(EditCondition="bCanBeLooted"))
	bool bDropsEquippedWeapon = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Loot", meta=(EditCondition="bCanBeLooted"))
	bool bDropsEquippedArmor = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Loot", meta=(EditCondition="bCanBeLooted"))
	bool bDropsCurrency = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death", meta=(EditCondition="bCanBeLooted"))
	FText DeathContactActionText = NSLOCTEXT("ProtoEnemyData", "DefaultDeathContactAction", "E) Loot");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Crime", meta=(EditCondition="bCanBeLooted"))
	bool bCorpseLootIsCrime = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Crime", meta=(EditCondition="bCorpseLootIsCrime"))
	TObjectPtr<UProtoEventData> WitnessedCorpseLootEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death|Crime", meta=(EditCondition="bCorpseLootIsCrime"))
	TObjectPtr<UProtoEventData> UnwitnessedCorpseLootEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death")
	bool bPersistCorpse = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Death", meta=(ClampMin="0", EditCondition="!bPersistCorpse"))
	float CorpseLifetime = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Events")
	TObjectPtr<UProtoEventData> EventToRecordWhenDamagedByPlayer = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Events")
	TObjectPtr<UProtoEventData> EventToRecordWhenKilledByPlayer = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime")
	TObjectPtr<UProtoCrimeData> CrimeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime")
	bool bPlayerDamageIsCrime = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime", meta=(EditCondition="bPlayerDamageIsCrime"))
	TObjectPtr<UProtoEventData> WitnessedAssaultEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime", meta=(EditCondition="bPlayerDamageIsCrime"))
	TObjectPtr<UProtoEventData> UnwitnessedAssaultEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime")
	bool bPlayerKillIsCrime = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime", meta=(EditCondition="bPlayerKillIsCrime"))
	TObjectPtr<UProtoEventData> WitnessedMurderEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime", meta=(EditCondition="bPlayerKillIsCrime"))
	TObjectPtr<UProtoEventData> UnwitnessedMurderEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime", meta=(ClampMin="0"))
	float CrimeWitnessRadius = 1600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime")
	bool bCrimeRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Enemy|Crime")
	bool bAlertWitnessesOnCrime = true;
};
