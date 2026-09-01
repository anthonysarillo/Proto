// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "GameplayEffectTypes.h"
#include "ProtoPerkComponent.generated.h"

class UAbilitySystemComponent;
class UProtoInventoryComponent;
class UProtoHumanComponent;
class UProtoPerkData;
class UProtoProvisionData;
class UProtoProgressionComponent;
class UProtoTalentComponent;
class UProtoWeaponData;

USTRUCT(BlueprintType)
struct FProtoPerkState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	TObjectPtr<UProtoPerkData> PerkData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	int32 PurchasedRank = 0;
};

USTRUCT()
struct FProtoActivePerkGameplayEffects
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TArray<FActiveGameplayEffectHandle> Handles;
};

USTRUCT(BlueprintType)
struct FProtoSavedPerkStateValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	TSoftObjectPtr<UProtoPerkData> PerkData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	int32 PurchasedRank = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedPerkState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	TArray<FProtoSavedPerkStateValue> Perks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	int32 AvailablePerkPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	int32 LastRewardedEvenLevel = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Perk")
	int32 AvailableHumanAttributePoints = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoPerksChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoPerkPointsChanged, int32, AvailablePerkPoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoHumanAttributePointsChanged, int32, AvailableHumanAttributePoints);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoPerkComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoPerkComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Perk")
	FOnProtoPerksChanged OnPerksChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Perk")
	FOnProtoPerkPointsChanged OnPerkPointsChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Perk")
	FOnProtoHumanAttributePointsChanged OnHumanAttributePointsChanged;

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	void InitializePerkDependencies(UProtoProgressionComponent* NewProgressionComponent, UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	TArray<FProtoPerkState> GetPerks() const { return Perks; }

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	int32 GetAvailablePerkPoints() const { return AvailablePerkPoints; }

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	int32 GetAvailableHumanAttributePoints() const { return AvailableHumanAttributePoints; }

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	bool IsPerkPurchased(const UProtoPerkData* PerkData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	int32 GetPerkRank(const UProtoPerkData* PerkData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	bool IsPerkMaxRank(const UProtoPerkData* PerkData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk")
	bool CanPurchasePerk(const UProtoPerkData* PerkData) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	bool PurchasePerk(UProtoPerkData* PerkData);

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	bool GrantPerkRank(UProtoPerkData* PerkData);

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	bool SpendHumanAttributePoint(EProtoHumanAttribute HumanAttribute);

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetExperienceGainedMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetCriticalChanceGranted() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetReloadTimeMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetReadyHolsterMontagePlayRateMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetAttackRateMultiplier(const UProtoWeaponData* WeaponData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	int32 GetBonusTalentPointsOnLevelUp() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetSpreadMultiplier(const UProtoWeaponData* WeaponData, bool bAiming, bool bMoving) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetLightArmorOrNoArmorMovementSpeedMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetBackpackMaxGranted() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetThrowableExplosiveVelocityMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetThrowableExplosiveRangeMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetCriticalDamageAgainstCreaturesMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetCriticalHitDamageMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetHealthMaxGranted() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	bool CanFastTravelWhenOverBackpack() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	bool CanMendItemsWithSimilarItems() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	bool DoesNotTriggerPlacedExplosives() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetExplosiveAreaOfEffectMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetFirstAidHealthRestoredMultiplier(const UProtoProvisionData* ProvisionData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetDrugActiveEffectDurationMultiplier(const UProtoProvisionData* ProvisionData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetDrugDependencyChanceMultiplier(const UProtoProvisionData* ProvisionData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	int32 GetWeaponMuscleRequirementReduction() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	int32 GetLockpickAttemptBonus() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetStopMovementOnHitSeconds(const UProtoWeaponData* WeaponData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetBlockedTargetDamageMultiplier(const UProtoWeaponData* WeaponData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetSneakCriticalDamageMultiplier(const UProtoWeaponData* WeaponData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetDamageThresholdGranted() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetDamageResistanceGranted() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetDamageThresholdBonusAgainstWeapon(const UProtoWeaponData* WeaponData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetLowHealthDamageThresholdGranted(float HealthPercent) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	int32 GetLowHealthMinimumHumanValue(EProtoHumanAttribute HumanAttribute, float HealthPercent) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	FText GetLowHealthGameplayPopupMessage(float HealthPercent) const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetCurrencyLootMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetCurrencyLootChanceMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetAmmoLootQuantityMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetAmmoLootChanceMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	bool CanUseConversationIntimidation() const;

	UFUNCTION(BlueprintPure, Category="Proto|Perk|Modifiers")
	float GetConversationIntimidationFleeSeconds() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	FProtoSavedPerkState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Perk")
	void ApplySaveData(const FProtoSavedPerkState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk", meta=(AllowPrivateAccess="true"))
	TArray<FProtoPerkState> Perks;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Perk", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 AvailablePerkPoints = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Perk", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 LastRewardedEvenLevel = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Perk", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 AvailableHumanAttributePoints = 0;

	UPROPERTY(Transient)
	TMap<TObjectPtr<UProtoPerkData>, int32> AppliedModifierRanks;

	UPROPERTY(Transient)
	TMap<TObjectPtr<UProtoPerkData>, FProtoActivePerkGameplayEffects> ActivePerkGameplayEffectHandles;

	UPROPERTY(Transient)
	TMap<TObjectPtr<UProtoPerkData>, int32> AppliedGameplayEffectRanks;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Perk|Level Up", meta=(AllowPrivateAccess="true", ClampMin="0"))
	int32 PerkPointsPerEvenLevel = 1;

	UPROPERTY(Transient)
	TObjectPtr<UProtoProgressionComponent> ProgressionComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	UFUNCTION()
	void HandlePlayerLevelChanged(int32 OldLevel, int32 NewLevel);

	void GrantPerkPointsForReachedEvenLevels(int32 OldLevel, int32 NewLevel);
	void SortPerks();
	int32 FindPerkIndex(const UProtoPerkData* PerkData) const;
	bool MeetsRequirements(const UProtoPerkData* PerkData) const;
	void SyncPerkModifiers();
	void ApplyPerkModifierDelta(UProtoPerkData* PerkData, int32 RankDelta);
	void GrantPerkPurchaseItems(const UProtoPerkData* PerkData) const;
	void GrantAllSpecItems() const;
	void RevealAllLocations() const;
	UProtoInventoryComponent* GetOwnerInventoryComponent() const;
	class UProtoLocationComponent* GetOwnerLocationComponent() const;
	float GetStackedGameplayMultiplier(float FProtoPerkGameplayModifierData::* MultiplierMember) const;
	UAbilitySystemComponent* GetOwnerAbilitySystemComponent() const;
	void SyncPerkGameplayEffects();
	void ApplyPerkGameplayEffectRank(UProtoPerkData* PerkData);
	void RemovePerkGameplayEffects(UProtoPerkData* PerkData);
	void RemoveAllPerkGameplayEffects();
	void BroadcastPerkStateChanged();
};
