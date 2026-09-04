// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Combat/ProtoDamageTypes.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "Save/ProtoSaveTypes.h"
#include "Types/ProtoEnemyTypes.h"
#include "ProtoCharacter.generated.h"

class AProtoPlayerController;
class AProtoCharacter;
class AActor;
class UGameplayAbility;
class UProtoAbilitySystemComponent;
class UProtoAttributeSet;
class UProtoBehaviorComponent;
class UProtoEquipmentComponent;
class UProtoEnemyData;
class UProtoEventData;
class UProtoInventoryComponent;
class UProtoWeaponData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FProtoCharacterDiedSignature, AProtoCharacter*, DeadCharacter);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FProtoCharacterDamageTakenSignature, AProtoCharacter*, DamagedCharacter, AActor*, DamageSource, UProtoWeaponData*, DamageWeaponData, const FProtoDamageResult&, DamageResult);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FProtoCharacterCriticalHitTakenSignature, AProtoCharacter*, DamagedCharacter, AActor*, DamageSource, UProtoWeaponData*, DamageWeaponData, const FProtoDamageResult&, DamageResult);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FProtoCharacterBodyPartConditionChangedSignature, AProtoCharacter*, DamagedCharacter, EProtoBodyPart, BodyPart, float, NewCondition);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FProtoCharacterBodyPartCrippledSignature, AProtoCharacter*, DamagedCharacter, EProtoBodyPart, BodyPart, AActor*, DamageSource, UProtoWeaponData*, DamageWeaponData, const FProtoDamageResult&, DamageResult);

