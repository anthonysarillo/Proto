// Sarillo Creative Co.

#include "Characters/Animation/ProtoAnimNotifyState_MeleeHitTrace.h"

#include "Characters/Components/ProtoBehaviorComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Combat/ProtoDamageFunctionLibrary.h"
#include "Data/Items/ProtoWeaponData.h"
#include "DrawDebugHelpers.h"

void UProtoAnimNotifyState_MeleeHitTrace::NotifyBegin(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float TotalDuration,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!IsValid(MeshComp))
	{
		return;
	}

	FProtoMeleeHitTraceState& TraceState = ActiveTraceStates.FindOrAdd(MeshComp);
	TraceState.PreviousTraceLocation = GetTraceLocation(MeshComp);
	TraceState.bHasPreviousTraceLocation = true;
	TraceState.HitActors.Reset();
}

void UProtoAnimNotifyState_MeleeHitTrace::NotifyTick(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner()))
	{
		return;
	}

	UWorld* World = MeshComp->GetWorld();
	if (!IsValid(World))
	{
		return;
	}

	FProtoMeleeHitTraceState& TraceState = ActiveTraceStates.FindOrAdd(MeshComp);
	const FVector TraceStart = TraceState.bHasPreviousTraceLocation ? TraceState.PreviousTraceLocation : GetTraceLocation(MeshComp);
	const FVector TraceEnd = GetTraceLocation(MeshComp);
	TraceState.PreviousTraceLocation = TraceEnd;
	TraceState.bHasPreviousTraceLocation = true;

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProtoMeleeHitTrace), false);
	QueryParams.AddIgnoredActor(MeshComp->GetOwner());

	TArray<FHitResult> Hits;
	const FCollisionShape CollisionShape = FCollisionShape::MakeSphere(SphereRadius);
	const bool bHit = World->SweepMultiByChannel(
		Hits,
		TraceStart,
		TraceEnd,
		FQuat::Identity,
		TraceChannel,
		CollisionShape,
		QueryParams);

	if (bDrawDebugTrace)
	{
		const FColor TraceColor = bHit ? FColor::Red : FColor::Green;
		DrawDebugLine(World, TraceStart, TraceEnd, TraceColor, false, 0.2f, 0, 1.f);
		DrawDebugSphere(World, TraceEnd, SphereRadius, 12, TraceColor, false, 0.2f);
	}

	if (!bHit)
	{
		return;
	}

	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (!IsValid(HitActor) || HitActor == MeshComp->GetOwner() || HasAlreadyHitActor(TraceState, HitActor))
		{
			continue;
		}

		ApplyHit(MeshComp, TraceState, Hit);
	}
}

void UProtoAnimNotifyState_MeleeHitTrace::NotifyEnd(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (IsValid(MeshComp))
	{
		ActiveTraceStates.Remove(MeshComp);
	}
}

FString UProtoAnimNotifyState_MeleeHitTrace::GetNotifyName_Implementation() const
{
	return TEXT("Proto Melee Hit Trace");
}

FVector UProtoAnimNotifyState_MeleeHitTrace::GetTraceLocation(const USkeletalMeshComponent* MeshComp) const
{
	if (!IsValid(MeshComp))
	{
		return FVector::ZeroVector;
	}

	return TraceSocketName != NAME_None && MeshComp->DoesSocketExist(TraceSocketName)
		? MeshComp->GetSocketLocation(TraceSocketName)
		: MeshComp->GetComponentLocation();
}

bool UProtoAnimNotifyState_MeleeHitTrace::HasAlreadyHitActor(const FProtoMeleeHitTraceState& TraceState, const AActor* Actor) const
{
	for (const TWeakObjectPtr<AActor>& HitActor : TraceState.HitActors)
	{
		if (HitActor.Get() == Actor)
		{
			return true;
		}
	}

	return false;
}

void UProtoAnimNotifyState_MeleeHitTrace::ApplyHit(USkeletalMeshComponent* MeshComp, FProtoMeleeHitTraceState& TraceState, const FHitResult& Hit) const
{
	AActor* HitActor = Hit.GetActor();
	if (!IsValid(MeshComp) || !IsValid(HitActor))
	{
		return;
	}

	if (const AProtoCharacter* AttackingCharacter = Cast<AProtoCharacter>(MeshComp->GetOwner()))
	{
		if (AttackingCharacter->IsDead())
		{
			return;
		}

		if (const UProtoBehaviorComponent* BehaviorComponent = AttackingCharacter->GetBehaviorComponent())
		{
			const float MeleeAccuracy = BehaviorComponent->GetMeleeAccuracy();
			if (FMath::FRand() > MeleeAccuracy)
			{
				TraceState.HitActors.Add(HitActor);

				if (bLogHits)
				{
					UE_LOG(LogTemp, Log, TEXT("Melee hit trace missed by accuracy roll. Attacker=%s Target=%s Accuracy=%.2f."),
						*GetNameSafe(MeshComp->GetOwner()),
						*GetNameSafe(HitActor),
						MeleeAccuracy);
				}

				return;
			}
		}
	}

	if (const AProtoCharacter* TargetCharacter = Cast<AProtoCharacter>(HitActor))
	{
		if (TargetCharacter->IsDead())
		{
			return;
		}
	}

	UProtoWeaponData* WeaponData = GetWeaponData(MeshComp->GetOwner());
	if (!IsValid(WeaponData))
	{
		return;
	}

	FProtoDamageModifiers DamageModifiers;
	DamageModifiers.DamageMultiplier = DamageMultiplier;
	if (const AProtoCharacter* AttackingCharacter = Cast<AProtoCharacter>(MeshComp->GetOwner()))
	{
		if (const UProtoEquipmentComponent* EquipmentComponent = AttackingCharacter->GetEquipmentComponent())
		{
			DamageModifiers.ConditionPenalty = EquipmentComponent->GetEquippedWeaponConditionPerformanceMultiplier();
		}
	}

	FProtoDamageResult DamageResult;
	if (!UProtoDamageFunctionLibrary::ApplyWeaponDamageFromHit(MeshComp->GetOwner(), HitActor, WeaponData, DamageModifiers, Hit, DamageResult))
	{
		return;
	}

	TraceState.HitActors.Add(HitActor);

	if (bLogHits)
	{
		UE_LOG(LogTemp, Log, TEXT("Melee hit trace applied damage. Attacker=%s Target=%s Weapon=%s Socket=%s Damage=%.2f PreDefense=%.2f Crit=%s."),
			*GetNameSafe(MeshComp->GetOwner()),
			*GetNameSafe(HitActor),
			*GetNameSafe(WeaponData),
			*TraceSocketName.ToString(),
			DamageResult.FinalDamage,
			DamageResult.PreDefenseDamage,
			DamageResult.bCriticalHit ? TEXT("true") : TEXT("false"));
	}
}

UProtoWeaponData* UProtoAnimNotifyState_MeleeHitTrace::GetWeaponData(const AActor* AttackingActor) const
{
	const AProtoCharacter* AttackingCharacter = Cast<AProtoCharacter>(AttackingActor);
	if (!IsValid(AttackingCharacter))
	{
		return nullptr;
	}

	const UProtoEquipmentComponent* EquipmentComponent = AttackingCharacter->GetEquipmentComponent();
	return IsValid(EquipmentComponent) ? EquipmentComponent->GetEquippedWeaponData() : nullptr;
}
