// Sarillo Creative Co.

#include "GAS/Abilities/Player/ProtoPlayer_Throw.h"

#include "AbilitySystemComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Components/SkeletalMeshComponent.h"
#include "Data/Items/ProtoWeaponData.h"
#include "World/Items/ProtoWorldItem.h"

UProtoPlayer_Throw::UProtoPlayer_Throw()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UProtoPlayer_Throw::CanActivateAbility(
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

	const AProtoPlayer* ThrowingPlayer = GetThrowingPlayer(ActorInfo);
	UProtoWeaponData* WeaponData = GetThrowableWeaponData(ThrowingPlayer);
	const UProtoInventoryComponent* InventoryComponent = IsValid(ThrowingPlayer) ? ThrowingPlayer->GetInventoryComponent() : nullptr;
	auto RejectThrow = [this, ThrowingPlayer](const TCHAR* Reason)
	{
		if (bLogThrow)
		{
			UE_LOG(LogTemp, Warning, TEXT("Throw rejected: Player=%s Reason=%s."),
				*GetNameSafe(ThrowingPlayer),
				Reason);
		}
		return false;
	};

	if (!IsValid(ThrowingPlayer))
	{
		return RejectThrow(TEXT("Invalid player"));
	}

	if (ThrowingPlayer->IsDead() || ThrowingPlayer->IsGameplayInputBlocked())
	{
		return RejectThrow(TEXT("Player cannot use gameplay input"));
	}

	if (!ThrowingPlayer->IsCombatReady() || !ThrowingPlayer->IsWeaponReadyAnimationPoseActive())
	{
		return RejectThrow(TEXT("Weapon is not ready"));
	}

	if (ThrowingPlayer->IsDrawingWeapon() || ThrowingPlayer->IsHolsteringWeapon())
	{
		return RejectThrow(TEXT("Weapon ready transition is active"));
	}

	if (!IsValid(WeaponData))
	{
		return RejectThrow(TEXT("Equipped weapon is not a thrown explosive"));
	}

	if (!IsValid(InventoryComponent) || !InventoryComponent->HasItem(WeaponData, 1))
	{
		return RejectThrow(TEXT("No throwable explosive in inventory"));
	}

	return true;
}

