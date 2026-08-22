// Sarillo Creative Co.

#include "GAS/Abilities/Player/ProtoPlayer_Reload.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Data/Items/ProtoWeaponData.h"

UProtoPlayer_Reload::UProtoPlayer_Reload()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UProtoPlayer_Reload::CanActivateAbility(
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

	const AProtoPlayer* ReloadingPlayer = GetReloadingPlayer(ActorInfo);
	return IsValid(ReloadingPlayer)
		&& !ReloadingPlayer->IsGameplayInputBlocked()
		&& ReloadingPlayer->IsCombatReady()
		&& ReloadingPlayer->IsWeaponReadyAnimationPoseActive()
		&& !ReloadingPlayer->IsDrawingWeapon()
		&& !ReloadingPlayer->IsHolsteringWeapon();
}

void UProtoPlayer_Reload::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	AProtoPlayer* ReloadingPlayer = GetReloadingPlayer(ActorInfo);
	UProtoWeaponData* WeaponData = GetWeaponData(ReloadingPlayer);
	UProtoEquipmentComponent* EquipmentComponent = IsValid(ReloadingPlayer) ? ReloadingPlayer->GetEquipmentComponent() : nullptr;

	if (!IsValid(ReloadingPlayer) || !IsValid(WeaponData) || !IsValid(EquipmentComponent))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!EquipmentComponent->CanReloadEquippedWeapon())
	{
		K2_OnReloadRejected(ReloadingPlayer, NSLOCTEXT("ProtoReloadAbility", "CannotReload", "Cannot reload."));
		if (bLogReload)
		{
			UE_LOG(LogTemp, Warning, TEXT("Reload rejected: Weapon=%s Clip=%d Reserve=%d."),
				*GetNameSafe(WeaponData),
				EquipmentComponent->GetEquippedWeaponClipAmmo(),
				EquipmentComponent->GetEquippedWeaponReserveAmmo());
		}
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	CachedReloadingPlayer = ReloadingPlayer;
	CachedWeaponData = WeaponData;
	CachedHandle = Handle;
	CachedActorInfo = ActorInfo;
	CachedActivationInfo = ActivationInfo;

	K2_OnReloadStarted(ReloadingPlayer, WeaponData);

	const float ReloadDelay = FMath::Max(0.f, EquipmentComponent->GetEffectiveEquippedWeaponReloadTime());
	if (ReloadDelay <= 0.f)
	{
		FinishReload();
		return;
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(ReloadTimerHandle, this, &ThisClass::FinishReload, ReloadDelay, false);
	}
	else
	{
		FinishReload();
	}
}

void UProtoPlayer_Reload::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ReloadTimerHandle);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

AProtoPlayer* UProtoPlayer_Reload::GetReloadingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const
{
	return ActorInfo ? Cast<AProtoPlayer>(ActorInfo->AvatarActor.Get()) : nullptr;
}

UProtoWeaponData* UProtoPlayer_Reload::GetWeaponData(const AProtoPlayer* ReloadingPlayer) const
{
	const UProtoEquipmentComponent* EquipmentComponent = IsValid(ReloadingPlayer) ? ReloadingPlayer->GetEquipmentComponent() : nullptr;
	return IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
}

void UProtoPlayer_Reload::FinishReload()
{
	AProtoPlayer* ReloadingPlayer = CachedReloadingPlayer.Get();
	UProtoWeaponData* WeaponData = CachedWeaponData.Get();
	UProtoEquipmentComponent* EquipmentComponent = IsValid(ReloadingPlayer) ? ReloadingPlayer->GetEquipmentComponent() : nullptr;

	if (IsValid(ReloadingPlayer) && IsValid(WeaponData) && IsValid(EquipmentComponent) && EquipmentComponent->ReloadEquippedWeaponFromInventory())
	{
		K2_OnReloadFinished(
			ReloadingPlayer,
			WeaponData,
			EquipmentComponent->GetEquippedWeaponClipAmmo(),
			EquipmentComponent->GetEquippedWeaponReserveAmmo());

		if (bLogReload)
		{
			UE_LOG(LogTemp, Log, TEXT("Reload finished: Player=%s Weapon=%s Clip=%d Reserve=%d."),
				*GetNameSafe(ReloadingPlayer),
				*GetNameSafe(WeaponData),
				EquipmentComponent->GetEquippedWeaponClipAmmo(),
				EquipmentComponent->GetEquippedWeaponReserveAmmo());
		}
	}
	else if (IsValid(ReloadingPlayer))
	{
		K2_OnReloadRejected(ReloadingPlayer, NSLOCTEXT("ProtoReloadAbility", "ReloadFailed", "Reload failed."));
	}

	EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, false, false);
}
