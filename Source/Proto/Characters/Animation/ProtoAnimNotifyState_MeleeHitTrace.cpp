// Sarillo Creative Co.

#include "Characters/Animation/ProtoAnimNotifyState_MeleeHitTrace.h"

#include "AbilitySystemComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Data/Items/ProtoWeaponData.h"
#include "DrawDebugHelpers.h"
#include "GAS/Attributes/ProtoAttributeSet.h"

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

		ApplyHit(MeshComp, TraceState, HitActor);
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

void UProtoAnimNotifyState_MeleeHitTrace::ApplyHit(USkeletalMeshComponent* MeshComp, FProtoMeleeHitTraceState& TraceState, AActor* HitActor) const
{
	if (!IsValid(MeshComp) || !IsValid(HitActor))
	{
		return;
	}

	UProtoWeaponData* WeaponData = GetWeaponData(MeshComp->GetOwner());
	if (!IsValid(WeaponData))
	{
		return;
	}

	UAbilitySystemComponent* TargetAbilitySystem = HitActor->FindComponentByClass<UAbilitySystemComponent>();
	if (!IsValid(TargetAbilitySystem))
	{
		return;
	}

	const float Damage = FMath::Max(0.f, WeaponData->Damage * DamageMultiplier);
	if (Damage <= 0.f)
	{
		return;
	}

	TargetAbilitySystem->ApplyModToAttribute(UProtoAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -Damage);
	TraceState.HitActors.Add(HitActor);

	if (bLogHits)
	{
		UE_LOG(LogTemp, Log, TEXT("Melee hit trace applied damage. Attacker=%s Target=%s Weapon=%s Socket=%s Damage=%.2f."),
			*GetNameSafe(MeshComp->GetOwner()),
			*GetNameSafe(HitActor),
			*GetNameSafe(WeaponData),
			*TraceSocketName.ToString(),
			Damage);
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