UCLASS(Abstract)
class PROTO_API AProtoCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AProtoCharacter();
	virtual void PostInitializeComponents() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Character")
	UProtoAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
	UFUNCTION(BlueprintCallable, Category="Proto|Character")
	AProtoPlayerController* GetProtoPlayerController() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Death")
	virtual void Die(AActor* DeathInstigator = nullptr);

	UFUNCTION(BlueprintPure, Category="Proto|Character|Death")
	bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Death")
	void ApplySavedDeathState();

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Save")
	FProtoSavedCharacterActorState MakeCharacterActorSaveData(FName WorldStateId) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Save")
	void ApplyCharacterActorSaveData(const FProtoSavedCharacterActorState& SaveData);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Damage")
	void RecordLastDamageSource(AActor* DamageSource, UProtoWeaponData* DamageWeaponData = nullptr);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Damage")
	void RecordLastDamageImpact(const FVector& ImpactPoint, const FVector& ImpulseDirection, FName HitBoneName, float ImpulseStrength);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Damage")
	void NotifyDamageTaken(AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool ApplyBodyPartDamage(EProtoBodyPart BodyPart, float DamageAmount, AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool RestoreBodyPartCondition(EProtoBodyPart BodyPart, float RestoreAmount);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool RestoreAllBodyPartConditions(float RestoreAmount);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool RestoreAllBodyPartConditionsToFull();

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool UncrippleBodyPart(EProtoBodyPart BodyPart);

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Body")
	bool UncrippleAllBodyParts();

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartCondition(EProtoBodyPart BodyPart) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetMaxBodyPartCondition() const { return MaxBodyPartCondition; }

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartConditionPercent(EProtoBodyPart BodyPart) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	bool IsBodyPartCrippled(EProtoBodyPart BodyPart) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	bool HasCrippledLeg() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	bool HasCrippledArm() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartMovementSpeedMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartWeaponSpreadMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartReloadTimeMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartAttackRateMultiplier(EProtoWeaponItemType WeaponItemType) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartOutgoingDamageMultiplier(EProtoWeaponItemType WeaponItemType) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	float GetBodyPartCriticalChanceMultiplier() const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	EProtoBodyPart ResolveBodyPartFromBone(FName BoneName) const;

	UFUNCTION(BlueprintPure, Category="Proto|Character|Body")
	static FText GetBodyPartDisplayName(EProtoBodyPart BodyPart);

	UFUNCTION(BlueprintPure, Category="Proto|Character|Damage")
	AActor* GetLastDamageSource() const { return LastDamageSource.Get(); }

	UFUNCTION(BlueprintPure, Category="Proto|Character|Damage")
	UProtoWeaponData* GetLastDamageWeaponData() const { return LastDamageWeaponData.Get(); }

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Death")
	FProtoCharacterDiedSignature OnDied;

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Damage")
	FProtoCharacterDamageTakenSignature OnDamageTaken;

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Damage")
	FProtoCharacterCriticalHitTakenSignature OnCriticalHitTaken;

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Body")
	FProtoCharacterBodyPartConditionChangedSignature OnBodyPartConditionChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Character|Body")
	FProtoCharacterBodyPartCrippledSignature OnBodyPartCrippled;

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Components")
	UProtoEquipmentComponent* GetEquipmentComponent() const { return EquipmentComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Components")
	UProtoInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Character|Components")
	UProtoBehaviorComponent* GetBehaviorComponent() const { return BehaviorComponent; }

	virtual void HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData);
	virtual bool IsWeaponReadyVisualActive() const;
	virtual void HandleBackpackChanged(float Backpack, float BackpackMax);

	UFUNCTION(BlueprintPure, Category="Proto|Character|Enemy")
	virtual UProtoEnemyData* GetCombatEnemyData() const;

protected:
	virtual void BeginPlay() override;

	void ApplyDeadCollisionForContact();
	void AwardKillExperience(AActor* DeathInstigator, const UProtoEnemyData* EnemyData) const;
	void AddDeathCurrencyLoot(const UProtoEnemyData* EnemyData);
	void ApplyEnemyCorpseLootRules(const UProtoEnemyData* EnemyData);
	void ReportKillChallengeCredit(AActor* DeathInstigator, const UProtoEnemyData* EnemyData, EProtoEnemyType FallbackEnemyType) const;
	void RecordPlayerEnemyEvent(AActor* EventInstigator, UProtoEventData* EventData) const;
	void RecordPlayerEnemyDeathEvent(AActor* EventInstigator, const UProtoEnemyData* EnemyData) const;
	bool CanEnemyCorpseBeLooted(const UProtoEnemyData* EnemyData) const;
	FText GetEnemyCorpseContactActionText(const UProtoEnemyData* EnemyData) const;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoBehaviorComponent> BehaviorComponent;

	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS")
	TObjectPtr<UProtoAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleDefaultsOnly, Category="Proto|GAS|Attributes")
	TObjectPtr<UProtoAttributeSet> AttributeSet;
	
	UPROPERTY(EditDefaultsOnly, Category="Proto|GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> Abilities;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Character|Death", meta=(AllowPrivateAccess="true"))
	bool bIsDead = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	TWeakObjectPtr<AActor> LastDamageSource;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoWeaponData> LastDamageWeaponData = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	FVector LastDamageImpactPoint = FVector::ZeroVector;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	FVector LastDamageImpulseDirection = FVector::ZeroVector;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	FName LastDamageHitBoneName = NAME_None;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	float LastDamageImpulseStrength = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Character|Damage", meta=(AllowPrivateAccess="true"))
	bool bHasLastDamageImpact = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float MaxBodyPartCondition = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BodyPartDamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float OneCrippledLegMovementSpeedMultiplier = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float BothCrippledLegsMovementSpeedMultiplier = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float OneCrippledArmWeaponSpreadMultiplier = 1.35f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float BothCrippledArmsWeaponSpreadMultiplier = 1.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float OneCrippledArmReloadTimeMultiplier = 1.35f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="1"))
	float BothCrippledArmsReloadTimeMultiplier = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float OneCrippledArmAttackRateMultiplier = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float BothCrippledArmsAttackRateMultiplier = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float CrippledArmMeleeDamageMultiplier = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float CrippledTorsoOutgoingDamageMultiplier = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Character|Body|Penalties", meta=(AllowPrivateAccess="true", ClampMin="0", ClampMax="1"))
	float CrippledHeadCriticalChanceMultiplier = 0.5f;

	UPROPERTY(Transient)
	TMap<EProtoBodyPart, float> BodyPartConditions;

	UPROPERTY(Transient)
	TSet<EProtoBodyPart> CrippledBodyParts;

	FDelegateHandle HealthChangedHandle;
	
	void GiveAbilities();
	void BindDeathDelegates();
	void UnbindDeathDelegates();
	void HandleHealthChanged(const FOnAttributeChangeData& ChangeData);
	void InitializeBodyPartConditions();
	TArray<FProtoSavedBodyPartState> MakeBodyPartSaveData() const;
	void ApplyBodyPartSaveData(const TArray<FProtoSavedBodyPartState>& SavedBodyParts);
	void ApplyDeathRagdollImpulse(float ImpulseMultiplier);
	void ApplyNonRagdollDeathPose();
	void ScheduleCorpseCleanup(const UProtoEnemyData* EnemyData);
	void AddEquippedItemsToCorpseLoot();
	void RemoveEquippedItemsFromCorpseLoot();
	
	
};
