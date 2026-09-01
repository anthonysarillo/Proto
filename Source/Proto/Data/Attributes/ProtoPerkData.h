// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Player/Components/ProtoHumanComponent.h"
#include "Combat/ProtoDamageTypes.h"
#include "Engine/DataAsset.h"
#include "GameplayEffect.h"
#include "Types/ProtoItemTypes.h"
#include "Types/ProtoStatModifierTypes.h"
#include "ProtoPerkData.generated.h"

class UProtoTalentData;
class UProtoItemData;
class UProtoProvisionData;

USTRUCT(BlueprintType)
struct FProtoPerkHumanRequirement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements")
	bool bRequiresHumanAttribute = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements", meta=(EditCondition="bRequiresHumanAttribute"))
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Heart;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements", meta=(EditCondition="bRequiresHumanAttribute", ClampMin="1", ClampMax="10"))
	int32 RequiredValue = 1;
};

USTRUCT(BlueprintType)
struct FProtoPerkTalentRequirement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements")
	TObjectPtr<UProtoTalentData> TalentData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements", meta=(ClampMin="0", ClampMax="100"))
	int32 RequiredValue = 0;
};

USTRUCT(BlueprintType)
struct FProtoPerkLowHealthHumanOverride
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health")
	EProtoHumanAttribute HumanAttribute = EProtoHumanAttribute::Muscle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health", meta=(ClampMin="1", ClampMax="10"))
	int32 MinimumEffectiveValue = 10;
};

USTRUCT(BlueprintType)
struct FProtoPerkGameplayModifierData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 HumanAttributePointsGranted = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 BonusTalentPointsOnLevelUp = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ExperienceGainedMultiplierBonus = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0", ClampMax="1"))
	float CriticalChanceGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 InstantLevelsGrantedOnPurchase = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ReloadTimeMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ReadyHolsterMontagePlayRateMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> AttackRateModifierWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float AttackRateMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ThrowableExplosiveVelocityMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ThrowableExplosiveRangeMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float CriticalDamageAgainstCreaturesMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float CriticalHitDamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float HealthMaxGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	bool bCanFastTravelWhenOverBackpack = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	bool bCanMendItemsWithSimilarItems = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	bool bDoesNotTriggerPlacedExplosives = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float ExplosiveAreaOfEffectMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float FirstAidHealthRestoredMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float DrugActiveEffectDurationMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float DrugDependencyChanceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 WeaponMuscleRequirementReduction = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 SpecializedTalentPicksGranted = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 SpecializedTalentBonus = 15;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	int32 LockpickAttemptBonus = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> StopMovementOnHitWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float StopMovementOnHitSeconds = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> BlockedTargetDamageWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float BlockedTargetDamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> SneakCriticalWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float SneakCriticalDamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> SpreadModifierWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float SpreadMultiplierWhileAimingOrMoving = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float LightArmorOrNoArmorMovementSpeedMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float BackpackMaxGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float DamageThresholdGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0", ClampMax="0.8"))
	float DamageResistanceGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<EProtoWeaponItemType> DamageThresholdBonusWeaponTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float DamageThresholdBonusAgainstWeaponTypes = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health", meta=(ClampMin="0", ClampMax="1"))
	float LowHealthThresholdPercent = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health", meta=(ClampMin="0"))
	float LowHealthDamageThresholdGranted = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health")
	TArray<FProtoPerkLowHealthHumanOverride> LowHealthHumanOverrides;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Low Health")
	FText LowHealthGameplayPopupMessage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float CurrencyLootMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float CurrencyLootChanceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float AmmoLootQuantityMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay", meta=(ClampMin="0"))
	float AmmoLootChanceMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	TArray<TObjectPtr<UProtoItemData>> ItemsGrantedOnPurchase;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	bool bGrantAllSpecsOnPurchase = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Gameplay")
	bool bRevealAllLocationsOnPurchase = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Conversation")
	bool bEnablesConversationIntimidation = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Conversation", meta=(EditCondition="bEnablesConversationIntimidation", ClampMin="0"))
	float ConversationIntimidationFleeSeconds = 5.f;
};

UCLASS(BlueprintType)
class PROTO_API UProtoPerkData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Perk|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk")
	FName PerkId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk")
	int32 SortOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk", meta=(ClampMin="1"))
	int32 MaxRanks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements", meta=(ClampMin="1"))
	int32 RequiredPlayerLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements")
	TArray<FProtoPerkHumanRequirement> HumanRequirements;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Requirements")
	TArray<FProtoPerkTalentRequirement> TalentRequirements;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Effects")
	FProtoDamageModifierData DamageModifierPerRank;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Effects")
	FProtoPerkGameplayModifierData GameplayModifierPerRank;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Effects")
	TArray<FProtoHumanAttributeModifier> HumanModifiersPerRank;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Effects")
	TArray<FProtoTalentModifier> TalentModifiersPerRank;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffectsPerRank;
};
