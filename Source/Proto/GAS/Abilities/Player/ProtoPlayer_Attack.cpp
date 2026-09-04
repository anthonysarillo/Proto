// Sarillo Creative Co.

#include "GAS/Abilities/Player/ProtoPlayer_Attack.h"

#include "AbilitySystemComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Combat/ProtoDamageFunctionLibrary.h"
#include "Data/Items/ProtoWeaponData.h"
#include "DrawDebugHelpers.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"

UProtoPlayer_Attack::UProtoPlayer_Attack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UProtoPlayer_Attack::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags,
	FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	const AProtoPlayer* AttackingPlayer = GetAttackingPlayer(ActorInfo);
	if (!IsValid(AttackingPlayer)
		|| AttackingPlayer->IsDead()
		|| AttackingPlayer->IsGameplayInputBlocked()
		|| !AttackingPlayer->IsCombatReady()
		|| !AttackingPlayer->IsWeaponReadyAnimationPoseActive()
		|| AttackingPlayer->IsDrawingWeapon()
		|| AttackingPlayer->IsHolsteringWeapon())
	{
		return false;
	}

	const UProtoEquipmentComponent* EquipmentComponent = AttackingPlayer->GetEquipmentComponent();
	UProtoWeaponData* WeaponData = GetWeaponData(AttackingPlayer);
	const bool bUsesThrowAbility = IsValid(WeaponData)
		&& WeaponData->WeaponItemType == EProtoWeaponItemType::Explosive
		&& (WeaponData->ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::Thrown
			|| WeaponData->ExplosiveWeaponItemType == EProtoExplosiveWeaponItemType::Placed);

	return IsValid(WeaponData)
		&& IsValid(EquipmentComponent)
		&& !bUsesThrowAbility
		&& IsAttackRateReady(AttackingPlayer, WeaponData);
}

void UProtoPlayer_Attack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	AProtoPlayer* AttackingPlayer = GetAttackingPlayer(ActorInfo);
	UProtoWeaponData* WeaponData = GetWeaponData(AttackingPlayer);
	if (!IsValid(AttackingPlayer) || !IsValid(WeaponData))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (AttackingPlayer->IsDead())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	UProtoEquipmentComponent* EquipmentComponent = AttackingPlayer->GetEquipmentComponent();
	if (!IsValid(EquipmentComponent))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (EquipmentComponent->IsEquippedWeaponBroken())
	{
		K2_OnAttackRejected(AttackingPlayer, NSLOCTEXT("ProtoAttackAbility", "WeaponBroken", "Weapon is broken."));
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Warning, TEXT("Attack rejected: %s is broken."), *GetNameSafe(WeaponData));
		}
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (!IsAttackRateReady(AttackingPlayer, WeaponData))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (!IsValid(EquipmentComponent) || !EquipmentComponent->CanFireEquippedWeapon())
	{
		if (IsValid(EquipmentComponent) && EquipmentComponent->CanReloadEquippedWeapon() && AttackingPlayer->TryStartReload())
		{
			K2_OnAttackRejected(AttackingPlayer, NSLOCTEXT("ProtoAttackAbility", "ReloadingEmptyWeapon", "Reloading."));
			if (bLogAttack)
			{
				UE_LOG(LogTemp, Log, TEXT("Attack triggered reload: %s has an empty clip and reserve ammo."), *GetNameSafe(WeaponData));
			}
			EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
			return;
		}

		K2_OnAttackRejected(AttackingPlayer, NSLOCTEXT("ProtoAttackAbility", "OutOfAmmo", "Out of ammo."));
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Warning, TEXT("Attack rejected: %s has an empty clip."), *GetNameSafe(WeaponData));
		}
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!EquipmentComponent->ConsumeEquippedWeaponAmmo(1))
	{
		K2_OnAttackRejected(AttackingPlayer, NSLOCTEXT("ProtoAttackAbility", "OutOfAmmoConsumeFailed", "Out of ammo."));
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Warning, TEXT("Attack rejected: failed to consume ammo for %s."), *GetNameSafe(WeaponData));
		}
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	EquipmentComponent->DamageEquippedWeaponCondition(1.f);

	LastAttackTime = GetWorld() ? GetWorld()->GetTimeSeconds() : LastAttackTime;

	K2_OnAttackStarted(AttackingPlayer, WeaponData);
	PlayAttackMontage(AttackingPlayer, WeaponData);

	if (!IsRangedWeapon(WeaponData))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	FHitResult Hit;
	if (!FindAttackHit(AttackingPlayer, WeaponData, Hit))
	{
		K2_OnAttackMissed(AttackingPlayer, WeaponData);
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Log, TEXT("Attack missed. Player=%s Weapon=%s."), *GetNameSafe(AttackingPlayer), *GetNameSafe(WeaponData));
		}
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	FProtoDamageResult DamageResult;
	if (ApplyWeaponDamage(AttackingPlayer, Hit, WeaponData, DamageResult))
	{
		K2_OnAttackHit(AttackingPlayer, Hit.GetActor(), WeaponData, DamageResult.FinalDamage);
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Log, TEXT("Attack hit. Player=%s Target=%s Weapon=%s Damage=%.2f PreDefense=%.2f Crit=%s."),
				*GetNameSafe(AttackingPlayer),
				*GetNameSafe(Hit.GetActor()),
				*GetNameSafe(WeaponData),
				DamageResult.FinalDamage,
				DamageResult.PreDefenseDamage,
				DamageResult.bCriticalHit ? TEXT("true") : TEXT("false"));
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}

