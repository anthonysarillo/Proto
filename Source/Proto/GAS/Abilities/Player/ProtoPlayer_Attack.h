// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ProtoDamageTypes.h"
#include "GAS/Abilities/ProtoGameplayAbility.h"
#include "ProtoPlayer_Attack.generated.h"

class AProtoPlayer;
class UAnimMontage;
class UProtoWeaponData;

UCLASS()
class PROTO_API UProtoPlayer_Attack : public UProtoGameplayAbility
{
	GENERATED_BODY()

public:
	UProtoPlayer_Attack();

	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr,
		const FGameplayTagContainer* TargetTags = nullptr,
		FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Trace", meta=(ClampMin="0"))
	float MeleeTraceDistance = 175.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Trace", meta=(ClampMin="0"))
	float RangedTraceDistance = 10000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Trace", meta=(ClampMin="0"))
	float MeleeTraceRadius = 45.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Trace", meta=(ClampMin="0"))
	float RangedTraceRadius = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Trace")
	TEnumAsByte<ECollisionChannel> AttackTraceChannel = ECC_Pawn;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Damage", meta=(ClampMin="0"))
	float DamageMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Animation")
	bool bUseAimedAttackMontageWhenAiming = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Animation")
	bool bScaleAttackMontageToAttacksPerSecond = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Debug")
	bool bDrawDebugTrace = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Attack|Debug")
	bool bLogAttack = true;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Attack")
	void K2_OnAttackStarted(AProtoPlayer* AttackingPlayer, UProtoWeaponData* WeaponData);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Attack")
	void K2_OnAttackMissed(AProtoPlayer* AttackingPlayer, UProtoWeaponData* WeaponData);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Attack")
	void K2_OnAttackHit(AProtoPlayer* AttackingPlayer, AActor* HitActor, UProtoWeaponData* WeaponData, float Damage);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Attack")
	void K2_OnAttackRejected(AProtoPlayer* AttackingPlayer, const FText& Reason);

private:
	AProtoPlayer* GetAttackingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const;
	UProtoWeaponData* GetWeaponData(const AProtoPlayer* AttackingPlayer) const;
	bool IsRangedWeapon(const UProtoWeaponData* WeaponData) const;
	bool IsAttackRateReady(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData) const;
	UAnimMontage* GetAttackMontage(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData) const;
	float GetAttackMontagePlayRate(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData, const UAnimMontage* AttackMontage) const;
	void PlayAttackMontage(AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData);
	bool FindAttackHit(AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData, FHitResult& OutHit) const;
	bool ApplyWeaponDamage(AProtoPlayer* AttackingPlayer, const FHitResult& Hit, const UProtoWeaponData* WeaponData, FProtoDamageResult& OutDamageResult) const;

	UPROPERTY(Transient)
	float LastAttackTime = -1000000.f;

	UPROPERTY(Transient)
	int32 NextDefaultAttackMontageIndex = 0;
};