void UProtoPlayer_Throw::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	AProtoPlayer* ThrowingPlayer = GetThrowingPlayer(ActorInfo);
	UProtoWeaponData* WeaponData = GetThrowableWeaponData(ThrowingPlayer);
	if (!IsValid(ThrowingPlayer) || !IsValid(WeaponData))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UProtoInventoryComponent* InventoryComponent = ThrowingPlayer->GetInventoryComponent();
	UProtoEquipmentComponent* EquipmentComponent = ThrowingPlayer->GetEquipmentComponent();
	if (!IsValid(InventoryComponent) || !IsValid(EquipmentComponent) || !InventoryComponent->HasItem(WeaponData, 1))
	{
		K2_OnThrowRejected(ThrowingPlayer, NSLOCTEXT("ProtoThrowAbility", "NoThrowableInventory", "No throwable explosive."));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UWorld* World = ThrowingPlayer->GetWorld();
	if (!IsValid(World))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	TSubclassOf<AProtoWorldItem> WorldItemClass = WeaponData->WorldItemClass;
	if (!WorldItemClass)
	{
		WorldItemClass = AProtoWorldItem::StaticClass();
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = ThrowingPlayer;
	SpawnParameters.Instigator = ThrowingPlayer;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AProtoWorldItem* ThrownItem = World->SpawnActor<AProtoWorldItem>(
		WorldItemClass,
		GetThrowStartLocation(ThrowingPlayer, WeaponData),
		FRotator::ZeroRotator,
		SpawnParameters);
	if (!IsValid(ThrownItem))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ThrownItem->ConfigureWorldItem(WeaponData, 1, false, INDEX_NONE, EquipmentComponent->GetEquippedWeaponCondition());
	ThrownItem->LaunchPhysics(GetThrowLaunchVelocity(ThrowingPlayer, WeaponData));

	InventoryComponent->RemoveItem(WeaponData, 1);
	if (!InventoryComponent->HasItem(WeaponData, 1))
	{
		EquipmentComponent->UnequipWeapon();
	}

	float ThrowAnimationStateTime = 0.35f;
	if (UAnimMontage* MontageToPlay = IsValid(WeaponData->AttackMontage.Get()) ? WeaponData->AttackMontage.Get() : FallbackThrowMontage.Get())
	{
		if (UAnimInstance* AnimInstance = IsValid(ThrowingPlayer->GetMesh()) ? ThrowingPlayer->GetMesh()->GetAnimInstance() : nullptr)
		{
			const float MontageDuration = AnimInstance->Montage_Play(MontageToPlay, ThrowMontagePlayRate);
			ThrowAnimationStateTime = MontageDuration > 0.f ? MontageDuration : ThrowAnimationStateTime;
		}
	}

	ThrowingPlayer->SetThrowingAnimationState(true, ThrowAnimationStateTime);
	K2_OnThrowStarted(ThrowingPlayer, WeaponData);

	if (bLogThrow)
	{
		UE_LOG(LogTemp, Log, TEXT("Throwable explosive thrown: Player=%s Weapon=%s Velocity=%s."),
			*GetNameSafe(ThrowingPlayer),
			*GetNameSafe(WeaponData),
			*GetThrowLaunchVelocity(ThrowingPlayer, WeaponData).ToCompactString());
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}

AProtoPlayer* UProtoPlayer_Throw::GetThrowingPlayer(const FGameplayAbilityActorInfo* ActorInfo) const
{
	return ActorInfo ? Cast<AProtoPlayer>(ActorInfo->AvatarActor.Get()) : nullptr;
}

UProtoWeaponData* UProtoPlayer_Throw::GetThrowableWeaponData(const AProtoPlayer* ThrowingPlayer) const
{
	if (!IsValid(ThrowingPlayer))
	{
		return nullptr;
	}

	const UProtoEquipmentComponent* EquipmentComponent = ThrowingPlayer->GetEquipmentComponent();
	UProtoWeaponData* WeaponData = IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData)
		|| WeaponData->WeaponItemType != EProtoWeaponItemType::Explosive
		|| WeaponData->ExplosiveWeaponItemType != EProtoExplosiveWeaponItemType::Thrown)
	{
		return nullptr;
	}

	return WeaponData;
}

FVector UProtoPlayer_Throw::GetThrowStartLocation(const AProtoPlayer* ThrowingPlayer, const UProtoWeaponData* WeaponData) const
{
	FVector ViewLocation = IsValid(ThrowingPlayer) ? ThrowingPlayer->GetActorLocation() : FVector::ZeroVector;
	FRotator ViewRotation = IsValid(ThrowingPlayer) ? ThrowingPlayer->GetActorRotation() : FRotator::ZeroRotator;
	if (const AController* Controller = IsValid(ThrowingPlayer) ? ThrowingPlayer->GetController() : nullptr)
	{
		Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	return ViewLocation + ViewRotation.Vector() * (IsValid(WeaponData) ? WeaponData->ThrowSpawnDistance : 80.f);
}

FVector UProtoPlayer_Throw::GetThrowLaunchVelocity(const AProtoPlayer* ThrowingPlayer, const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(ThrowingPlayer) || !IsValid(WeaponData))
	{
		return FVector::ZeroVector;
	}

	FVector ViewLocation = FVector::ZeroVector;
	FRotator ViewRotation = ThrowingPlayer->GetActorRotation();
	if (const AController* Controller = ThrowingPlayer->GetController())
	{
		Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	float VelocityMultiplier = 1.f;
	if (const AProtoPlayerState* ProtoPlayerState = ThrowingPlayer->GetPlayerState<AProtoPlayerState>())
	{
		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			VelocityMultiplier = PerkComponent->GetThrowableExplosiveVelocityMultiplier();
		}
	}

	return ViewRotation.Vector() * WeaponData->ThrowVelocity * FMath::Max(0.f, VelocityMultiplier)
		+ FVector::UpVector * WeaponData->ThrowUpwardVelocity;
}
