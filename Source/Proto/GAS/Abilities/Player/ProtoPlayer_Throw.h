// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GAS/Abilities/ProtoGameplayAbility.h"
#include "ProtoPlayer_Throw.generated.h"

class AProtoPlayer;
class UAnimMontage;
class UProtoWeaponData;

UCLASS()
class PROTO_API UProtoPlayer_Throw : public UProtoGameplayAbility
{
	GENERATED_BODY()

public:
	UProtoPlayer_Throw();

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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Throw|Animation")
	TObjectPtr<UAnimMontage> FallbackThrowMontage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Throw|Animation", meta=(ClampMin="0.01"))
	float ThrowMontagePlayRate = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Throw|Debug")
	bool bLogThrow = true;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Throw")
	void K2_OnThrowStarted(AProtoPlayer* ThrowingPlayer, UProtoWeaponData* WeaponData);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Throw")
	void K2_OnThrowRejected(AProtoPlayer* ThrowingPlayer, const FText& Reason);

private:
	AProtoPlayer* GetThrowingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const;
	UProtoWeaponData* GetThrowableWeaponData(const AProtoPlayer* ThrowingPlayer) const;
	FVector GetThrowStartLocation(const AProtoPlayer* ThrowingPlayer, const UProtoWeaponData* WeaponData) const;
	FVector GetThrowLaunchVelocity(const AProtoPlayer* ThrowingPlayer, const UProtoWeaponData* WeaponData) const;
};
