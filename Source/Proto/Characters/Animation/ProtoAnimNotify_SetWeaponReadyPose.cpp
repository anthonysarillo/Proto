// Sarillo Creative Co.

#include "Characters/Animation/ProtoAnimNotify_SetWeaponReadyPose.h"

#include "Characters/Player/ProtoPlayer.h"
#include "Components/SkeletalMeshComponent.h"

FString UProtoAnimNotify_SetWeaponReadyPose::GetNotifyName_Implementation() const
{
	return PoseState == EProtoWeaponReadyPoseState::Ready
		? TEXT("Weapon Pose: Ready")
		: TEXT("Weapon Pose: Holstered");
}

void UProtoAnimNotify_SetWeaponReadyPose::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
	{
		return;
	}

	AProtoPlayer* ProtoPlayer = Cast<AProtoPlayer>(MeshComp->GetOwner());
	if (!IsValid(ProtoPlayer))
	{
		return;
	}

	const bool bNotifyMatchesCurrentTransition =
		(PoseState == EProtoWeaponReadyPoseState::Ready && ProtoPlayer->IsDrawingWeapon())
		|| (PoseState == EProtoWeaponReadyPoseState::Holstered && ProtoPlayer->IsHolsteringWeapon());

	if (!bNotifyMatchesCurrentTransition)
	{
		if (bLogNotify)
		{
			UE_LOG(LogTemp, Log, TEXT("Weapon ready pose notify skipped: Character=%s Animation=%s PoseState=%s Drawing=%s Holstering=%s."),
				*GetNameSafe(ProtoPlayer),
				*GetNameSafe(Animation),
				PoseState == EProtoWeaponReadyPoseState::Ready ? TEXT("Ready") : TEXT("Holstered"),
				ProtoPlayer->IsDrawingWeapon() ? TEXT("true") : TEXT("false"),
				ProtoPlayer->IsHolsteringWeapon() ? TEXT("true") : TEXT("false"));
		}
		return;
	}

	if (bLogNotify)
	{
		UE_LOG(LogTemp, Log, TEXT("Weapon ready pose notify fired: Character=%s Animation=%s PoseState=%s."),
			*GetNameSafe(ProtoPlayer),
			*GetNameSafe(Animation),
			PoseState == EProtoWeaponReadyPoseState::Ready ? TEXT("Ready") : TEXT("Holstered"));
	}

	ProtoPlayer->SetWeaponReadyAnimationPose(PoseState == EProtoWeaponReadyPoseState::Ready);
}
