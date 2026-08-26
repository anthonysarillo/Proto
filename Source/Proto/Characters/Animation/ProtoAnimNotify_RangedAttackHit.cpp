// Sarillo Creative Co.

#include "Characters/Animation/ProtoAnimNotify_RangedAttackHit.h"

#include "Characters/NonPlayer/Core/ProtoNonPlayerController.h"
#include "Characters/ProtoCharacter.h"

void UProtoAnimNotify_RangedAttackHit::Notify(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
	{
		return;
	}

	AProtoCharacter* AttackingCharacter = Cast<AProtoCharacter>(MeshComp->GetOwner());
	if (!IsValid(AttackingCharacter) || AttackingCharacter->IsDead())
	{
		return;
	}

	AProtoNonPlayerController* NonPlayerController = Cast<AProtoNonPlayerController>(AttackingCharacter->GetController());
	if (!IsValid(NonPlayerController))
	{
		return;
	}

	const bool bAppliedDamage = NonPlayerController->ApplyRangedAttackToCurrentTarget(DamageMultiplier);
	if (bLogHits)
	{
		UE_LOG(LogTemp, Log, TEXT("Ranged attack notify fired. Character=%s Animation=%s AppliedDamage=%s."),
			*GetNameSafe(AttackingCharacter),
			*GetNameSafe(Animation),
			bAppliedDamage ? TEXT("true") : TEXT("false"));
	}
}

FString UProtoAnimNotify_RangedAttackHit::GetNotifyName_Implementation() const
{
	return TEXT("Proto Ranged Attack Hit");
}