AProtoPlayer* UProtoPlayer_Attack::GetAttackingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const
{
	return ActorInfo ? Cast<AProtoPlayer>(ActorInfo->AvatarActor.Get()) : nullptr;
}

UProtoWeaponData* UProtoPlayer_Attack::GetWeaponData(const AProtoPlayer* AttackingPlayer) const
{
	if (!IsValid(AttackingPlayer))
	{
		return nullptr;
	}

	const UProtoEquipmentComponent* EquipmentComponent = AttackingPlayer->GetEquipmentComponent();
	return IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
}

bool UProtoPlayer_Attack::IsRangedWeapon(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return false;
	}

	return WeaponData->WeaponItemType == EProtoWeaponItemType::Pistol
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Rifle
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Shotgun
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Explosive;
}

bool UProtoPlayer_Attack::IsAttackRateReady(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(AttackingPlayer) || !IsValid(WeaponData))
	{
		return false;
	}

	const UWorld* World = AttackingPlayer->GetWorld();
	if (!IsValid(World))
	{
		return true;
	}

	float AttackRateMultiplier = 1.f;
	if (const AProtoPlayerState* ProtoPlayerState = AttackingPlayer->GetPlayerState<AProtoPlayerState>())
	{
		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			AttackRateMultiplier = PerkComponent->GetAttackRateMultiplier(WeaponData);
		}
	}

	const float BodyAttackRateMultiplier = AttackingPlayer->GetBodyPartAttackRateMultiplier(WeaponData->WeaponItemType);
	const float SecondsPerAttack = WeaponData->GetSecondsPerAttack() / FMath::Max(0.01f, AttackRateMultiplier * BodyAttackRateMultiplier);
	return SecondsPerAttack <= 0.f || World->GetTimeSeconds() - LastAttackTime >= SecondsPerAttack;
}

UAnimMontage* UProtoPlayer_Attack::GetAttackMontage(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(AttackingPlayer) || !IsValid(WeaponData))
	{
		return nullptr;
	}

	if (bUseAimedAttackMontageWhenAiming && AttackingPlayer->IsAiming() && IsValid(WeaponData->AimedAttackMontage))
	{
		return WeaponData->AimedAttackMontage;
	}

	if (IsValid(WeaponData->AttackMontage) && IsValid(WeaponData->AlternateAttackMontage))
	{
		return NextDefaultAttackMontageIndex % 2 == 0
			? WeaponData->AttackMontage
			: WeaponData->AlternateAttackMontage;
	}

	return IsValid(WeaponData->AttackMontage)
		? WeaponData->AttackMontage
		: WeaponData->AlternateAttackMontage;
}

float UProtoPlayer_Attack::GetAttackMontagePlayRate(const AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData, const UAnimMontage* AttackMontage) const
{
	if (!IsValid(WeaponData))
	{
		return 1.f;
	}

	float PlayRate = FMath::Max(0.01f, WeaponData->AttackMontagePlayRateMultiplier);
	if (bScaleAttackMontageToAttacksPerSecond && IsValid(AttackMontage))
	{
		const float SecondsPerAttack = WeaponData->GetSecondsPerAttack();
		if (SecondsPerAttack > 0.f)
		{
			PlayRate *= AttackMontage->GetPlayLength() / SecondsPerAttack;
		}
	}

	if (IsValid(AttackingPlayer))
	{
		PlayRate *= AttackingPlayer->GetBodyPartAttackRateMultiplier(WeaponData->WeaponItemType);
	}

	return FMath::Max(0.01f, PlayRate);
}

