// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GAS/Abilities/ProtoGameplayAbility.h"
#include "ProtoPlayer_Reload.generated.h"

class AProtoPlayer;
class UProtoWeaponData;

UCLASS()
class PROTO_API UProtoPlayer_Reload : public UProtoGameplayAbility
{
	GENERATED_BODY()

public:
	UProtoPlayer_Reload();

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

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Reload|Debug")
	bool bLogReload = true;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Reload")
	void K2_OnReloadStarted(AProtoPlayer* ReloadingPlayer, UProtoWeaponData* WeaponData);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Reload")
	void K2_OnReloadFinished(AProtoPlayer* ReloadingPlayer, UProtoWeaponData* WeaponData, int32 ClipAmmo, int32 ReserveAmmo);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Reload")
	void K2_OnReloadRejected(AProtoPlayer* ReloadingPlayer, const FText& Reason);

private:
	AProtoPlayer* GetReloadingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const;
	UProtoWeaponData* GetWeaponData(const AProtoPlayer* ReloadingPlayer) const;
	void FinishReload();

	UPROPERTY(Transient)
	TObjectPtr<AProtoPlayer> CachedReloadingPlayer = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoWeaponData> CachedWeaponData = nullptr;

	FGameplayAbilitySpecHandle CachedHandle;

	const FGameplayAbilityActorInfo* CachedActorInfo = nullptr;

	FGameplayAbilityActivationInfo CachedActivationInfo;

	UPROPERTY(Transient)
	FTimerHandle ReloadTimerHandle;
};