void UProtoPlayer_Attack::PlayAttackMontage(AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData)
{
	if (!IsValid(AttackingPlayer) || !IsValid(WeaponData) || !IsValid(AttackingPlayer->GetMesh()))
	{
		return;
	}

	UAnimMontage* AttackMontage = GetAttackMontage(AttackingPlayer, WeaponData);
	const bool bUsingDefaultAlternatingMontage = IsValid(WeaponData->AttackMontage)
		&& IsValid(WeaponData->AlternateAttackMontage)
		&& AttackMontage != WeaponData->AimedAttackMontage
		&& AttackMontage != WeaponData->PowerAttackMontage;

	if (!IsValid(AttackMontage))
	{
		if (bLogAttack)
		{
			UE_LOG(LogTemp, Warning, TEXT("Attack montage skipped: %s has no attack montage."), *GetNameSafe(WeaponData));
		}
		return;
	}

	UAnimInstance* AnimInstance = AttackingPlayer->GetMesh()->GetAnimInstance();
	if (!IsValid(AnimInstance))
	{
		return;
	}

	const float PlayRate = GetAttackMontagePlayRate(AttackingPlayer, WeaponData, AttackMontage);
	const float Duration = AnimInstance->Montage_Play(AttackMontage, PlayRate);
	if (Duration > 0.f && bUsingDefaultAlternatingMontage)
	{
		++NextDefaultAttackMontageIndex;
	}

	if (bLogAttack)
	{
		UE_LOG(LogTemp, Log, TEXT("Attack montage play requested: Player=%s Weapon=%s Montage=%s PlayRate=%.2f Duration=%.3f NextDefaultAttack=%d."),
			*GetNameSafe(AttackingPlayer),
			*GetNameSafe(WeaponData),
			*GetNameSafe(AttackMontage),
			PlayRate,
			Duration,
			NextDefaultAttackMontageIndex);
	}
}

bool UProtoPlayer_Attack::FindAttackHit(AProtoPlayer* AttackingPlayer, const UProtoWeaponData* WeaponData, FHitResult& OutHit) const
{
	if (!IsValid(AttackingPlayer) || !IsValid(WeaponData))
	{
		return false;
	}

	UWorld* World = AttackingPlayer->GetWorld();
	AController* Controller = AttackingPlayer->GetController();
	if (!IsValid(World) || !IsValid(Controller))
	{
		return false;
	}

	FVector ViewLocation = FVector::ZeroVector;
	FRotator ViewRotation = FRotator::ZeroRotator;
	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);

	const bool bRangedWeapon = IsRangedWeapon(WeaponData);
	if (bRangedWeapon)
	{
		float EffectiveSpread = WeaponData->Spread;
		if (const UProtoEquipmentComponent* EquipmentComponent = AttackingPlayer->GetEquipmentComponent())
		{
			EffectiveSpread = EquipmentComponent->GetEffectiveEquippedWeaponSpread();
		}

		if (EffectiveSpread > 0.f)
		{
			ViewRotation.Yaw += FMath::FRandRange(-EffectiveSpread, EffectiveSpread);
			ViewRotation.Pitch += FMath::FRandRange(-EffectiveSpread, EffectiveSpread);
		}
	}

	const float TraceDistance = bRangedWeapon ? RangedTraceDistance : MeleeTraceDistance;
	const float TraceRadius = bRangedWeapon ? RangedTraceRadius : MeleeTraceRadius;
	const FVector TraceStart = ViewLocation;
	const FVector TraceEnd = TraceStart + ViewRotation.Vector() * TraceDistance;

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProtoPlayerAttackTrace), false);
	QueryParams.AddIgnoredActor(AttackingPlayer);

	const FCollisionShape CollisionShape = FCollisionShape::MakeSphere(TraceRadius);
	const bool bHit = World->SweepSingleByChannel(
		OutHit,
		TraceStart,
		TraceEnd,
		FQuat::Identity,
		AttackTraceChannel,
		CollisionShape,
		QueryParams);

	if (bDrawDebugTrace)
	{
		const FColor TraceColor = bHit ? FColor::Red : FColor::Green;
		DrawDebugLine(World, TraceStart, TraceEnd, TraceColor, false, 1.25f, 0, 1.f);
		DrawDebugSphere(World, bHit ? OutHit.ImpactPoint : TraceEnd, TraceRadius, 12, TraceColor, false, 1.25f);
	}

	return bHit && IsValid(OutHit.GetActor());
}

bool UProtoPlayer_Attack::ApplyWeaponDamage(AProtoPlayer* AttackingPlayer, const FHitResult& Hit, const UProtoWeaponData* WeaponData, FProtoDamageResult& OutDamageResult) const
{
	OutDamageResult = FProtoDamageResult();
	AActor* TargetActor = Hit.GetActor();
	if (!IsValid(AttackingPlayer) || !IsValid(TargetActor) || !IsValid(WeaponData))
	{
		return false;
	}

	if (const AProtoCharacter* TargetCharacter = Cast<AProtoCharacter>(TargetActor))
	{
		if (TargetCharacter->IsDead())
		{
			return false;
		}
	}

	FProtoDamageModifiers DamageModifiers;
	DamageModifiers.DamageMultiplier = DamageMultiplier;

	if (const UProtoEquipmentComponent* EquipmentComponent = AttackingPlayer->GetEquipmentComponent())
	{
		DamageModifiers.ConditionPenalty = EquipmentComponent->GetEquippedWeaponConditionPerformanceMultiplier();
	}

	return UProtoDamageFunctionLibrary::ApplyWeaponDamageFromHit(
		AttackingPlayer,
		TargetActor,
		WeaponData,
		DamageModifiers,
		Hit,
		OutDamageResult);
}
